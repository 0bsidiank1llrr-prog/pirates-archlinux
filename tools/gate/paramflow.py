"""Parameter flow: what a function does with each of its parameters, ours against the original, to find parameters
that are taken in another order (SetSkyColors took (horizon, sky) where the original takes (sky, horizon): the
callers matched the wrong declaration, every constant and callee was the same, and only the colours were swapped).

Used by strict.py (kind `params`). For one function, each parameter value is followed through registers and stack
slots (straight line, from the entry) and its uses are collected:

    ('arg', callee, n)    passed as the n-th stack argument      ('reg', callee, r)   left in register r at a call
    ('call', callee)      passed to that callee at all           ('load', off) / ('store', off)  a field through it
    ('glob', address)     stored into a global                   ('cmp', imm)         compared with a constant
    ('ret',)              returned                               ('vcall', disp)      a virtual call through it

Ours: the parameters of the decorated signature (`this` in ECX for __thiscall, the others on the stack). The
original: its stack slots ([esp+4], [esp+8], ... at entry) and the registers it reads before writing them (LTCG
passes parameters in any register). Each of our parameters is matched to the original's source with the most uses
in common. Two of our parameters whose best partners are two of the original's stack slots in the other order, by a
clear margin over the straight assignment, are reported: the parameters (or the arguments at every call) are
swapped. Parameters that went to registers are matched the same way; the inferred register of each is returned so
the call-site comparison can check, per call, that the value in that register is the value we pass there.
"""
import collections
from capstone import x86 as cx

REGS = ('eax', 'ecx', 'edx', 'ebx', 'esi', 'edi', 'ebp')


def _full(ins, r):
    from strict import FULL
    return FULL.get(ins.reg_name(r))


def flow(seq, entry_regs, nslots, key_of_call, pops=None):
    """seq: [(ins, refs)]; entry_regs: {reg: tag}; nslots: stack parameter slots to tag ('S0'..); key_of_call(ins,
    refs) -> callee key or None. -> {tag: Counter(uses)}"""
    uses = collections.defaultdict(collections.Counter)
    regs = dict(entry_regs)                       # reg -> (tag, offset)
    regs = {r: (t, 0) for r, t in regs.items()}
    slots = {4 + 4 * i: ('S%d' % i, 0) for i in range(nslots)}
    delta = 0
    ebp_delta = None
    pending = []
    prologue = True
    written = set()                               # registers written so far: a push of an unwritten callee-saved one is a save

    def use(v, u):
        if v is not None:
            uses[v[0]][u] += 1

    def mem_loc(op):
        """-> ('slot', offset) / ('ptr', tag-value, disp) / ('glob',) / None for a memory operand."""
        b = _full(ins, op.mem.base) if op.mem.base else None
        if op.mem.index:
            if b in regs and regs[b] is not None:
                return ('ptr', regs[b], None)
            return None
        if b == 'esp':
            return ('slot', delta + op.mem.disp)
        if b == 'ebp' and ebp_delta is not None:
            return ('slot', ebp_delta + op.mem.disp)
        if b is not None and regs.get(b) is not None:
            return ('ptr', regs[b], op.mem.disp)
        return None

    def value_of(op):
        if op.type == cx.X86_OP_REG:
            return regs.get(_full(ins, op.reg))
        if op.type == cx.X86_OP_MEM:
            loc = mem_loc(op)
            if loc and loc[0] == 'slot':
                return slots.get(loc[1])
        return None

    for ins, refs in seq:
        m, ops = ins.mnemonic, ins.operands
        glob = [v for o, k, v in refs if k == 'glob']
        if prologue and not (m == 'push' and ops and ops[0].type == cx.X86_OP_REG) \
                and not (m == 'sub' and ins.op_str.startswith('esp')) and not (m == 'mov' and ins.op_str == 'ebp, esp'):
            prologue = False
        # uses through memory operands
        for i, op in enumerate(ops):
            if op.type == cx.X86_OP_MEM:
                loc = mem_loc(op)
                if loc and loc[0] == 'ptr' and loc[2] is not None:
                    t, off = loc[1]
                    if m == 'call':
                        use(loc[1], ('vcall', off + loc[2]))
                    else:
                        use(loc[1], ('store' if i == 0 and m.startswith(('mov', 'fst', 'fist')) else 'load',
                                     off + loc[2]))
        if m == 'push' and ops:
            v = value_of(ops[0])
            delta -= 4
            slots[delta] = v
            if prologue or (ops[0].type == cx.X86_OP_REG and _full(ins, ops[0].reg) in ('ebx', 'esi', 'edi', 'ebp')
                            and _full(ins, ops[0].reg) not in written):
                continue
            pending.append(v)
            continue
        if m == 'pop' and ops and ops[0].type == cx.X86_OP_REG:
            regs[_full(ins, ops[0].reg)] = slots.get(delta)
            delta += 4
            continue
        if m in ('sub', 'add') and len(ops) == 2 and ops[0].type == cx.X86_OP_REG and _full(ins, ops[0].reg) == 'esp' \
                and ops[1].type == cx.X86_OP_IMM:
            delta += -ops[1].imm if m == 'sub' else ops[1].imm
            if m == 'sub':
                pending.extend([None] * (ops[1].imm // 4))
            continue
        if m == 'mov' and ins.op_str == 'ebp, esp':
            ebp_delta = delta
            regs['ebp'] = None
            continue
        if m == 'call' or (m == 'jmp' and key_of_call(ins, refs) is not None):
            key = key_of_call(ins, refs)
            if key is None:
                key = 'ind'
            args = list(reversed(pending))
            for n, v in enumerate(args):
                use(v, ('arg', key, n))
                use(v, ('call', key))
            for r in REGS:
                if regs.get(r) is not None:
                    use(regs[r], ('call', key))
            # what the callee pops (ret N); a cdecl callee pops nothing and the caller's add esp follows
            popped = pops(ins, refs, key, len(pending)) if pops else None
            delta += 4 * len(pending) if popped is None else popped
            if not (len(ops) and ops[0].type == cx.X86_OP_IMM):
                pass
            pending = []
            for r in ('eax', 'ecx', 'edx'):
                regs[r] = None
            continue
        if m == 'ret':
            use(regs.get('eax'), ('ret',))
            continue
        if m in ('cmp', 'test') and len(ops) == 2:
            v = value_of(ops[0])
            if v is not None and ops[1].type == cx.X86_OP_IMM:
                use(v, ('cmp', ops[1].imm & 0xffffffff))
            elif v is not None:
                use(v, ('test',))
            continue
        if len(ops) == 2:
            dst, src = ops
            if m == 'mov' and dst.type == cx.X86_OP_REG:
                regs[_full(ins, dst.reg)] = value_of(src)
                written.add(_full(ins, dst.reg))
                continue
            if m == 'lea' and dst.type == cx.X86_OP_REG:
                written.add(_full(ins, dst.reg))
                loc = mem_loc(src)
                if loc and loc[0] == 'ptr' and loc[2] is not None:
                    t, off = loc[1]
                    regs[_full(ins, dst.reg)] = (t, off + loc[2])
                elif loc and loc[0] == 'slot':
                    regs[_full(ins, dst.reg)] = None
                else:
                    regs[_full(ins, dst.reg)] = None
                continue
            if m == 'mov' and dst.type == cx.X86_OP_MEM:
                loc = mem_loc(dst)
                v = value_of(src)
                if loc and loc[0] == 'slot':
                    slots[loc[1]] = v
                elif glob:
                    use(v, ('glob', glob[0]))
                elif loc and loc[0] == 'ptr' and v is not None:
                    use(v, ('into', loc[2]))
                continue
        # anything else that writes a register makes it unknown
        try:
            _rd, wr = ins.regs_access()
        except Exception:
            wr = []
        written.update(_full(ins, r) for r in wr)
        for r in wr:
            fr = _full(ins, r)
            if fr in regs:
                regs[fr] = None
    return uses


def sim(a, b):
    if not a or not b:
        return 0.0
    inter = sum((a & b).values())
    union = sum((a | b).values())
    return inter / union if union else 0.0


def compare(ours, orig, nours, thiscall, norig_slots, types=None):
    """ours / orig: {tag: Counter}; nours: our stack parameter slots (P0..), thiscall: ours has THIS in ECX.
    -> (rows, mapping) where rows = [(what, ours, original, severity, note)], mapping = {our tag: original tag}."""
    mine = (['THIS'] if thiscall else []) + ['S%d' % i for i in range(nours)]
    theirs = ['S%d' % i for i in range(norig_slots)] + ['R_' + r for r in REGS]
    score = {(p, q): sim(ours.get(p), orig.get(q)) for p in mine for q in theirs}
    mapping, used = {}, set()
    for (p, q), s in sorted(score.items(), key=lambda kv: -kv[1]):
        if s < 0.2 or p in mapping or q in used:
            continue
        mapping[p] = q
        used.add(q)
    rows = []

    def evidence(p, q):
        # what the match rests on: a field read or written, a comparison, a global, a return; passing a value on to
        # a callee is weak evidence when the original's LTCG moved that callee's arguments around
        common = (ours.get(p) or collections.Counter()) & (orig.get(q) or collections.Counter())
        return 'high' if any(u[0] not in ('arg', 'call') for u in common) else 'medium'

    def sure(p, q):
        # the partner is clearly the best for p, and p clearly the best for it: parameters passed straight on to one
        # callee look alike, and an arbitrary pick among them is not evidence
        others = sorted((score[(p, x)] for x in theirs if x != q), reverse=True)
        back = sorted((score[(y, q)] for y in mine if y != p), reverse=True)
        s_ = score[(p, q)]
        if any(y != p and ours.get(y) == ours.get(p) for y in mine) or \
                any(x != q and orig.get(x) == orig.get(q) for x in theirs):
            return False                          # two parameters used alike (`*near = ...; *far = ...`): no evidence
        return s_ >= 0.3 and s_ >= 1.5 * (others[0] if others else 0) and s_ >= 1.5 * (back[0] if back else 0)

    stack = [(p, q) for p, q in mapping.items() if p.startswith('S') and q.startswith('S') and sure(p, q)]
    same_type = lambda a, b: types is None or (a < len(types) and b < len(types) and types[a] == types[b])
    # Only parameters of one type: a declaration reordered with all its callers is harmless (and would not compile
    # with two types swapped at a call); the slip is two values of one type in each other's place.
    used = [int(q[1:]) for q in orig if q.startswith('S')]
    if used and max(used) + 1 == nours:
        # the original keeps every parameter on the stack: positions must agree one to one; all of them one place
        # off is the numbering (a parameter of another size), not a swap
        shifts = {int(q[1:]) - int(p[1:]) for p, q in stack}
        if len(shifts) == 1 and len(stack) >= 2:
            return rows, {p: q for p, q in mapping.items() if sure(p, q)}
        for p, q in stack:
            a, b = int(p[1:]), int(q[1:])
            if a != b and same_type(a, b):
                rows.append(('params', 'arg%d' % a, 'arg%d' % b, evidence(p, q),
                             'our parameter %d is used as the original uses its %d (%s): the values are swapped at the '
                             'callee or at its callers' % (a, b, types[a] if types and a < len(types) else '?')))
        return rows, {p: q for p, q in mapping.items() if sure(p, q)}
    for i, (p1, q1) in enumerate(stack):
        for p2, q2 in stack[i + 1:]:
            a1, a2, b1, b2 = int(p1[1:]), int(p2[1:]), int(q1[1:]), int(q2[1:])
            if (a1 < a2) != (b1 < b2) and same_type(a1, a2):
                crossed = score[(p1, q1)] + score[(p2, q2)]
                straight = score[(p1, q2)] + score[(p2, q1)]
                if crossed > straight + 0.3:
                    sev = 'high' if 'high' in (evidence(p1, q1), evidence(p2, q2)) else 'medium'
                    rows.append(('params', 'arg%d arg%d' % (a1, a2), 'arg%d arg%d' % (b1, b2), sev,
                                 'our parameters %d and %d are used as the original uses its %d and %d: swapped '
                                 '(%.2f against %.2f)' % (a1, a2, b1, b2, crossed, straight)))
    return rows, {p: q for p, q in mapping.items() if sure(p, q)}
