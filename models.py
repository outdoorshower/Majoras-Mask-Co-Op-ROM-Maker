"""Rebuild the guest bank from the player's own US 1.2 game."""
import json
import struct
from pathlib import Path
from oot import decode


def badges(bank):
    digits = ('010110010010111','111001111100111','111001111001111','101101111001001')
    for slot, digit in enumerate(digits):
        color = (0x3721, 0x4aff, 0xf995, 0xff05)[slot]
        def glyph(bits, start, x, y, scale):
            for i, bit in enumerate(bits):
                if bit == '1':
                    for r in range(scale):
                        for c in range(scale):
                            pixel = (y+i//3*scale+r)*32+x+i%3*scale+c
                            struct.pack_into('>H', bank, start+2*pixel, 0xffff)
        tile = len(bank)-14336+slot*2048
        bank[tile:tile+2048] = struct.pack('>H',color)*1024
        glyph(digit,tile,10,6,4)
        for locked in (0,1):
            start = len(bank)-6144+(slot+4*locked)*768
            bank[start:start+768] = struct.pack('>H',0x1085)*384
            if locked:
                glyph('101101010101101',start,2,1,2)
            glyph('110101110100100',start,10,1,2)
            glyph(digit,start,19,1,2)


def build(raw, base, size):
    bank = bytearray(size)
    bank[:4] = b'CAST'
    rigs = json.loads(Path(__file__).with_name('rigs.json').read_text())
    for i, rig in enumerate(rigs if raw else []):
        offset = rig['offset']
        v, end, a, b = struct.unpack_from('>4I',raw,rig['table'])
        obj = bytearray(decode(raw[a:b]) if b else raw[a:a+end-v])
        assert len(obj) == end-v and offset+4096+len(obj) <= size-14336
        for pos, address in rig['redirect']:
            struct.pack_into('>I',obj,pos,address)
        struct.pack_into('>I',bank,4+4*i,base+offset)
        struct.pack_into('>II',bank,offset,len(rig['joints']),rig['dest'])
        for j, joint in enumerate(rig['joints']):
            struct.pack_into('>4I12f',bank,offset+16+64*j,*joint)
        bank[offset+4096:offset+4096+len(obj)] = obj
    badges(bank)
    return bank
