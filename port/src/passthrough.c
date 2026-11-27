/* port/src/passthrough.c: game functions that forward their caller's argument registers (PC build only).

   On the EE a function declared without parameters can still hand its own incoming $a0/$a1 to a callee that
   takes them, because nothing touched those registers in between. Some matched units rely on that (they were
   written to produce the original bytes): legacy slot_A36's `fade_proc(void)` calls `fade_set_alpha()` and
   `run_frame(void)` calls `run_frame0()`. On the PC those arguments are gone. These definitions are the same
   functions with the parameters spelled out (as src/game_c/015_fade/fade_proc.c already has fade_proc); pc_link
   weakens a game object's copy of any symbol port/ defines, so these win.

   tools/pc_port/abi_shims.py lists every call that passes fewer arguments than its callee reads (kind
   "missing" in abi_report.json); the forwarding ones are fixed here, the rest pass 0, which the callees in
   those paths ignore or treat as "use the default". */
extern int fade_data[];
void fade_set_alpha(void *pk, int id);
void run_frame0(void *p);

int fade_proc(void *pk, int id)
{
    int end;
    if (fade_data[0]) {
        fade_data[0]--;
        end = 0;
    } else {
        end = 1;
    }
    fade_set_alpha(pk, id);
    return end;
}

void run_frame(void *p)
{
    run_frame0(p);
}
