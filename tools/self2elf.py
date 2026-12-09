"""Unpack a fake-signed PS4 SELF (for example a game's eboot.bin) into a plain ELF for disassembly.

Usage: python tools/self2elf.py <eboot.bin> <out.elf>
Only unencrypted, uncompressed SELFs (fake packages); prints the program headers and the ELF SHA-256.
"""
import struct,sys,hashlib
src,dst=sys.argv[1],sys.argv[2]
d=open(src,'rb').read()
assert d[:4]==b'\x4f\x15\x3d\x1d'
n=struct.unpack_from('<H',d,0x18)[0]
ents=[struct.unpack_from('<QQQQ',d,0x20+i*0x20) for i in range(n)]
eo=0x20+n*0x20
eh=d[eo:eo+64]; phoff=struct.unpack_from('<Q',eh,0x20)[0]; phes,phn=struct.unpack_from('<HH',eh,0x36)
ph=[struct.unpack_from('<IIQQQQQQ',d,eo+phoff+i*phes) for i in range(phn)]
size=max(p[2]+p[5] for p in ph)
out=bytearray(size); out[0:64]=eh; out[phoff:phoff+phn*phes]=d[eo+phoff:eo+phoff+phn*phes]
for props,off,fs,ms in ents:
    if props & 0x800:
        idx=(props>>20)&0xfff
        if props & 0xA: print('entry',idx,'encrypted/compressed props',hex(props)); continue
        out[ph[idx][2]:ph[idx][2]+fs]=d[off:off+fs]
open(dst,'wb').write(out)
for p in ph: print('type %#x flags %x off %#x vaddr %#x filesz %#x memsz %#x'%(p[0],p[1],p[2],p[3],p[5],p[6]))
print('sha256',hashlib.sha256(out).hexdigest())
