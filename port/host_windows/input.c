/* port/host_windows/input.c: the pad (dw2host.dll).

   dw2_host->pad reports a DualShock 2 to the port's scePadRead (port/src/services.c): button bits (bit set =
   pressed; select l3 r3 start up right down left l2 r2 l1 r1 triangle circle cross square from bit 0) and the
   two sticks (right x, right y, left x, left y; 0x80 is the centre, 0 is left or up).

   Port 1 is the first XInput controller and the keyboard together; port 2 is the second controller.
   Keyboard (while the window has the focus):
     arrows        directional buttons      W A S D       left stick
     J  square     K  cross     L  circle    I  triangle   (Space is cross too)
     Q  L1         E  R1        1  L2        3  R2
     Enter  start  Backspace  select         Z  L3         C  R3
   F12 or both sticks clicked: a screenshot (screenshots beside the program). */
#include "host.h"

enum { B_SELECT = 1 << 0, B_L3 = 1 << 1, B_R3 = 1 << 2, B_START = 1 << 3, B_UP = 1 << 4, B_RIGHT = 1 << 5,
       B_DOWN = 1 << 6, B_LEFT = 1 << 7, B_L2 = 1 << 8, B_R2 = 1 << 9, B_L1 = 1 << 10, B_R1 = 1 << 11,
       B_TRIANGLE = 1 << 12, B_CIRCLE = 1 << 13, B_CROSS = 1 << 14, B_SQUARE = 1 << 15 };

typedef struct { WORD buttons; BYTE lt, rt; SHORT lx, ly, rx, ry; } xi_gamepad;
typedef struct { DWORD packet; xi_gamepad pad; } xi_state;
typedef DWORD (WINAPI *xi_get_state_t)(DWORD, xi_state *);
static xi_get_state_t xi_get_state;

void input_init(void)
{
    static const char *dlls[3] = { "xinput1_4.dll", "xinput1_3.dll", "xinput9_1_0.dll" };
    int i;
    for (i = 0; i < 3 && !xi_get_state; i++) {
        HMODULE m = LoadLibraryA(dlls[i]);
        if (m)
            xi_get_state = (xi_get_state_t)GetProcAddress(m, "XInputGetState");
    }
    host_log(xi_get_state ? "controllers: XInput" : "controllers: XInput not available, keyboard only");
}

static unsigned char axis(int v, int invert)
{
    int a = invert ? -v - 1 : v;          /* -32768..32767 */
    a = (a + 32768) >> 8;
    return (unsigned char)(a < 0 ? 0 : a > 255 ? 255 : a);
}

static int down(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }

int input_pad(int port, unsigned int *buttons, unsigned char sticks[4])
{
    unsigned int b = 0;
    int present = 0;
    xi_state s;
    sticks[0] = sticks[1] = sticks[2] = sticks[3] = 0x80;
    if (xi_get_state && port >= 0 && port < 2 && xi_get_state((DWORD)port, &s) == 0) {
        WORD w = s.pad.buttons;
        present = 1;
        if (w & 0x0001) b |= B_UP;
        if (w & 0x0002) b |= B_DOWN;
        if (w & 0x0004) b |= B_LEFT;
        if (w & 0x0008) b |= B_RIGHT;
        if (w & 0x0010) b |= B_START;
        if (w & 0x0020) b |= B_SELECT;
        if (w & 0x0040) b |= B_L3;
        if (w & 0x0080) b |= B_R3;
        if (w & 0x0100) b |= B_L1;
        if (w & 0x0200) b |= B_R1;
        if (w & 0x1000) b |= B_CROSS;
        if (w & 0x2000) b |= B_CIRCLE;
        if (w & 0x4000) b |= B_SQUARE;
        if (w & 0x8000) b |= B_TRIANGLE;
        if (s.pad.lt > 30) b |= B_L2;
        if (s.pad.rt > 30) b |= B_R2;
        sticks[0] = axis(s.pad.rx, 0);
        sticks[1] = axis(s.pad.ry, 1);
        sticks[2] = axis(s.pad.lx, 0);
        sticks[3] = axis(s.pad.ly, 1);
        {   /* both sticks clicked: a screenshot (video.c) */
            static int both_was[2];
            int both = (w & 0x00c0) == 0x00c0;
            if (both && !both_was[port])
                video_screenshot();
            both_was[port] = both;
        }
    }
    if (port == 0) {
        present = 1;
        if (video_focused) {
            if (down(VK_UP)) b |= B_UP;
            if (down(VK_DOWN)) b |= B_DOWN;
            if (down(VK_LEFT)) b |= B_LEFT;
            if (down(VK_RIGHT)) b |= B_RIGHT;
            if (down(VK_RETURN)) b |= B_START;
            if (down(VK_BACK)) b |= B_SELECT;
            if (down('J')) b |= B_SQUARE;
            if (down('K') || down(VK_SPACE)) b |= B_CROSS;
            if (down('L')) b |= B_CIRCLE;
            if (down('I')) b |= B_TRIANGLE;
            if (down('Q')) b |= B_L1;
            if (down('E')) b |= B_R1;
            if (down('1')) b |= B_L2;
            if (down('3')) b |= B_R2;
            if (down('Z')) b |= B_L3;
            if (down('C')) b |= B_R3;
            if (down('A')) sticks[2] = 0x00;
            if (down('D')) sticks[2] = 0xff;
            if (down('W')) sticks[3] = 0x00;
            if (down('S')) sticks[3] = 0xff;
        }
    }
    *buttons |= b;
    return present;
}
