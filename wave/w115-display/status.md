# Horse-frame follow-up

- renew_frame_horse improved from 50 to 31. Its rider link now uses the shared HorseInfo view, and the output stores name the rider's embedded HorseFrame fields. The original s3 horse-base copy, 160-byte frame and three rider lookups all reproduce. The rider byte remains unsigned, matching the LBU at 0x24be28.
- The exact horse normal_action target at 0x24b558 returns int. CollisionDetectLine sign-extends the fifth argument at entry, so its collision mode is a signed short. Both prototype corrections preserved the previous code.
- Eight builds including the final source. The final whole verifier returns MISMATCH at 1108/1104 B, with 19 grounded relocations and all 52 owned literal bytes matching. The only remaining instruction differences derive from the two rider motion comparisons being folded into one unsigned range test. No shared declarations, profiles or exact source changed.
