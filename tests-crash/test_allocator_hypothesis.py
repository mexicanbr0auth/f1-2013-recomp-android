#!/usr/bin/env python3
"""Host model of the guest pool allocator + tagged-list path (no game data).

Models, from the generated PPC in the extracted project:
  sub_82F7C378 / sub_82F7CA10  exact-size bump: ret=cursor; cursor+=size
  sub_83012CD8                 q=alloc(8); q+4=q|1; q+0=(q+4)|1
  sub_83009660                 n=alloc(96); n+8=count; n+12=cap;
                               n+0=q+0; q+4=n; n+4=q|1; q+0=n+4
  sub_83005B28                 if load(q+16)!=0: helper(owner=load(q+12))
  sub_82F88B10                 clone+8=load(owner+4); store(clone,owner+4)
  sub_8300C2D8 (count->0)      unlink: q+0=n+0; store(q|1,(n+0)&~1)

Question tested: is the crash an artifact of q not being 16-aligned or of
the exact-size bump making n adjacent at q+8?
"""
import struct

class Mem:
    def __init__(self): self.b = bytearray(0x10000); self.base = 0xFCDF0000
    def _o(self, a): return a - self.base
    def load(self, a): return struct.unpack_from(">I", self.b, self._o(a))[0]
    def store(self, a, v): struct.pack_into(">I", self.b, self._o(a), v & 0xFFFFFFFF)

class Bump:
    """Guest pool fast path: no rounding, no header, no minimum block."""
    def __init__(self, cursor, min_block=0, align=1):
        self.cursor, self.min_block, self.align = cursor, min_block, align
    def alloc(self, size):
        if self.align > 1:
            self.cursor = (self.cursor + self.align - 1) & ~(self.align - 1)
        ret = self.cursor
        self.cursor += max(size, self.min_block)
        return ret

def run(cursor, clone, min_block=0, align=1, align_down=False, count=4):
    m, pool = Mem(), Bump(cursor, min_block, align)
    q = pool.alloc(8)                       # sub_83012CD8, r4=8
    m.store(q + 4, q | 1)
    m.store(q + 0, (q + 4) | 1)
    n = pool.alloc(96)                      # sub_83009660, (10+2)*8
    m.store(n + 12, 10); m.store(n + 8, count)
    m.store(n + 0, m.load(q + 0)); m.store(q + 4, n)
    m.store(n + 4, q | 1); m.store(q + 0, n + 4)
    pre = (m.load(q), m.load(q + 4), m.load(q + 8), m.load(q + 12), m.load(q + 16))
    owner = m.load(q + 12)                  # sub_83005B28: lwz r5,12(r28)
    gate = m.load(q + 16)                   #              lwz r11,16(r28)
    ea = owner + 4                          # sub_82F88B10: lwz/stw 4(r30)
    if align_down: ea &= ~3
    in_window = m.base <= ea < m.base + len(m.b) - 4
    loaded = m.load(ea) if in_window else None
    if in_window: m.store(ea, clone)
    # drain unlink when count reaches 0 (sub_8300C2D8 0x8300C388..398)
    m.store(q + 0, m.load(n + 0))
    fault_ea = m.load(n + 0) & ~1
    return dict(q=q, n=n, pre=pre, owner=owner, gate=gate, ea=ea,
                loaded=loaded, q8=m.load(q + 8), q4=m.load(q + 4),
                fault_ea=fault_ea)

CLONE = 0xFCDFD634
# 1. Observed v188/v190/v191 state reproduced exactly.
r = run(0xFCDFC76C, CLONE)
assert (r["q"], r["n"]) == (0xFCDFC76C, 0xFCDFC774), r
assert r["pre"] == (0xFCDFC778, 0xFCDFC774, 0xFCDFC771, 0xFCDFC76D, 4), r
assert r["owner"] == 0xFCDFC76D and r["ea"] == 0xFCDFC771, r
assert r["loaded"] == 0xDFC774FC and r["q8"] == 0x34DFC771, r
assert r["fault_ea"] == 0x34DFC770, r
print(f"1 observed: q={r['q']:#010x} n=q+8 owner=q|1 ea=q+5 "
      f"q+8={r['q8']:#010x} unlink_ea={r['fault_ea']:#010x}  CORRUPT")

# 2. 16-aligning q does NOT help: store at q+5 still overwrites q+8 byte 0.
r = run(0xFCDFC760, CLONE)  # q itself 16-aligned, exact bump thereafter
assert r["q"] % 16 == 0 and r["n"] == r["q"] + 8, r
assert r["q8"] == 0x34DFC765 and r["fault_ea"] == 0x34DFC764, r
print(f"2 q 16-aligned: q={r['q']:#010x} q+8={r['q8']:#010x} "
      f"unlink_ea={r['fault_ea']:#010x}  STILL CORRUPT")

# 3. A 16-byte minimum block breaks the caller instead: q+12/q+16 no longer
#    read n+4 (owner) / n+8 (count); gate reads n+0, owner reads padding.
r = run(0xFCDFC76C, CLONE, min_block=16)
assert r["n"] == r["q"] + 16, r
assert r["owner"] == 0 and r["gate"] == 0xFCDFC771, r
print(f"3 min-block16: n=q+16 owner_read={r['owner']:#010x} "
      f"gate_read={r['gate']:#010x}  CALLER CONTRACT BROKEN")

# 4. Only clearing the tag (caller) / align-down (helper) avoids corruption,
#    at the cost of overwriting q+4 (the block pointer) with the clone.
r = run(0xFCDFC76C, CLONE, align_down=True)
assert r["ea"] == 0xFCDFC770 and r["q8"] == 0xFCDFC771, r
assert r["q4"] == CLONE and r["fault_ea"] == 0xFCDFC770, r
print(f"4 align-down/tag-clear: ea=q+4 q+4=clone q+8 intact "
      f"unlink_ea={r['fault_ea']:#010x}  NO CORRUPTION (but q+4 clobbered)")

# 5. Survival of the earlier C454 instance was luck of the clone low byte:
#    clone ...BC makes q+8=BCDFC459, whose unlink EA is a valid A-alias.
r = run(0xFCDFC454, 0xFCDFD2BC)
assert r["q8"] == 0xBCDFC459 and r["fault_ea"] == 0xBCDFC458, r
print(f"5 clone low byte BC: q+8={r['q8']:#010x} unlink_ea={r['fault_ea']:#010x} "
      f"valid A-alias, self-heals")

print("PASS: adjacency/alignment are not the artifact; the tagged owner "
      "consumed at EA q+5 is the corrupting step")
