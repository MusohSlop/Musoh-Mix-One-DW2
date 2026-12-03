# Lane native-m64-data: 64-bit, the data units' pointer words and the file-backed structures

Read first: docs/pc_port/native/lanes/README.md, docs/pc_port/native/HANDOFF.md ("The task" and "Tools"),
NATIVE_PLAN.md sections 1, 13 (Step 9, "64-bit") and 15 and its Progress status block, AGENTS.md's last section,
BUILD_PLAN.md section 5.1, docs/pc_port/native/memory/README.md, [data64.md](../memory/data64.md),
[files.md](../memory/files.md), and the "file offset made a pointer" and "pointer kept in an integer" rows of
[pointers64.md](../memory/pointers64.md).

## Where things stand (main e300363f, 2026-12-03)

Steps 1-8 and 10.1-10.3 are done; Step 9 items 1-5 are merged (native-map); main finishes items 6-7 (the renderer
names by whole addresses, the game thread on the host's stack, the data and heap at any address, ps2mem.c deleted)
and then switches the build to `-m64` (pc_link.py, build.sh, the hosts, pc_model.py, abi_shims.py). Daniel decided
64-bit goes with Step 9 (NATIVE_PLAN 16, decision 5). This lane and lane native-m64-types do the game-side work
the `-m64` build needs, so that main's switch finds the sources ready. The 32-bit build must stay exactly as it is
while you work: every change keeps the 32-bit PC build's bytes and behaviour (a pointer is 4 bytes there).

## Goal

1. **The data units' pointer words** (data64.md: 644 lines, 1280 words, 32 files). Each `u_int` table that holds
   `(u_int)symbol` words gets a type: an array of pointers, or a structure with pointer members, under the PC guard,
   so the words are real pointers on x86-64. The PS2 text stays in the `#else` branch, byte for byte. Prefer
   extending the drafting tool (`tools/data_units.py` writes the drafts from the inventory's owners: BUILD_PLAN.md
   phase 1 step 3) or a small generator of your own over hand edits; every consumer that reads such a table by
   word offset (`*(u_int *)(table + n)`, `tbl[k*4+2]`) must agree with the new type: find the readers (the
   inventory's xrefs, grep) and give them the typed view under the PC guard too. Tables that are DMA packets (GIF/VIF
   words) are gone with Step 6: check, and delete what no PC unit reads.
2. **The file-backed structures** (files.md: 15 loaders). The field stays 32 bits and keeps the file offset; a
   macro `DW2_FILE_PTR(base, field)` (the field itself on the PS2, `(T *)((char *)base + field)` on the PC) is used
   where it is read, and the relocating loop leaves the field alone under the PC guard; a size assertion for each
   structure (the form in `init_vertex_anim`). `maindata.w3e30` (an int read as a pointer): an index or the pointer
   kept beside it, keeping maindata's layout (it is hashed by the tick digest and viewed by offset in many units).
   `movie.c:331` (`(u32)path < 0x00100000`) is main's: leave it.
3. **Test** after every commit: build the US PC image 32-bit and run the lockstep Free Mode A/B against main's
   baseline (digest identical, frames 30/30; a pure pointer move proved by `DW2_DIGESTDUMP` dumps, every differing
   word by the same amount); `verify5.sh` for every edited game unit (each still matches the PS2 in every release
   where it matched at the parent); and the 64-bit compile check: `m64_audit.py casts` / the x86-64 compile of each
   edited unit must show no diagnostic left for the rows you closed. Run the soak and the opening and the other four
   releases' Free Mode (`standing5.sh`) before handing back.
4. Regenerate data64.md, files.md and pointers64.md (memory_report.py) at the end: their rows for this lane all
   closed, or listed with why not.

## Files

**native-m64-data owns** the data units (`src/**/_data.c`) and their consumers' PC branches where they read those
tables, the loaders and structures of files.md, `tools/data_units.py` (the drafting tool; a new generator beside it
is fine), and data64.md / files.md. Shared with native-m64-types: `include/*.h` (small separate hunks; the other
lane owns structure definitions that several units view), `memory_report.py`, `m64_audit.py`. Must not edit:
`port/` (main's: Step 9 runs there now; describe a port change you need in the hand-back), `pc_link.py`, the hosts.

## Hand-back

Commits on `native-m64-data` (merge main before the final A/B), this file's State, a Progress entry in
NATIVE_PLAN.md on the branch, and a final message: what is typed, what remains for the `-m64` switch, the tests.

## State

- 2026-12-03: lane opened by main from e300363f (branch `native-m64-data`, worktree `..\worktrees\native-m64-data`).

## Log
