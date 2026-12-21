"""Raw CD image (2352-byte sectors, optionally + 96 bytes of subchannel) -> plain ISO.

The Internet Archive's Microsoft disc dumps are Alcohol MDF/MDS pairs with 2448-byte
sectors; 7-Zip opens only the cooked 2048-byte form. Mode 1 and Mode 2 Form 1 sectors are
handled (user data at +16 or +24); anything else is refused.

Usage: python tools/toolchain/mdf2iso.py <in.mdf> <out.iso> [sector-size, default 2448]
"""
import sys

SYNC = b'\x00' + b'\xff' * 10 + b'\x00'


def main():
    src, dst = sys.argv[1], sys.argv[2]
    ss = int(sys.argv[3]) if len(sys.argv) > 3 else 2448
    n = bad = 0
    with open(src, 'rb') as f, open(dst, 'wb') as o:
        while True:
            chunk = f.read(ss * 4096)
            if not chunk:
                break
            for i in range(0, len(chunk) - ss + 1, ss):
                s = chunk[i:i + 2352]
                if s[:12] != SYNC:
                    bad += 1
                    o.write(b'\0' * 2048)
                elif s[15] == 1:
                    o.write(s[16:16 + 2048])
                elif s[15] == 2:
                    o.write(s[24:24 + 2048])
                else:
                    raise SystemExit('sector %d: unsupported mode %d' % (n, s[15]))
                n += 1
    print('%d sectors, %d without sync (written as zeros) -> %s' % (n, bad, dst))


if __name__ == '__main__':
    main()
