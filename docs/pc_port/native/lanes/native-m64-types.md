# Lane native-m64-types: 64-bit, one definition per object and the pointer casts in game code

Read first: docs/pc_port/native/lanes/README.md, docs/pc_port/native/HANDOFF.md ("The task" and "Tools"),
NATIVE_PLAN.md sections 1, 13 (Step 9, "64-bit"), 14.3 and 15 and its Progress status block, AGENTS.md's last
section, BUILD_PLAN.md section 5.1, docs/pc_port/native/memory/README.md, [layouts64.md](../memory/layouts64.md),
[pointers64.md](../memory/pointers64.md), docs/pc_port/native/layouts/ (lane native-layouts' typed structures) and
docs/pc_port/cxx_abi.md.

## Where things stand (main e300363f, 2026-12-03)

Steps 1-8 and 10.1-10.3 are done; Step 9 items 1-5 are merged (native-map); main finishes items 6-7 and then
switches the build to `-m64` (pc_link.py, build.sh, the hosts, pc_model.py, abi_shims.py). Daniel decided 64-bit
goes with Step 9 (NATIVE_PLAN 16, decision 5) and to leave the C++ object model (decision 6: `cxx_virtual.py` stays
unless 64-bit needs the compiler's own model; NATIVE_PLAN 14.3 item 2). This lane and lane native-m64-data do the
game-side work the `-m64` build needs. The 32-bit build must stay exactly as it is while you work.

## Goal

1. **One definition per object** (layouts64.md: 559 type names change in 64-bit, 186 have more than one EE size).
   A unit's partial view of an object pads where it does not know the members; with 8-byte pointers the views stop
   agreeing. Under the PC guard, each object that holds pointers gets one shared definition in a header (the full
   layout, from the views and the layouts lane's notes), and every view of it uses that definition or reaches the
   object through named members, not padding; a size assertion with the PS2 size for the 32-bit build (a
   `#if` on `__SIZEOF_POINTER__ == 4` keeps the assertion meaningful for 64-bit, where only the offsets of
   file-backed and digest-hashed fields must stay). Order: the types with the most views and units first (the C++
   scene/model classes: CBaseObj, CBaseModelObj, CCamera, CClothObj, CModelData, ... ; then the C units' Unit,
   UnitGroup (unit_algo_one.c's failing checks), group_info, the frame/motion structures), and the
   146_EulerClothObj pad arrays that go negative in 64-bit.
   The object model: decision 6 stands. If a class cannot get a 64-bit-correct layout under `cxx_virtual.py`'s
   rewrite, write why in the Log and propose (do not do) the smallest change for main.
2. **The pointer casts in game code** (pointers64.md, rows "now (64-bit)", the game units' part: pointer arithmetic
   in an integer, pointer compared or tested as a number, pointer kept in an integer): `uintptr_t` / `intptr_t`,
   pointer types, or `(char *)p + n`, under the PC guard. The rows of kind "file offset made a pointer" and the data
   units belong to lane native-m64-data; port/ rows are main's.
3. **Test** after every commit: build the US PC image 32-bit and run the lockstep Free Mode A/B against main's
   baseline (digest identical, frames 30/30); `verify5.sh` for every edited game unit; and the 64-bit compile
   check (`m64_audit.py layout` / `casts` on the edited units: the views now one size, the rows closed). Before
   handing back: the soak, the opening and the other four releases' Free Mode (`standing5.sh`).
4. Regenerate layouts64.md and pointers64.md (memory_report.py) at the end.

## Files

**native-m64-types owns** the game units' structure definitions and views (the `typedef struct ... ViewNNN` at the
top of units, `include/*.h` structure definitions; a new shared header per subsystem is fine, e.g.
`include/pc/objects.h`), the cast sites of goal 2, layouts64.md and pointers64.md. Shared with native-m64-data:
`include/*.h` (small separate hunks), `memory_report.py`, `m64_audit.py`. Must not edit: `port/` (main's), the
data units (`_data.c`, native-m64-data's), `pc_link.py`, `cxx_virtual.py` (describe a change you need), the hosts.

## Hand-back

Commits on `native-m64-types` (merge main before the final A/B), this file's State, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message: which objects have one definition, what remains, the tests.

## State

- 2026-12-03: lane opened by main from e300363f (branch `native-m64-types`, worktree `..\worktrees\native-m64-types`).

## Log
