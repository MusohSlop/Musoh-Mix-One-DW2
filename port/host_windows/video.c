/* port/host_windows/video.c: the game window (dw2host.dll).

   The port's GS (port/src/gs.c) hands every finished frame to dw2_host->present as RGB rows. This file keeps
   the newest one and draws it into the window, scaled to fit with the PS2's 4:3 picture shape (black bars
   around it), with GDI. Alt+Enter or F11 switches between a window and borderless full screen; closing the
   window ends the program. */
#include "host.h"
#include <stdio.h>

static HWND wnd;
static CRITICAL_SECTION frame_lock;
static u8 *frame;                        /* RGB pixels of the newest frame (converted when painted, on the window thread) */
static u32 *bgrx;                        /* the window thread's copy for GDI */
static int bgrx_cap;
static int frame_w, frame_h, frame_cap;
volatile LONG video_frames;
static int fullscreen;
static WINDOWPLACEMENT windowed_place = { sizeof(WINDOWPLACEMENT) };
volatile int video_focused;
static int sharp = -1;                   /* DW2_SHARP=1: nearest-neighbour scaling (hard pixels) */

void video_present(const unsigned char *rgb, int w, int h)
{
    int i, n = w * h;
    if (w <= 0 || h <= 0)
        return;
    EnterCriticalSection(&frame_lock);
    if (n > frame_cap) {
        if (frame)
            VirtualFree(frame, 0, MEM_RELEASE);
        frame = (u8 *)VirtualAlloc(0, (SIZE_T)n * 3, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        frame_cap = frame ? n : 0;
        if (!frame) {
            LeaveCriticalSection(&frame_lock);
            return;
        }
    }
    memcpy(frame, rgb, (size_t)n * 3);    /* the GS thread only copies: it is the busiest thread */
    (void)i;
    frame_w = w;
    frame_h = h;
    LeaveCriticalSection(&frame_lock);
    InterlockedIncrement(&video_frames);
    if (wnd)
        InvalidateRect(wnd, 0, FALSE);
}

static void paint(HWND hw)
{
    PAINTSTRUCT ps;
    RECT rc;
    HDC dc = BeginPaint(hw, &ps);
    int cw, ch, dw, dh, dx, dy;
    GetClientRect(hw, &rc);
    cw = rc.right - rc.left;
    ch = rc.bottom - rc.top;
    /* the largest 4:3 rectangle in the client area */
    if (cw * 3 > ch * 4) { dh = ch; dw = ch * 4 / 3; }
    else { dw = cw; dh = cw * 3 / 4; }
    dx = (cw - dw) / 2;
    dy = (ch - dh) / 2;
    {
        HBRUSH black = (HBRUSH)GetStockObject(BLACK_BRUSH);
        RECT r;
        r.left = 0; r.top = 0; r.right = cw; r.bottom = dy; FillRect(dc, &r, black);
        r.top = dy + dh; r.bottom = ch; FillRect(dc, &r, black);
        r.top = dy; r.bottom = dy + dh; r.right = dx; FillRect(dc, &r, black);
        r.left = dx + dw; r.right = cw; FillRect(dc, &r, black);
    }
    EnterCriticalSection(&frame_lock);
    if (frame && frame_w) {
        BITMAPINFO bi;
        int i, n = frame_w * frame_h, fw = frame_w, fh2 = frame_h;
        if (n > bgrx_cap) {
            if (bgrx) VirtualFree(bgrx, 0, MEM_RELEASE);
            bgrx = (u32 *)VirtualAlloc(0, (SIZE_T)n * 4, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            bgrx_cap = bgrx ? n : 0;
        }
        if (bgrx)
            for (i = 0; i < n; i++)
                bgrx[i] = ((u32)frame[i * 3] << 16) | ((u32)frame[i * 3 + 1] << 8) | frame[i * 3 + 2];
        LeaveCriticalSection(&frame_lock);     /* the stretch is slow; the GS thread must not wait for it */
        memset(&bi, 0, sizeof bi);
        bi.bmiHeader.biSize = sizeof bi.bmiHeader;
        bi.bmiHeader.biWidth = fw;
        bi.bmiHeader.biHeight = -fh2;         /* rows top to bottom */
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        SetStretchBltMode(dc, sharp ? COLORONCOLOR : HALFTONE);   /* smooth unless DW2_SHARP: GDI's HALFTONE filters */
        SetBrushOrgEx(dc, 0, 0, 0);
        if (bgrx)
            StretchDIBits(dc, dx, dy, dw, dh, 0, 0, fw, fh2, bgrx, &bi, DIB_RGB_COLORS, SRCCOPY);
    } else {
        RECT r;
        LeaveCriticalSection(&frame_lock);
        r.left = dx; r.top = dy; r.right = dx + dw; r.bottom = dy + dh;
        FillRect(dc, &r, (HBRUSH)GetStockObject(BLACK_BRUSH));
    }
    EndPaint(hw, &ps);
}

/* ---------------------------------------------------------------- screenshots

   F12, or both sticks clicked on a controller (input.c), saves the newest frame as the game drew it (640 x 448
   after deinterlacing, before the window's scaling) to screenshots\dw2-DATE-TIME.png beside the program. The PNG
   is uncompressed (stored deflate blocks): about 860 KB, written on the window thread. */
#define WM_DW2_SCREENSHOT (WM_APP + 1)

static u32 crc_table[256];

static u32 png_crc(u32 c, const u8 *p, u32 n)
{
    u32 i;
    if (!crc_table[1])
        for (i = 0; i < 256; i++) {
            u32 k, r = i;
            for (k = 0; k < 8; k++) r = (r & 1) ? 0xedb88320u ^ (r >> 1) : r >> 1;
            crc_table[i] = r;
        }
    c = ~c;
    for (i = 0; i < n; i++) c = crc_table[(c ^ p[i]) & 255] ^ (c >> 8);
    return ~c;
}

static void be32(u8 *p, u32 v) { p[0] = (u8)(v >> 24); p[1] = (u8)(v >> 16); p[2] = (u8)(v >> 8); p[3] = (u8)v; }

static void png_chunk(HANDLE f, const char *type, const u8 *data, u32 n)
{
    u8 h[8], t[4];
    DWORD wr;
    u32 c;
    be32(h, n);
    memcpy(h + 4, type, 4);
    WriteFile(f, h, 8, &wr, 0);
    if (n) WriteFile(f, data, n, &wr, 0);
    c = png_crc(png_crc(0, (const u8 *)type, 4), data, n);
    be32(t, c);
    WriteFile(f, t, 4, &wr, 0);
}

static void save_screenshot(void)
{
    char dir[MAX_PATH + 16], path[MAX_PATH + 64];
    SYSTEMTIME st;
    u8 *raw, *z, ihdr[13];
    int w, h, y, i;
    u32 rawn, zn, a1 = 1, a2 = 0, p;
    HANDLE f;
    EnterCriticalSection(&frame_lock);
    w = frame_w;
    h = frame_h;
    if (!frame || !w) {
        LeaveCriticalSection(&frame_lock);
        return;
    }
    rawn = (u32)(w * 3 + 1) * (u32)h;
    raw = (u8 *)VirtualAlloc(0, rawn, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!raw) {
        LeaveCriticalSection(&frame_lock);
        return;
    }
    for (y = 0; y < h; y++) {
        raw[y * (w * 3 + 1)] = 0;                          /* filter: none */
        memcpy(raw + y * (w * 3 + 1) + 1, frame + y * w * 3, (size_t)w * 3);
    }
    LeaveCriticalSection(&frame_lock);
    /* zlib: header, stored blocks of up to 65535 bytes, Adler-32 */
    zn = 2 + rawn + 5 * (rawn / 65535 + 1) + 4;
    z = (u8 *)VirtualAlloc(0, zn, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!z) {
        VirtualFree(raw, 0, MEM_RELEASE);
        return;
    }
    p = 0;
    z[p++] = 0x78; z[p++] = 0x01;
    for (i = 0; (u32)i < rawn; i += 65535) {
        u32 n = rawn - (u32)i > 65535 ? 65535 : rawn - (u32)i;
        z[p++] = (u8)(i + 65535 >= (int)rawn);
        z[p++] = (u8)n; z[p++] = (u8)(n >> 8); z[p++] = (u8)~n; z[p++] = (u8)(~n >> 8);
        memcpy(z + p, raw + i, n);
        p += n;
    }
    for (i = 0; (u32)i < rawn; i++) {
        a1 = (a1 + raw[i]) % 65521;
        a2 = (a2 + a1) % 65521;
    }
    be32(z + p, (a2 << 16) | a1);
    p += 4;
    snprintf(dir, sizeof dir, "%sscreenshots", host_dir);
    CreateDirectoryA(dir, 0);
    GetLocalTime(&st);
    snprintf(path, sizeof path, "%s\\dw2-%04d%02d%02d-%02d%02d%02d-%03d.png", dir, st.wYear, st.wMonth, st.wDay,
             st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    f = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (f != INVALID_HANDLE_VALUE) {
        static const u8 sig[8] = { 0x89, 'P', 'N', 'G', 13, 10, 26, 10 };
        DWORD wr;
        WriteFile(f, sig, 8, &wr, 0);
        be32(ihdr, (u32)w);
        be32(ihdr + 4, (u32)h);
        ihdr[8] = 8; ihdr[9] = 2; ihdr[10] = 0; ihdr[11] = 0; ihdr[12] = 0;   /* 8-bit RGB */
        png_chunk(f, "IHDR", ihdr, 13);
        png_chunk(f, "IDAT", z, p);
        png_chunk(f, "IEND", 0, 0);
        CloseHandle(f);
        host_log("screenshot: %s", path);
        MessageBeep(MB_OK);
    }
    VirtualFree(raw, 0, MEM_RELEASE);
    VirtualFree(z, 0, MEM_RELEASE);
}

/* from any thread (the controller combination is seen on the game thread) */
void video_screenshot(void)
{
    if (wnd)
        PostMessageA(wnd, WM_DW2_SCREENSHOT, 0, 0);
}

static void toggle_fullscreen(HWND hw)
{
    DWORD style = (DWORD)GetWindowLongA(hw, GWL_STYLE);
    if (!fullscreen) {
        MONITORINFO mi = { sizeof mi };
        GetWindowPlacement(hw, &windowed_place);
        GetMonitorInfoA(MonitorFromWindow(hw, MONITOR_DEFAULTTONEAREST), &mi);
        SetWindowLongA(hw, GWL_STYLE, (LONG)(style & ~WS_OVERLAPPEDWINDOW));
        SetWindowPos(hw, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left,
                     mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        fullscreen = 1;
    } else {
        SetWindowLongA(hw, GWL_STYLE, (LONG)(style | WS_OVERLAPPEDWINDOW));
        SetWindowPlacement(hw, &windowed_place);
        SetWindowPos(hw, 0, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        fullscreen = 0;
    }
}

static LRESULT CALLBACK wndproc(HWND hw, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_PAINT:
        paint(hw);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_ACTIVATE:
        video_focused = LOWORD(wp) != WA_INACTIVE;
        return 0;
    case WM_SYSKEYDOWN:
        if (wp == VK_RETURN && (lp & (1 << 29))) {
            toggle_fullscreen(hw);
            return 0;
        }
        if (wp == VK_F10)
            return 0;                      /* F10 would open the window menu */
        break;
    case WM_KEYDOWN:
        if (wp == VK_F11) {
            toggle_fullscreen(hw);
            return 0;
        }
        if (wp == VK_F12 && !(lp & (1 << 30)))   /* not on key repeat */
            save_screenshot();
        return 0;
    case WM_DW2_SCREENSHOT:
        save_screenshot();
        return 0;
    case WM_SYSCHAR:
        if (wp == VK_RETURN)
            return 0;                      /* no beep for Alt+Enter */
        break;
    case WM_CLOSE:
    case WM_DESTROY:
        host_exit(0);
    }
    return DefWindowProcA(hw, msg, wp, lp);
}

void video_init(void)
{
    WNDCLASSA wc;
    RECT r;
    int scale, sh = GetSystemMetrics(SM_CYSCREEN);
    InitializeCriticalSection(&frame_lock);
    sharp = GetEnvironmentVariableA("DW2_SHARP", 0, 0) != 0;
    SetProcessDPIAware();
    sh = GetSystemMetrics(SM_CYSCREEN);
    memset(&wc, 0, sizeof wc);
    wc.lpfnWndProc = wndproc;
    wc.hInstance = host_module;             /* the launcher's image is gone (host_main.c) */
    wc.hCursor = LoadCursorA(0, (LPCSTR)IDC_ARROW);
    wc.hIcon = LoadIconA(0, (LPCSTR)IDI_APPLICATION);
    wc.lpszClassName = "dw2port";
    RegisterClassA(&wc);
    /* the largest whole multiple of 640x480 that fits in 85% of the screen height */
    for (scale = 4; scale > 1 && 480 * scale > sh * 85 / 100; scale--)
        ;
    r.left = 0; r.top = 0; r.right = 640 * scale; r.bottom = 480 * scale;
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    wnd = CreateWindowExA(0, "dw2port", "Dynasty Warriors 2", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT,
                          CW_USEDEFAULT, r.right - r.left, r.bottom - r.top, 0, 0, wc.hInstance, 0);
    if (!wnd)
        host_fatal("cannot create the window");
    video_focused = GetForegroundWindow() == wnd;
}

void video_run(void)
{
    MSG m;
    while (GetMessageA(&m, 0, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageA(&m);
    }
    host_exit(0);
}
