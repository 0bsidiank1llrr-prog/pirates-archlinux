"""Read an apitrace Direct3D 9 trace (through `apitrace dump`) into per-draw records.

    t = Trace.load(path)             # dumps <trace>.dump once (cached), parses it, replays the device state
    frames = t.frames                # [(first call no, last call no)] split at IDirect3DDevice9::Present
    draws = t.draws_in(frame)        # [Draw]: every Draw*Primitive* with the state it ran with

The state is replayed from the start of the trace (state blocks included), so a draw sees what was set in earlier
frames. Texture identity: the sha1 of the level-0 bytes uploaded through LockRect / memcpy (blob files from
`apitrace dump --blobs` for those memcpy calls only), else the size and format. Shader identity: apitrace prints the
bytecode as its disassembly; the signature is the version and the constant names (stable across compilers), the
hash is of the instructions.
"""
import hashlib
import os
import re
import shutil
import subprocess
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
APITRACE = os.path.join(ROOT, 'artifacts', 'apitrace', '14.0', 'win64', 'bin', 'apitrace.exe')

CALL_RE = re.compile(r'^(\d+) ([A-Za-z_][A-Za-z0-9_]*(?:::[A-Za-z0-9_]+)?)\(')


# ---- the value syntax of `apitrace dump`

class Ref:
    """&value (an output pointer's target)."""
    __slots__ = ('v',)

    def __init__(self, v):
        self.v = v

    def __repr__(self):
        return '&%r' % (self.v,)


class Blob:
    __slots__ = ('size',)

    def __init__(self, size):
        self.size = size

    def __repr__(self):
        return 'blob(%d)' % self.size


class Parser:
    def __init__(self, s, i=0):
        self.s, self.i = s, i

    def ws(self):
        s, i = self.s, self.i
        while i < len(s) and s[i] in ' \t\r\n':
            i += 1
        self.i = i

    def value(self):
        self.ws()
        s = self.s
        c = s[self.i]
        if c == '&':
            self.i += 1
            return Ref(self.value())
        if c == '{':
            return self.compound()
        if c == '"':
            return self.string()
        if s.startswith('blob(', self.i):
            j = s.index(')', self.i)
            n = int(s[self.i + 5:j])
            self.i = j + 1
            return Blob(n)
        # a bare token, or several joined by '|' (flags)
        j = self.i
        depth = 0
        while j < len(s):
            ch = s[j]
            if ch in '({':
                depth += 1
            elif ch in ')}':
                if depth == 0:
                    break
                depth -= 1
            elif ch == ',' and depth == 0:
                break
            j += 1
        tok = s[self.i:j].strip()
        self.i = j
        return atom(tok)

    def string(self):
        s = self.s
        j = self.i + 1
        out = []
        while s[j] != '"':
            if s[j] == '\\':
                out.append(s[j:j + 2])
                j += 2
            else:
                out.append(s[j])
                j += 1
        self.i = j + 1
        return ''.join(out)

    def compound(self):
        self.i += 1
        named, items = {}, []
        while True:
            self.ws()
            if self.s[self.i] == '}':
                self.i += 1
                break
            m = re.compile(r'([A-Za-z_][A-Za-z0-9_]*) = ').match(self.s, self.i)
            if m:
                self.i = m.end()
                named[m.group(1)] = self.value()
            else:
                items.append(self.value())
            self.ws()
            if self.s[self.i] == ',':
                self.i += 1
        return named if named else items

    def args(self):
        """name = value, ... up to the closing parenthesis."""
        out = {}
        while True:
            self.ws()
            if self.s[self.i] == ')':
                self.i += 1
                return out
            m = re.compile(r'([A-Za-z_][A-Za-z0-9_]*) = ').match(self.s, self.i)
            if not m:
                raise ValueError('argument name expected at %r' % self.s[self.i:self.i + 40])
            self.i = m.end()
            out[m.group(1)] = self.value()
            self.ws()
            if self.s[self.i] == ',':
                self.i += 1


def atom(tok):
    if tok == 'NULL':
        return 0
    if tok in ('TRUE', 'FALSE'):
        return tok == 'TRUE'
    try:
        if tok.startswith(('0x', '-0x')):
            return int(tok, 16)
        return int(tok)
    except ValueError:
        pass
    try:
        return float(tok)
    except ValueError:
        return tok


class Call:
    __slots__ = ('no', 'name', 'args', 'ret')

    def __init__(self, no, name, args, ret):
        self.no, self.name, self.args, self.ret = no, name, args, ret


def parse_calls(dump_path):
    """Yield Call for each call of the dump (multi-line strings joined)."""
    buf = None
    with open(dump_path, encoding='utf-8', errors='replace') as f:
        for line in f:
            if CALL_RE.match(line):
                if buf is not None:
                    yield parse_call(buf)
                buf = line
            elif buf is not None:
                buf += line
    if buf is not None:
        yield parse_call(buf)


def parse_call(text):
    m = CALL_RE.match(text)
    p = Parser(text, m.end())
    try:
        args = p.args()
    except (ValueError, IndexError):
        return Call(int(m.group(1)), m.group(2), {}, None)
    rest = text[p.i:].strip()
    ret = atom(rest[2:].split('//')[0].strip()) if rest.startswith('=') else None
    return Call(int(m.group(1)), m.group(2), args, ret)


# ---- shaders

def shader_identity(text):
    """(signature, short hash, constant table {name: (register, size)}) from apitrace's disassembly."""
    if not isinstance(text, str):
        return ('?', '?', {})
    lines = text.replace('\\n', '\n').splitlines()
    consts = {}
    in_regs = False
    instr = []
    code = []   # the instructions after the version line (not a preshader's)
    version = '?'
    for ln in lines:
        s = ln.strip()
        if s.startswith('//'):
            body = s[2:].strip()
            if body.startswith('Registers:'):
                in_regs = True
                consts = {}   # a preshader's table comes first: the shader's own is the last one
                continue
            if in_regs:
                m = re.match(r'^([A-Za-z_][A-Za-z0-9_\[\]]*)\s+([cbis]\d+)\s+(\d+)$', body)
                if m:
                    consts[m.group(1)] = (m.group(2), int(m.group(3)))
                elif body.startswith('Default values') or body.startswith('Parameters'):
                    in_regs = False
            continue
        if not s:
            continue
        if re.match(r'^(vs|ps)_\d', s):
            version = s
            code = []
        instr.append(s)
        if version != '?':
            code.append(s)
    sig = '%s{%s}' % (version, ','.join(sorted(consts)))
    # The float registers the code reads that no table entry covers (assembled programs have no table; a
    # preshader's outputs have no names), minus the ones the program defines itself; c[a0.x + N] (relative) is
    # listed as "c[a0+N]" with the 16 registers from N.
    covered = set()
    for reg, size in consts.values():
        if reg[0] == 'c':
            covered.update(range(int(reg[1:]), int(reg[1:]) + size))
    defined = {int(m) for m in re.findall(r'^def c(\d+)', '\n'.join(code), re.M)}
    if True:
        for ln in code:
            if ln.startswith(('def ', 'vs_', 'ps_', 'dcl')):
                continue
            for m in re.findall(r'\bc(\d+)\b', ln):
                if int(m) not in defined and int(m) not in covered:
                    consts['c%s' % m] = ('c%s' % m, 1)
            for m in re.findall(r'c\[a0\.\w\s*\+\s*(\d+)\]', ln):
                consts['c[a0+%s]' % m] = ('c%s' % m, 16)
    h = hashlib.sha1('\n'.join(instr).encode()).hexdigest()[:8]
    return (sig, h, consts)


# ---- device state

D3DRS_DEFAULTS = {
    'D3DRS_ZENABLE': 'D3DZB_TRUE', 'D3DRS_ZWRITEENABLE': True, 'D3DRS_ZFUNC': 'D3DCMP_LESSEQUAL',
    'D3DRS_ALPHABLENDENABLE': False, 'D3DRS_SRCBLEND': 'D3DBLEND_ONE', 'D3DRS_DESTBLEND': 'D3DBLEND_ZERO',
    'D3DRS_BLENDOP': 'D3DBLENDOP_ADD', 'D3DRS_ALPHATESTENABLE': False, 'D3DRS_ALPHAREF': 0,
    'D3DRS_ALPHAFUNC': 'D3DCMP_ALWAYS', 'D3DRS_CULLMODE': 'D3DCULL_CCW', 'D3DRS_STENCILENABLE': False,
    'D3DRS_FOGENABLE': False, 'D3DRS_COLORWRITEENABLE': 15, 'D3DRS_DITHERENABLE': False, 'D3DRS_LIGHTING': True,
    'D3DRS_SPECULARENABLE': False, 'D3DRS_NORMALIZENORMALS': False, 'D3DRS_FILLMODE': 'D3DFILL_SOLID',
    'D3DRS_SRGBWRITEENABLE': 0, 'D3DRS_SEPARATEALPHABLENDENABLE': False, 'D3DRS_FOGTABLEMODE': 'D3DFOG_NONE',
    'D3DRS_FOGVERTEXMODE': 'D3DFOG_NONE', 'D3DRS_RANGEFOGENABLE': False, 'D3DRS_COLORVERTEX': True,
    'D3DRS_DEPTHBIAS': 0, 'D3DRS_SLOPESCALEDEPTHBIAS': 0, 'D3DRS_SHADEMODE': 'D3DSHADE_GOURAUD',
    'D3DRS_CLIPPLANEENABLE': 0, 'D3DRS_TEXTUREFACTOR': 4294967295, 'D3DRS_AMBIENT': 0,
    'D3DRS_STENCILFUNC': 'D3DCMP_ALWAYS', 'D3DRS_STENCILREF': 0, 'D3DRS_STENCILPASS': 'D3DSTENCILOP_KEEP',
    'D3DRS_STENCILFAIL': 'D3DSTENCILOP_KEEP', 'D3DRS_STENCILZFAIL': 'D3DSTENCILOP_KEEP',
    'D3DRS_STENCILMASK': 4294967295, 'D3DRS_STENCILWRITEMASK': 4294967295,
}
D3DSAMP_DEFAULTS = {
    'D3DSAMP_ADDRESSU': 'D3DTADDRESS_WRAP', 'D3DSAMP_ADDRESSV': 'D3DTADDRESS_WRAP',
    'D3DSAMP_ADDRESSW': 'D3DTADDRESS_WRAP', 'D3DSAMP_MAGFILTER': 'D3DTEXF_POINT', 'D3DSAMP_MINFILTER': 'D3DTEXF_POINT',
    'D3DSAMP_MIPFILTER': 'D3DTEXF_NONE', 'D3DSAMP_MIPMAPLODBIAS': 0, 'D3DSAMP_MAXMIPLEVEL': 0,
    'D3DSAMP_MAXANISOTROPY': 1, 'D3DSAMP_SRGBTEXTURE': 0,
}


def tss_default(stage, typ):
    d = {'D3DTSS_COLOROP': 'D3DTOP_MODULATE' if stage == 0 else 'D3DTOP_DISABLE',
         'D3DTSS_ALPHAOP': 'D3DTOP_SELECTARG1' if stage == 0 else 'D3DTOP_DISABLE',
         'D3DTSS_COLORARG1': 'D3DTA_TEXTURE', 'D3DTSS_COLORARG2': 'D3DTA_CURRENT',
         'D3DTSS_ALPHAARG1': 'D3DTA_TEXTURE', 'D3DTSS_ALPHAARG2': 'D3DTA_CURRENT',
         'D3DTSS_TEXCOORDINDEX': stage, 'D3DTSS_TEXTURETRANSFORMFLAGS': 'D3DTTFF_DISABLE'}
    return d.get(typ)


class Resource:
    def __init__(self, kind, no, **desc):
        self.kind, self.no, self.desc = kind, no, desc
        self.content = None   # sha1 of level 0's uploaded bytes
        self.uploads = 0
        self.label = None     # set by Trace: a short, side-independent name

    def size_fmt(self):
        d = self.desc
        return '%sx%s %s' % (d.get('Width'), d.get('Height'), str(d.get('Format', '?')).replace('D3DFMT_', ''))


class Draw:
    __slots__ = ('no', 'frame', 'index', 'rt', 'ds', 'viewport', 'clears', 'call', 'prim', 'vfmt', 'stride', 'ib',
                 'vs', 'ps', 'textures', 'rs', 'samp', 'tss', 'vsc', 'psc', 'ff',
                 'xf', 'stream0', 'ibp', 'args', 'fvfraw', 'declp', 'streams', 'texlevels')

    def key(self, level):
        tex = tuple(t for t in self.textures)
        sh = (self.vs, self.ps)
        if level == 0:
            return (sh, tex, self.vfmt, self.prim)
        if level == 1:
            return (sh, tex, self.vfmt, self.prim[:2])
        if level == 2:
            return (sh, tex, self.prim[0])
        if level == 3:
            return (sh, self.vfmt, self.prim[0])
        return (tex, self.prim[0])


class Trace:
    def __init__(self, path):
        self.path = path
        self.objects = {}        # pointer -> Resource (textures, surfaces, buffers, shaders, decls, state blocks)
        self.surface_of = {}     # surface pointer -> (texture pointer, level)
        self.backbuffers = set()
        self.device_pp = None
        self.created = []        # Resource in creation order (textures, RTs, depth surfaces)
        self.frames = []
        self.draws = []
        self.warnings = []

    # ---- loading
    @classmethod
    def load(cls, path, blobs=True):
        dump = dump_text(path)
        t = cls(path)
        calls = list(parse_calls(dump))
        if blobs:
            t._hash_uploads(calls)
        t._replay(calls)
        t.calls = calls
        return t

    def _hash_uploads(self, calls):
        """Which memcpy calls fill level 0 of a texture: their blobs are dumped and hashed."""
        locked = {}       # surface -> level-0 texture pointer
        surface_of = {}
        want = {}         # memcpy call no -> texture pointer
        for c in calls:
            n = c.name
            if n == 'IDirect3DTexture9::GetSurfaceLevel':
                surface_of[ref(c.args.get('ppSurfaceLevel'))] = (c.args['this'], c.args['Level'])
            elif n == 'IDirect3DSurface9::LockRect':
                tex = surface_of.get(c.args['this'])
                if tex and tex[1] == 0:
                    locked['cur'] = tex[0]
                else:
                    locked.pop('cur', None)
            elif n == 'IDirect3DTexture9::LockRect':
                if c.args.get('Level') == 0:
                    locked['cur'] = c.args['this']
                else:
                    locked.pop('cur', None)
            elif n == 'memcpy' and 'cur' in locked:
                want[c.no] = locked['cur']
            elif n in ('IDirect3DSurface9::UnlockRect', 'IDirect3DTexture9::UnlockRect'):
                locked.pop('cur', None)
        self._upload_hash = {}
        if not want:
            return
        tmp = tempfile.mkdtemp(prefix='render_oracle_blobs_')
        try:
            nos = sorted(want)
            # The call set on the command line in chunks (Windows' command line limit).
            for i in range(0, len(nos), 1500):
                chunk = ','.join(str(n) for n in nos[i:i + 1500])
                subprocess.run([APITRACE, 'dump', '--blobs', '--calls=' + chunk, '--color=never', self.path],
                               cwd=tmp, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=False)
            for no in nos:
                f = os.path.join(tmp, 'blob_call%d.bin' % no)
                if os.path.exists(f):
                    with open(f, 'rb') as fh:
                        self._upload_hash[no] = hashlib.sha1(fh.read()).hexdigest()
        finally:
            shutil.rmtree(tmp, ignore_errors=True)
        self._upload_target = want

    def _replay(self, calls):
        st = DeviceState()
        recording = None
        frame_start = None
        clears = []
        for c in calls:
            n = c.name
            a = c.args
            if frame_start is None:
                frame_start = c.no
            if n == 'IDirect3D9::CreateDevice':
                self.device_pp = deref(a.get('pPresentationParameters'))
            elif n in ('IDirect3DDevice9::GetRenderTarget', 'IDirect3DDevice9::GetBackBuffer'):
                p = ref(a.get('ppRenderTarget') or a.get('ppBackBuffer'))
                if p not in self.objects and p not in self.surface_of:
                    self.backbuffers.add(p)
                    pp = self.device_pp or {}
                    self.objects[p] = Resource('backbuffer', c.no, Width=pp.get('BackBufferWidth'),
                                               Height=pp.get('BackBufferHeight'), Format=pp.get('BackBufferFormat'))
                    self.objects[p].label = 'backbuffer'
            elif n == 'IDirect3DDevice9::GetDepthStencilSurface':
                p = ref(a.get('ppZStencilSurface'))
                if p not in self.objects:
                    pp = self.device_pp or {}
                    self.objects[p] = Resource('autodepth', c.no, Width=pp.get('BackBufferWidth'),
                                               Height=pp.get('BackBufferHeight'),
                                               Format=pp.get('AutoDepthStencilFormat'))
                    self.objects[p].label = 'autodepth'
            elif n in ('IDirect3DDevice9::CreateTexture', 'IDirect3DDevice9::CreateCubeTexture',
                       'IDirect3DDevice9::CreateVolumeTexture'):
                p = ref(a.get('ppTexture') or a.get('ppCubeTexture') or a.get('ppVolumeTexture'))
                r = Resource('texture', c.no, Width=a.get('Width', a.get('EdgeLength')),
                             Height=a.get('Height', a.get('EdgeLength')), Levels=a.get('Levels'),
                             Usage=a.get('Usage'), Format=a.get('Format'), Pool=a.get('Pool'),
                             Type=n.split('Create')[1])
                self.objects[p] = r
                self.created.append(r)
            elif n in ('IDirect3DDevice9::CreateRenderTarget', 'IDirect3DDevice9::CreateDepthStencilSurface',
                       'IDirect3DDevice9::CreateOffscreenPlainSurface'):
                p = ref(a.get('ppSurface'))
                r = Resource(n.split('Create')[1], c.no, Width=a.get('Width'), Height=a.get('Height'),
                             Format=a.get('Format'), MultiSample=a.get('MultiSample'))
                self.objects[p] = r
                self.created.append(r)
            elif n == 'IDirect3DTexture9::GetSurfaceLevel':
                self.surface_of[ref(a.get('ppSurfaceLevel'))] = (a['this'], a['Level'])
            elif n == 'IDirect3DCubeTexture9::GetCubeMapSurface':
                self.surface_of[ref(a.get('ppCubeMapSurface'))] = (a['this'], a.get('Level'))
            elif n == 'memcpy':
                h = getattr(self, '_upload_hash', {}).get(c.no)
                if h:
                    tex = self.objects.get(self._upload_target[c.no])
                    if tex is not None:
                        tex.content = h if tex.content is None or tex.uploads == 0 else \
                            hashlib.sha1((tex.content + h).encode()).hexdigest()
                        tex.uploads += 1
            elif n == 'IDirect3DDevice9::CreateIndexBuffer':
                self.objects[ref(a.get('ppIndexBuffer'))] = Resource('ib', c.no, Length=a.get('Length'),
                                                                     Format=a.get('Format'), Usage=a.get('Usage'))
            elif n == 'IDirect3DDevice9::CreateVertexBuffer':
                self.objects[ref(a.get('ppVertexBuffer'))] = Resource('vb', c.no, Length=a.get('Length'),
                                                                      FVF=a.get('FVF'), Usage=a.get('Usage'))
            elif n in ('IDirect3DDevice9::CreateVertexShader', 'IDirect3DDevice9::CreatePixelShader'):
                sig, h, consts = shader_identity(a.get('pFunction'))
                r = Resource('shader', c.no, sig=sig, hash=h, consts=consts)
                r.label = '%s#%s' % (sig, h)
                self.objects[ref(a.get('ppShader'))] = r
            elif n == 'IDirect3DDevice9::CreateVertexDeclaration':
                els = a.get('pVertexElements') or []
                parts = []
                for e in els:
                    if isinstance(e, dict) and e.get('Stream') != 255:
                        parts.append('%s%s:%s@s%s+%s' % (str(e.get('Usage')).replace('D3DDECLUSAGE_', ''),
                                                         e.get('UsageIndex') or '',
                                                         str(e.get('Type')).replace('D3DDECLTYPE_', ''),
                                                         e.get('Stream'), e.get('Offset')))
                r = Resource('decl', c.no, elements=els)
                r.label = 'decl[' + ' '.join(parts) + ']'
                self.objects[ref(a.get('ppDecl'))] = r
            elif n in ('IDirect3DDevice9::BeginStateBlock',):
                recording = {}
            elif n == 'IDirect3DDevice9::EndStateBlock':
                r = Resource('stateblock', c.no)
                r.values = recording or {}
                self.objects[ref(a.get('ppSB'))] = r
                recording = None
            elif n == 'IDirect3DDevice9::CreateStateBlock':
                r = Resource('stateblock', c.no)
                r.values = dict(st.values)   # an "all" block, approximately
                self.objects[ref(a.get('ppSB'))] = r
            elif n == 'IDirect3DStateBlock9::Capture':
                r = self.objects.get(a['this'])
                if r is not None:
                    r.values = {k: st.values.get(k) for k in r.values}
            elif n == 'IDirect3DStateBlock9::Apply':
                r = self.objects.get(a['this'])
                if r is not None:
                    st.values.update(r.values)
                    st.sync()
            elif n == 'IDirect3DDevice9::Clear':
                clears.append('%s col=%08x z=%s s=%s' % (str(a.get('Flags')).replace('D3DCLEAR_', ''),
                                                          (a.get('Color') or 0) & 0xffffffff, a.get('Z'),
                                                          a.get('Stencil')))
            elif n == 'IDirect3DDevice9::Present':
                self.frames.append((frame_start, c.no))
                frame_start = None
            elif n.startswith('IDirect3DDevice9::Draw'):
                self.draws.append(self._draw(c, st, len(self.frames), clears))
                clears = []
            elif n.startswith('IDirect3DDevice9::Set'):
                key_val = st.apply(n[len('IDirect3DDevice9::Set'):], a)
                if recording is not None and key_val is not None:
                    recording[key_val[0]] = key_val[1]

    @staticmethod
    def texture_label(r):
        """RT:<size fmt> for render targets, <size fmt>#<content hash> for uploaded textures."""
        u = r.desc.get('Usage')
        if isinstance(u, str) and 'RENDERTARGET' in u:
            return 'RT:' + r.size_fmt()
        if r.content:
            return '%s#%s' % (r.size_fmt(), r.content[:8])
        return r.size_fmt() + '#?'

    def name(self, p):
        if not p:
            return None
        r = self.objects.get(p)
        if r is None:
            if p in self.surface_of:
                tex, level = self.surface_of[p]
                t = self.objects.get(tex)
                return '%s/L%s' % ('tex?' if t is None else self.texture_label(t), level)
            return 'obj?%x' % p
        if r.kind == 'texture':
            return self.texture_label(r)
        return r.label or ('%s %s' % (r.kind, r.size_fmt()))

    def _draw(self, c, st, frame, clears):
        a = c.args
        d = Draw()
        d.no = c.no
        d.frame = frame
        d.call = c.name[18:]
        d.clears = clears
        d.rt = self.name(st.rt) if st.rt else 'backbuffer'
        d.ds = self.name(st.ds)
        d.viewport = st.viewport
        if 'Indexed' in c.name:
            pc = a.get('primCount', a.get('PrimitiveCount'))
            d.prim = (str(a.get('PrimitiveType')).replace('D3DPT_', ''), pc,
                      a.get('NumVertices', a.get('NumVertexIndices')))
            ib = self.objects.get(st.ib) if st.ib else None
            d.ib = (ib.desc.get('Length'), str(ib.desc.get('Format')).replace('D3DFMT_', '')) if ib else None
            if 'UP' in c.name:
                d.ib = ('UP', a.get('IndexDataFormat'))
        else:
            d.prim = (str(a.get('PrimitiveType')).replace('D3DPT_', ''), a.get('PrimitiveCount'), None)
            d.ib = None
        d.stride = a.get('VertexStreamZeroStride') or (st.streams.get(0) or (0, 0, 0))[2]
        if st.decl:
            d.vfmt = '%s/%s' % (self.name(st.decl), d.stride)
        else:
            d.vfmt = 'fvf[%s]/%s' % (str(st.fvf).replace('D3DFVF_', '').replace(' ', ''), d.stride)
        d.vs = self.name(st.vs) or 'FF'
        d.ps = self.name(st.ps) or 'FF'
        d.ff = d.vs == 'FF' or d.ps == 'FF'
        nstages = 8
        tex = []
        for s in range(nstages):
            p = st.tex.get(s)
            tex.append(self.name(p) if p else None)
        while tex and tex[-1] is None:
            tex.pop()
        d.textures = tex
        d.texlevels = [(self.objects[st.tex[s]].desc.get('Levels') if st.tex.get(s) in self.objects else None)
                       for s in range(len(tex))]
        d.rs = dict(st.rs)
        d.samp = {s: dict(v) for s, v in st.samp.items() if st.tex.get(s)}
        d.tss = {s: dict(v) for s, v in st.tss.items()}
        d.vsc = self._consts(st.vs, st.vsc)
        d.psc = self._consts(st.ps, st.psc)
        d.xf = {k: st.xf.get(k) for k in ('D3DTS_WORLD', 'D3DTS_VIEW', 'D3DTS_PROJECTION')}
        d.stream0 = st.streams.get(0)
        d.streams = dict(st.streams)
        d.ibp = st.ib
        d.args = dict(a)
        d.fvfraw = st.fvf
        d.declp = st.decl
        return d

    def _consts(self, shader, regs):
        r = self.objects.get(shader) if shader else None
        if r is None or r.kind != 'shader':
            return {}
        out = {}
        for name, (reg, size) in r.desc['consts'].items():
            if reg[0] != 'c':
                continue
            base = int(reg[1:])
            out[name] = tuple(tuple(regs.get(base + k, (None,) * 4)) for k in range(size))
        return out

    def frame_draws(self, frame):
        return [d for d in self.draws if d.frame == frame]


class DeviceState:
    def __init__(self):
        self.rs, self.samp, self.tss = {}, {}, {}
        self.tex, self.streams = {}, {}
        self.vsc, self.psc = {}, {}
        self.xf = {}
        self.vs = self.ps = self.decl = self.fvf = self.ib = None
        self.rt = self.ds = None
        self.viewport = None
        self.values = {}   # flat key -> value: what a state block records and applies

    def sync(self):
        """Rebuild the structured state from the flat one (after a state block's Apply)."""
        for k, v in self.values.items():
            self._set(k, v)

    def _set(self, k, v):
        kind = k[0]
        if kind == 'rs':
            self.rs[k[1]] = v
        elif kind == 'samp':
            self.samp.setdefault(k[1], {})[k[2]] = v
        elif kind == 'tss':
            self.tss.setdefault(k[1], {})[k[2]] = v
        elif kind == 'tex':
            self.tex[k[1]] = v
        elif kind == 'stream':
            self.streams[k[1]] = v
        elif kind == 'vsc':
            self.vsc[k[1]] = v
        elif kind == 'psc':
            self.psc[k[1]] = v
        elif kind == 'xf':
            self.xf[k[1]] = v
        else:
            setattr(self, kind, v)

    def put(self, k, v):
        self.values[k] = v
        self._set(k, v)
        return (k, v)

    def apply(self, method, a):
        if method == 'RenderState':
            return self.put(('rs', a['State']), a['Value'])
        if method == 'SamplerState':
            return self.put(('samp', a['Sampler'], a['Type']), a['Value'])
        if method == 'TextureStageState':
            return self.put(('tss', a['Stage'], a['Type']), a['Value'])
        if method == 'Texture':
            return self.put(('tex', a['Stage']), a['pTexture'])
        if method == 'StreamSource':
            return self.put(('stream', a['StreamNumber']), (a['pStreamData'], a.get('OffsetInBytes'), a.get('Stride')))
        if method == 'Indices':
            return self.put(('ib',), a['pIndexData'])
        if method == 'VertexShader':
            return self.put(('vs',), a['pShader'])
        if method == 'PixelShader':
            return self.put(('ps',), a['pShader'])
        if method == 'VertexDeclaration':
            self.put(('fvf',), None)
            return self.put(('decl',), a['pDecl'])
        if method == 'FVF':
            self.put(('decl',), None)
            return self.put(('fvf',), a['FVF'])
        if method in ('VertexShaderConstantF', 'PixelShaderConstantF'):
            kind = 'vsc' if method[0] == 'V' else 'psc'
            data = a.get('pConstantData') or []
            base = a.get('StartRegister', 0)
            last = None
            for i in range(0, len(data), 4):
                last = self.put((kind, base + i // 4), tuple(data[i:i + 4]))
            return last
        if method == 'Transform':
            m = deref(a.get('pMatrix')) or {}
            return self.put(('xf', a['State']), m.get('m') if isinstance(m, dict) else m)
        if method == 'RenderTarget':
            if a.get('RenderTargetIndex', 0) == 0:
                self.rt = a['pRenderTarget']
            return None
        if method == 'DepthStencilSurface':
            self.ds = a['pNewZStencil']
            return None
        if method == 'Viewport':
            vp = deref(a.get('pViewport')) or {}
            self.viewport = (vp.get('X'), vp.get('Y'), vp.get('Width'), vp.get('Height'))
            return None
        return None


def ref(v):
    return v.v if isinstance(v, Ref) else v


def deref(v):
    return v.v if isinstance(v, Ref) else v


def dump_text(trace):
    """`apitrace dump` of the trace, cached next to it."""
    out = os.path.splitext(trace)[0] + '.dump'
    if not os.path.exists(out) or os.path.getmtime(out) < os.path.getmtime(trace):
        with open(out, 'w', encoding='utf-8', errors='replace') as f:
            subprocess.run([APITRACE, 'dump', '--color=never', trace], stdout=f, stderr=subprocess.DEVNULL,
                           check=True)
    return out
