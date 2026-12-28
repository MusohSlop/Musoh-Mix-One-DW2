/* Exercise the Linux host with SDL2 virtual controllers. Run with
   tools/pc_port/check_controllers.sh. The hint for button placement is
   checked here. A virtual device cannot test the physical Switch driver. */
#define DW2_TEST_LINUX_INPUT
#include "../host_linux/host_linux.c"
#undef NDEBUG
#include <assert.h>

typedef struct {                          /* SDL_VirtualJoystickDesc, version 1 */
    uint16_t version, type, naxes, nbuttons, nhats, vendor_id, product_id, padding;
    uint32_t button_mask, axis_mask;
    const char *name;
    void *user, (*update)(void *), (*player)(void *, int);
    int (*rumble)(void *, uint16_t, uint16_t), (*triggers)(void *, uint16_t, uint16_t), (*led)(void *, uint8_t, uint8_t, uint8_t),
        (*effect)(void *, const void *, int);
} virtual_pad;
static int (*attach)(const virtual_pad *), (*detach)(int), (*set_button)(void *, int, uint8_t), (*set_axis)(void *, int, int16_t);
static void *(*joystick)(void *);
static void (*update)(void);
static const char *(*get_hint)(const char *);
static int shaken[4][2];
static uint8_t keys[512];
static const uint8_t *keyboard(int *count) { if (count) *count = sizeof keys; return keys; }

static int shake(void *user, uint16_t low, uint16_t high) { int *s = user; s[0] = low; s[1] = high; return 0; }

static int add(int vendor, int product, const char *name, int n)
{
    virtual_pad d;
    int i;
    memset(&d, 0, sizeof d);
    d.version = 1; d.type = 1; d.naxes = 6; d.nbuttons = 15;
    d.vendor_id = (uint16_t)vendor; d.product_id = (uint16_t)product; d.name = name;
    d.user = shaken[n]; d.rumble = shake;
    i = attach(&d);
    assert(i >= 0);
    pads_scan();
    return i;
}
static void *pad_of(const char *name)
{
    int i;
    for (i = 0; i < 4; i++)
        if (pads[i] && !strcmp(SDL_GameControllerName(pads[i]), name)) return pads[i];
    return 0;
}
static void button(void *p, int b, int on) { set_button(joystick(p), b, (uint8_t)on); update(); }
static void axis(void *p, int a, int v) { set_axis(joystick(p), a, (int16_t)v); update(); }
static unsigned int read0(unsigned char s[4]) { unsigned int b = 0; assert(host_pad(0, &b, s) == 1); return b; }
static int kind(void) { return host_prompt(-1, 0, 0) & 255; }

int main(void)
{
    /* the pad's bit of each of SDL's buttons */
    static const signed char bit[15] = { 14, 13, 15, 12, 0, -1, 3, 1, 2, 10, 11, 4, 6, 7, 5 };
    void *lib = dlopen("libSDL2-2.0.so.0", RTLD_NOW), *sw, *xb, *ps;
    unsigned char s[4];
    unsigned int b;
    char t[24];
    int i, was;
    assert(lib);
#define X(ret, name, args) name = dlsym(lib, #name); assert(name);
    SDL_FUNCS(X)
#undef X
    sdl_rumble = dlsym(lib, "SDL_GameControllerRumble");
    sdl_ticks = dlsym(lib, "SDL_GetTicks");
    sdl_type = dlsym(lib, "SDL_GameControllerGetType");
    sdl_vendor = dlsym(lib, "SDL_GameControllerGetVendor");
    sdl_product = dlsym(lib, "SDL_GameControllerGetProduct");
    attach = dlsym(lib, "SDL_JoystickAttachVirtualEx");
    detach = dlsym(lib, "SDL_JoystickDetachVirtual");
    set_button = dlsym(lib, "SDL_JoystickSetVirtualButton");
    set_axis = dlsym(lib, "SDL_JoystickSetVirtualAxis");
    joystick = dlsym(lib, "SDL_GameControllerGetJoystick");
    update = dlsym(lib, "SDL_GameControllerUpdate");
    get_hint = dlsym(lib, "SDL_GetHint");
    assert(attach && detach && set_button && set_axis && joystick && update && get_hint);
    sdl_hints();
    assert(!strcmp(get_hint("SDL_GAMECONTROLLER_USE_BUTTON_LABELS"), "0"));
    assert(SDL_Init(SDL_INIT_GAMECONTROLLER_ | SDL_INIT_EVENTS_ | SDL_INIT_VIDEO_) == 0);
    SDL_GetKeyboardState = keyboard;

    /* nothing there: the keyboard's */
    assert(!read0(s) && kind() == DW2_PROMPT_KEYS && host_prompt(14, t, sizeof t) == 266 + 4 && !strcmp(t, "K"));
    /* an Xbox controller first (as the Steam Deck's own controls are), then a Switch one */
    add(0x045e, 0x02ea, "Xbox", 0);
    assert(!read0(s) && kind() == DW2_PROMPT_XBOX);
    add(0x057e, 0x2009, "Switch", 1);
    xb = pad_of("Xbox"); sw = pad_of("Switch");
    assert(xb && sw && pads[0] == xb);
    /* Start is already down in the first report from a new controller. */
    button(sw, CB_START, 1);
    assert(read0(s) == 1u << 3 && pads[0] == sw && kind() == DW2_PROMPT_SWITCH);
    button(sw, CB_START, 0);
    assert(!read0(s));
    for (i = 0; i < 15; i++) {
        button(sw, i, 1);
        b = read0(s);
        assert(b == (bit[i] < 0 ? 0 : 1u << bit[i]) && (bit[i] < 0 || pads[0] == sw));
        button(sw, i, 0);
        assert(!read0(s));
    }
    was = host_prompt(-1, 0, 0);
    assert((was & 255) == DW2_PROMPT_SWITCH && host_prompt(14, t, sizeof t) == 12 && !strcmp(t, "B"));
    assert(host_prompt(12, t, sizeof t) == 15 && !strcmp(t, "X") && host_prompt(8, t, sizeof t) == 16 && !strcmp(t, "ZL"));
    keys[SC('K')] = 1;
    assert(read0(s) == 1u << 14 && kind() == DW2_PROMPT_KEYS);
    keys[SC('K')] = 0;
    axis(sw, CA_LX, 6500);
    assert(!read0(s) && kind() == DW2_PROMPT_KEYS);
    axis(sw, CA_LX, 0);
    axis(sw, CA_RT, 26000);
    assert(read0(s) == 1u << 9 && kind() == DW2_PROMPT_SWITCH);
    axis(sw, CA_RT, -32768);
    assert(!read0(s));
    was = host_prompt(-1, 0, 0);
    /* the idle pad's drift changes nothing; its button does, but not while the other's is held */
    axis(xb, CA_LX, 9000);
    for (i = 0; i < 100; i++) assert(!read0(s) && host_prompt(-1, 0, 0) == was);
    button(sw, 0, 1);
    button(xb, 1, 1);
    assert(read0(s) == 1u << 14 && pads[0] == sw);
    button(xb, 1, 0);
    button(sw, 0, 0);
    read0(s);
    host_rumble(0, 1, 100);
    assert(shaken[1][0] == 25700 && !shaken[0][0]);
    button(xb, 1, 1);
    assert(read0(s) == 1u << 13 && pads[0] == xb && kind() == DW2_PROMPT_XBOX && !shaken[1][0]);
    button(sw, CB_X, 1);
    b = 0;
    assert(host_pad(1, &b, s) && b == 1u << 15 && kind() == DW2_PROMPT_XBOX);
    button(sw, CB_X, 0);
    host_rumble(0, 0, 0);
    button(xb, 1, 0);
    axis(xb, CA_LX, 0);
    read0(s);
    /* a stick pushed picks a controller up too */
    axis(sw, CA_LY, -30000);
    assert(!read0(s) && s[3] < 16 && kind() == DW2_PROMPT_SWITCH);
    axis(sw, CA_LY, 0);
    /* PlayStation and Steam ones */
    add(0x054c, 0x0ce6, "DualSense", 2);
    add(0x28de, 0x1205, "Deck", 3);
    ps = pad_of("DualSense");
    read0(s);
    button(ps, 0, 1);
    assert(read0(s) == 1u << 14 && kind() == DW2_PROMPT_PS && host_prompt(0, t, sizeof t) == 5 && !strcmp(t, "CREATE"));
    button(ps, 0, 0);
    read0(s);
    /* Older SDL versions expose the USB IDs without a controller type. */
    sdl_type = NULL;
    assert(!read0(s) && kind() == DW2_PROMPT_PS);
    assert(host_prompt(0, t, sizeof t) == 5 && !strcmp(t, "CREATE"));
    sdl_type = dlsym(lib, "SDL_GameControllerGetType");
    button(pad_of("Deck"), 6, 1);
    assert(read0(s) == 1u << 3 && kind() == DW2_PROMPT_STEAM);
    button(pad_of("Deck"), 6, 0);
    read0(s);
    /* the chosen kind stays whatever is used */
    host_region = 0;
    set.prompts = DW2_PROMPT_KEYS;
    assert(kind() == DW2_PROMPT_KEYS);
    set.prompts = DW2_PROMPTS_ORIGINAL;
    assert(kind() == DW2_PROMPT_GAME);
    set.prompts = 0;
    /* unplugged: the next one's */
    for (i = 3; i >= 0; i--) if (detach(i)) printf("detach %d: %s\n", i, SDL_GetError());
    update();
    pads_scan();
    assert(!pads[0] && !read0(s) && kind() == DW2_PROMPT_KEYS);
    /* Steam Input can expose only a virtual Xbox-shaped controller.
       The Deck still needs its own prompts and both sticks. */
    setenv("SteamDeck", "1", 1);
    add(0x28de, 0x11ff, "Steam Input", 0);
    xb = pad_of("Steam Input");
    button(xb, CB_A, 1);
    axis(xb, CA_RX, 30000);
    assert((read0(s) & (1u << 14)) && kind() == DW2_PROMPT_STEAM && s[0] > 230);
    button(xb, CB_A, 0);
    axis(xb, CA_RX, 0);
    setenv("SteamDeck", "0", 1);
    assert(!read0(s) && kind() == DW2_PROMPT_XBOX);
    assert(!detach(0));
    pads_scan();
    unsetenv("SteamDeck");
    sdl_type = NULL;
    add(0x057e, 0x2006, "Left", 0);
    assert(!read0(s) && kind() == DW2_PROMPT_SWITCH);
    assert(host_prompt(14, t, sizeof t) == 12 && !strcmp(t, "<"));
    assert(host_prompt(3, t, sizeof t) == 4 && !strcmp(t, "-"));
    assert(!detach(0));
    update();
    pads_scan();
    add(0x057e, 0x2007, "Right", 0);
    assert(!read0(s) && kind() == DW2_PROMPT_SWITCH);
    assert(host_prompt(14, t, sizeof t) == 12 && !strcmp(t, "A"));
    assert(host_prompt(3, t, sizeof t) == 4 && !strcmp(t, "+"));
    assert(!detach(0));
    update();
    pads_scan();
    SDL_Quit();
    dlclose(lib);
    puts("Passed SDL controller selection, drift, vibration and prompt tests");
    return 0;
}
