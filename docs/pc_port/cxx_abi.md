# DW2 PC port: the C++ ABI (findings and plan)

Status 2026-11-29: done another way than the options below. The units that say `virtual` are rewritten at PC
compile time (`tools/pc_port/cxx_virtual.py`: explicit vtable pointer, calls through the `_vt$` tables), so no
source was converted; destructor arguments, start-up functions and shared statics are `pc_link.py`'s and
`pc_statics.py`'s (BUILD_PLAN, "The attract opening"). Since 2026-11-30 a `delete` goes through the object's
table as well, and every destructor frees its object when its second argument asks (BUILD_PLAN, "The opening
frees what it allocates"). What follows is the 2026-11-27 text.

Status 2026-11-27: measured, nothing changed yet. Part of phase 2 (portable source) and a precondition of the
phase 3 PC link. Numbers are *measured* on the JP build.

## What GCC 2.9 does (EE compiler probes)

| Class | EE (GCC 2.9) | PC (GCC 14, -m32) |
|---|---|---|
| `struct A { int a; float b; virtual void f(); int c; }` | a 0, b 4, c 8, vptr 12, size 16 | vptr 0, a 4, b 8, c 12, size 16 |
| `struct B { virtual void f(); int a; }` | a 0, vptr 4 | vptr 0, a 4 |
| `struct C : A { int d; virtual void g(); }` | A's members as above, d 16 (A's vptr reused) | d 16 |
| `struct D : P { int d; virtual void f(); }` (P non-polymorphic) | p 0, d 4, vptr 8 | vptr 0, p 4, d 8 |
| `struct G { float v[4] aligned 16; virtual void f(); int g; }` | v 0, g 16, size 32 | v 16, g 32, size 48 |

GCC 2.9 places the vtable pointer **after the members of the class that first declares a virtual function**,
and derived classes reuse that slot. Modern GCC places it at offset 0. Every member offset in a polymorphic
hierarchy therefore differs. The layout audit (`phase2_portable.md`) finds exactly five such classes with a size
difference: `CBaseObj`, `CFixModelObj`, `CEffect2D`, `CEffect3D` and `CLocus`. Most others differ in offsets only.

GCC 2.9 vtables (`_vt$<class>`, now proven data in the `_data.c` sources) are arrays of 8-byte entries
`{delta, function}`; entry 0 is the type-info function (`__tf<class>`), followed by the virtual functions. For
example `_vt$13bad_exception = {0, __tf13bad_exception, 0, <dtor>, …}`.

## How the matched C++ code is written (730 `game_cpp` functions in 389 units)

* **169 units are C sources** that implement GCC 2.9's object model by hand. Constructors store the vtable
  pointer explicitly (`*(void**)self = _vt$10CBaseScene`), destructors store it at its GCC 2.9 offset, virtual
  calls index the `_vt$` tables, and functions are defined under their GCC 2.9 mangled names (`__10CBaseScene`,
  `_$_8CScene04`).
* **220 units are C++ sources.** Many declare only the parts of each class they need, as "view" structs with
  padding arrays that encode the PS2 offsets (150 units use padding views). They call other functions by GCC 2.9
  mangled name through `extern "C"` (166 units).
* **61 files use real C++ `virtual`** (43 legacy, 18 under `src/`, about 3,500 lines). On the PC, a modern
  compiler lowers them with its own ABI: vptr at 0 and its own vtables.
* 480 of the 730 functions are already defined under their GCC 2.9 name. **249 are defined as C++ member
  functions** (180 legacy, 69 `src/`), which a modern compiler names with Itanium mangling
  (`_ZN10CBaseScene6CreateEss`), while their callers use the GCC 2.9 name (`Create__10CBaseSceness`).

## What the PC build needs

1. **One object model for the whole program, and it has to be GCC 2.9's.** The hand-written units, the padding
   views and the vtable data all assume the GCC 2.9 layout, so the 61 `virtual` files must not use the compiler's
   own vptr on the PC. On the PC each of them has to be written in the explicit style the 169 C units already
   use: an explicit vptr member at the GCC 2.9 offset, vtable-pointer stores in constructors and destructors, and
   virtual calls through `_vt$` entries (`{delta, function}`).
2. **One symbol name per function, and it should be the GCC 2.9 name.** After compiling, each PC object's
   Itanium-mangled definitions (and references) are renamed to the GCC 2.9 names with `objcopy --redefine-syms`.
   The map comes from a small GCC 2.9 demangler for the names in `functions.csv`; binutils 2.44 no longer has
   one. The map is checked: every one of the 249 functions must map to exactly one PC symbol. No source changes.

## Options for item 1 (the 61 `virtual` files)

| Option | Work | Risk |
|---|---|---|
| **A. Migrate the 43 legacy files to `src/` units** (the project's existing migration path, re-proven by the five-region link). Then give all 61 a hand-written `#if DW2_PLATFORM == DW2_PLATFORM_PC` branch in the explicit GCC 2.9 style. | about 3,500 lines to convert; each file is proven on its own (PS2 bytes) and compiled for PC | low: same conventions as the 169 C units; the PS2 text is unchanged |
| B. A clang-based lowering tool at PC build time (rewrite `virtual` classes, calls, constructors) | a new C++ tool; needs clang on the build guest (the toolchain approval in the plan) | medium: a general C++ rewriter is easy to get subtly wrong |
| C. Consolidate the C++ code into real shared class headers and use the modern ABI everywhere; rewrite the 169 C units and the vtable data to match | the largest change; the end state is clean C++ | high now; better as a later clean-up once the port runs |

**Recommendation: A, with the name map of item 2.** It keeps the project's conventions, can be done and proven
one file at a time, and does not need a new toolchain. C remains possible later, once the PC build works
and can be tested against the original.
