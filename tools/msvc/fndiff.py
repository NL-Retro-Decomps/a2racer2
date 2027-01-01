#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The a2racer2 contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""fndiff.py: one function of our .obj against the game's, aligned instruction by instruction.

usage: fndiff.py PROG OBJ NAME [0xADDR]

NAME is the source name ('CalculateStearing', 'Class::method', '$E4' for a compiler-made
function of this object); the address comes from the
annotations in the .obj's source directory (src/spel for spel) unless given. Relocation bytes
are masked on our side (shown as '@'), and 32-bit constants of 4+ hex digits read as '@' on
both sides. Two instructions that read alike but refer to another place (the other field of a
record in a global table, another constant) count as different, and show both: {0x47fbe4} in the
game, {name+0x54} in ours. Columns: the GAME on the left, OURS on the right.
"""
import difflib
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone              # noqa: E402
import coff                  # noqa: E402
import objmatch as M         # noqa: E402
from pe import Image, ROOT   # noqa: E402

md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


def norm(s):
    # a masked relocation (0x90 filler) reads as `[reg - 0x6f6f6f70]` where the game has
    # `[reg + addr]`: the same instruction
    return re.sub(r'0x[0-9a-f]{4,}', '@', s).replace('- @', '+ @')


def dis(buf, vma):
    return [(i.address, i.size, norm(i.mnemonic + ' ' + i.op_str)) for i in md.disasm(buf, vma)]


def rows(ops):
    return sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in ops if t != 'equal')


def align(a, b):
    """difflib opcodes for two instruction-text lists, the better of autojunk on and off."""
    best = None
    for junk in (True, False):
        ops = difflib.SequenceMatcher(None, a, b, autojunk=junk).get_opcodes()
        if best is None or rows(ops) < rows(best):
            best = ops
    return best


def ours_masked(ob, sec, start, end):
    data = ob.sections[sec].data
    body = bytearray(coff.body(data, start, end))
    for off, _typ, sym in ob.relocs_in(sec, start, start + len(body)):
        if sym.name == '__except_list':         # fs:[0], which has no address in the game either
            continue
        for j in range(4):
            if 0 <= off - start + j < len(body):
                body[off - start + j] = 0x90
    return bytes(body)


def game_len(prog, addr):
    """The game function's length without its padding, from PROG_funcs.tsv (None if not listed)."""
    import funcs
    for a, n, _ in funcs.load(prog):
        if a == addr:
            b = Image(prog).read(a, n)
            return len(coff.body(b, 0, n))
    return None


def other_refs(img, ob, sec, start, end, addr, pairs, where=None):
    """{k: (the game's address, ours)} of the (game row, our row) PAIRS that refer to another place. What a symbol's
    address is: its annotation in WHERE, or else where most of its uses point. A literal is compared by its bytes."""
    data = ob.sections[sec].data
    rel = [r for r in ob.relocs_in(sec, start, end) if not r[2].name.startswith('$L')]
    found, votes, out = [], {}, {}
    for k, (b, a) in enumerate(pairs):
        if a[1] != b[1]:
            continue
        o = a[0] - addr + start
        for off, typ, sym in rel:
            if not o <= off < o + a[1]:
                continue
            addend = struct.unpack_from('<i', data, off)[0]
            raw = img.read(b[0] + off - o, 4)
            if raw is None or len(raw) < 4 or typ not in (coff.REL_REL32, coff.REL_DIR32):
                continue
            to = struct.unpack('<I', raw)[0]
            if typ == coff.REL_REL32:
                to = (to + b[0] + off - o + 4) & 0xffffffff
            placed = M.key('', sym.name) in (where or {})
            lit = None if placed else M.const_bytes(ob, sym, addend if typ == coff.REL_DIR32 else 0)
            if lit is not None and sym.name.startswith('$T') and off - 2 >= start and data[off - 2] in (0xd8, 0xd9):
                lit = lit[:4]
            found.append((k, to, sym.name, addend, lit))
            if lit is None:
                base = (to - addend) & 0xffffffff
                votes.setdefault(sym.name, {}).setdefault(base, 0)
                votes[sym.name][base] += 1
    for k, to, name, addend, lit in found:
        if lit is not None:
            same = img.read(to, len(lit)) == lit
        else:
            known = (where or {}).get(M.key('', name))
            base = known if known is not None else max(votes[name], key=votes[name].get)
            same = (to - addend) & 0xffffffff == base
        if not same:
            value = ' %g' % struct.unpack('<f', lit)[0] if lit is not None and len(lit) == 4 else ''
            out[k] = ('0x%x' % to, M.plain(name) + ('+0x%x' % addend if addend > 0 else '') + value)
    return out


def split_refs(img, ob, sec, start, end, addr, B, A, ops, where=None):
    """OPS with the rows that only look alike (other_refs) taken out of the equal stretches, and their texts marked"""
    at = [(i, j) for t, i1, i2, j1, j2 in ops if t == 'equal' for i, j in zip(range(i1, i2), range(j1, j2))]
    bad = other_refs(img, ob, sec, start, end, addr, [(B[i], A[j]) for i, j in at], where)
    if not bad:
        return ops
    wrong = set()
    for k, (theirs, ours) in bad.items():
        i, j = at[k]
        B[i] = (*B[i][:2], '%s {%s}' % (B[i][2], theirs))
        A[j] = (*A[j][:2], '%s {%s}' % (A[j][2], ours))
        wrong.add(i)
    out = []
    for t, i1, i2, j1, j2 in ops:
        if t != 'equal':
            out.append((t, i1, i2, j1, j2))
            continue
        s = i1
        for i in range(i1, i2 + 1):
            if i == i2 or (i in wrong) != (s in wrong):
                out.append(('replace' if s in wrong else 'equal', s, i, j1 + s - i1, j1 + i - i1))
                s = i
    return out


def diff(img, ob, sec, start, end, addr, glen=None, where=None):
    """(game rows, our rows, opcodes): GAME is the first sequence, OURS the second. WHERE has the
    addresses of names (objmatch.annotations), to check what the instructions refer to. The game's
    bytes are masked where ours have a jump table (a run of relocations 4 bytes apart), so
    those read alike; elsewhere the game is left as it is (a mask there would cut its
    instructions wherever the two differ in length)."""
    ours = ours_masked(ob, sec, start, end)
    A = dis(ours, addr)
    game = bytearray(img.read(addr, glen or len(ours)))
    offs = sorted(off for off, _typ, _sym in ob.relocs_in(sec, start, start + len(ours)))
    have = set(offs)            # three in a row: `mov [name + reg], offset name` has two
    table = {o + 4 * k for o in offs if o + 4 in have and o + 8 in have for k in range(3)}
    for off in table:
        for j in range(4):
            if 0 <= off - start + j < len(game):
                game[off - start + j] = 0x90
    B = dis(bytes(game), addr)
    return B, A, split_refs(img, ob, sec, start, end, addr, B, A, align([t[2] for t in B], [t[2] for t in A]), where)


def hunks(B, A, ops, context=3):
    """Diff hunks as lists of [tag, game address, our address, text] (tag ' ', '-' game, '+' ours)."""
    sm = difflib.SequenceMatcher(None, [], [])
    sm.get_opcodes = lambda: ops
    out = []
    for grp in sm.get_grouped_opcodes(context):
        h = []
        for t, i1, i2, j1, j2 in grp:
            if t == 'equal':
                h += [[' ', B[i][0], A[j][0], B[i][2]] for i, j in zip(range(i1, i2), range(j1, j2))]
            else:
                h += [['-', B[i][0], 0, B[i][2]] for i in range(i1, i2)]
                h += [['+', 0, A[j][0], A[j][2]] for j in range(j1, j2)]
        out.append(h)
    return out


def find(ob, name):
    for mname, sec, start, end in ob.functions():
        if M.plain(mname) == name or mname == name:
            return sec, start, end
    return None


def main():
    if len(sys.argv) < 4:
        print(__doc__)
        return 2
    prog, obj, name = sys.argv[1:4]
    img = Image(prog)
    ob = coff.Obj(open(obj, 'rb').read())
    hit = find(ob, name)
    if not hit:
        print('%s: not in %s' % (name, obj))
        return 1
    where, _ = M.annotations(os.path.join(ROOT, 'src', prog), prog)
    if len(sys.argv) > 4:
        addr = int(sys.argv[4], 16)
    else:
        addr = where.get(M.synthetic(obj, name) if name.startswith('$E') else name)
        if addr is None:
            print('%s: no FUNCTION annotation in src/%s' % (name, prog))
            return 1
    B, A, ops = diff(img, ob, *hit, addr, game_len(prog, addr), where)
    n = 0
    for t, i1, i2, j1, j2 in ops:
        if t == 'equal':
            continue
        n += max(i2 - i1, j2 - j1)
        for k in range(max(i2 - i1, j2 - j1)):
            b = B[i1 + k] if i1 + k < i2 else None
            a = A[j1 + k] if j1 + k < j2 else None
            print('%-8s %-34s | %-8s %s' % (hex(b[0]) if b else '', b[2] if b else '',
                                            hex(a[0]) if a else '', a[2] if a else ''))
    print('%s: %d instructions, %d differ (game left, ours right; addresses as @)' % (name, len(A), n))


if __name__ == '__main__':
    sys.exit(main())
