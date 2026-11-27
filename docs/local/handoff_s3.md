# s3 handoff (EU lane, 2026-11-27 ~02:45Z)

## State
- EU: tip 33c77ad7 gated + recorded (108 newly EU-exact s3 rows; JP/US unchanged).
- Kanji header: branch s3-eu-kanji-header (10f78f4f, include/044_kanji.h EU kc layout: KC_FRONT 0x48de0, 1024 sprites,
  KC_SPRITE_END 0x51a68, KC_SP_ENABLED 0x52b1c, KC_SEAT_FADES 0x52a7c) sent to main for a full proof. matching-s3a has it
  merged plus 10 header-unit EU matches (KPutsSeat, KPutsVifTrans, KPutsLoop, mojidumewx, KWindowCentering, KPutsMain,
  KPutsDotStrLen, tango_tani_kaigyou, KMakeSp); 15 more header users match with the header alone. After main lands the
  header: merge main + matching-s3a into matching-s3, gate, record.
- Open: SetFeedBack (EU halves dy and dh; register tie at +0x80), SetEvSandSmoke0 (36, wants divnop-1104 + 1.0f not
  hoisted; drafts in scratchpad s3d), KPutsStandard (2, put_mode/y store order). Helper s3e was on them.
- Helpers' worktrees s3a..s3d; s3b/s3c/s3d merged into matching-s3.

## EU levers (all rows so far)
- PAL/50 Hz: frame counts x5/6 (FR(n)), but seconds->minutes divisors stay 60 (end_comalgo); per-frame steps x1.2
  (0.1->0.12, 1/120->1/100), heights x1.1 (set_damage0); sceGsResetGraph mode 3; heights 216->256, 448->512; display
  origin 656/72; minimap/screen y shifts; some floats not derivable (use the EU literal, %.9g).
- Literal changes break bindings derivation: write bindings_eu (EU .lit4 0x3e3a80, .rodata 0x3cf300, gp 0x3eba70);
  tools: scratchpad survey/litcmp.py (US vs EU literal values), cmpasm.py (US vs EU listing), kcmap.py (struct offsets).
- Migrated units must not re-own functions another src unit owns (check_changed ownership -> full verification).
- gcc 2.x defers inline functions to the end of the TU: EU OpeningLogoPlay is an inline in main.c, emitted last.
