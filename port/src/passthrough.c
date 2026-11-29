/* port/src/passthrough.c: game functions that forward their caller's argument registers (PC build only).

   On the EE a function declared without parameters can still hand its own incoming $a0/$a1 to a callee that
   takes them, because nothing touched those registers in between. Some matched units rely on that (they were
   written to produce the original bytes): legacy slot_A36's `fade_proc(void)` calls `fade_set_alpha()` and
   `run_frame(void)` calls `run_frame0()`; slot_A63's `ChargeOfView_Target(void)` calls `ChaseOfView`. On the PC those arguments are gone. These definitions are the same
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

/* legacy slot_A63: `ChargeOfView_Target(void)` calls `ChaseOfView(-220, 500, 700, 12)` and leaves the target and
   direction pointers its caller passed (set_camera_player) in $a0/$a1. With 0 for both, the charge camera
   dereferenced a null pointer on the first charge attack. */
extern int ViewDebFlag;
void ChaseOfView(float *target, float *dir, float off, float near, float far, float speed);

void ChargeOfView_Target(float *target, float *dir)
{
    if (ViewDebFlag == 0)
        ChaseOfView(target, dir, -220.0f, 500.0f, 700.0f, 12.0f);
}

/* 004_view's `int init_model_texture(int *file, int a, int b)` returns load_tim's result through an `int`: on the
   EE that is still load_tim's whole 64-bit TEX0 in $v0, and the callers (weapons, horses, the options screen's
   model) declare it u64 and keep all of it. As an i386 `int` the upper word was lost: texture height, CLUT
   address and format all zero, so those models drew with a one-line texture and no palette (no weapons in any
   hand, riders floating without horses). pc_link.py's PORT_RETURNS names this function so its callers are not
   given a shim that narrows the return. */
void *sec_read(int sector, int count);
unsigned long long load_tim(unsigned int *data, unsigned short x, unsigned short y, int flags, int clut, int skip);
void free(void *p);

unsigned long long init_model_texture(int *file, int a, int b)
{
    void *data = sec_read(file[0], file[1]);
    unsigned long long tex0 = load_tim(data, 0, 0, a, b, 0);
    free(data);
    return tex0;
}
