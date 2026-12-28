/* Compile as a console test with -DDW2_UNIFIED and the launcher's libraries.
   Run in a writable scratch directory. Pass an optional folder containing
   all five real discs to repeat the read-only scan and menu checks there. */
#include "../host_windows/settings.c"
#include "../host_windows/language_change.h"

#define CHECK(test) do { if (!(test)) { \
    fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #test); exit(1); \
} } while (0)

static void fixture(const char *path, int region, int raw)
{
    FILE *f = fopen(path, "wb");
    unsigned char sector[2048] = { 1, 'C', 'D', '0', '0', '1' };
    int stride = raw ? 2352 : 2048, skip = raw ? 24 : 0;
    CHECK(f);
    /* Same length for both formats, different positions for the directory. */
    sector[158] = 20;
    sector[167] = 8;
    CHECK(!fseek(f, 16 * stride + skip, SEEK_SET));
    CHECK(fwrite(sector, sizeof sector, 1, f) == 1);
    memset(sector, 0, sizeof sector);
    sector[0] = 46;
    sector[32] = 13;
    memcpy(sector + 33, dw2_regions[region].exe, 11);
    memcpy(sector + 44, ";1", 2);
    CHECK(!fseek(f, 20 * stride + skip, SEEK_SET));
    CHECK(fwrite(sector, sizeof sector, 1, f) == 1);
    CHECK(!fseek(f, 128 * 2352 - 1, SEEK_SET));
    CHECK(fputc(0, f) == 0);
    CHECK(!fclose(f));
}

static void check_handoff(void)
{
    static LanguageChange sent, received;
    static unsigned char data[DW2_BATTLE_BYTES], restored[sizeof data];
    char event[64];
    CHECK(DW2_PROFILE_BYTES == 8096 && DW2_BATTLE_BYTES == 153648);
    int from, to;
    snprintf(event, sizeof event, "Local\\dw2-check-%lu", (unsigned long)GetCurrentProcessId());
    for (from = 0; from < DW2_REGIONS; ++from) {
        for (to = 0; to < DW2_REGIONS; ++to) {
            int compatible = (from == 0) == (to == 0);
            HANDLE mapping;
            sent.length = sizeof sent;
            sent.from = from;
            sent.to = to;
            memset(data, 1 + from, sizeof data);
            CHECK(carry_copy(&sent.game, 0, 0, data, 8096) == 8096);
            if (from)
                CHECK(carry_copy(&sent.game, 0, 1, data, sizeof data) == sizeof data);
            CHECK(!carry_copy(&sent.game, 0, 1, data, sizeof sent.game.bytes + 1));
            mapping = share_language_change(event, &sent);
            CHECK(mapping && read_language_change(event, &received));
            CHECK(received.from == from && received.to == to);
            memset(restored, 0, sizeof restored);
            CHECK(carry_copy(&received.game, 1, 0, restored, 8096) == (compatible ? 8096 : 0));
            if (compatible) CHECK(!memcmp(restored, data, 8096));
            CHECK(!carry_copy(&received.game, 1, 0, restored, 8095));
            CHECK(carry_copy(&received.game, 1, 1, restored, sizeof restored) ==
                  (compatible && from ? sizeof restored : 0));
            if (compatible && from) CHECK(!memcmp(restored, data, sizeof data));
            CloseHandle(mapping);
            CHECK(!read_language_change(event, &received));
        }
    }
}

static void check_menu(void)
{
    int r;
    CHECK(files_scan() == DW2_REGIONS);
    for (r = 0; r < DW2_REGIONS; ++r) {
        CHECK(image_region(discs.game[r]) == r);
        ini_set("game", dw2_regions[r].key);
        files_show();
        CHECK(IsWindowEnabled(C(ID_PLAY)));
        CHECK(SendMessageA(C(ID_TEXT), CB_GETCOUNT, 0, 0) == DW2_REGIONS + 1);
        CHECK(text_region[picked(ID_TEXT)] == r);
    }
}

static void check_settings(void)
{
    HANDLE lock;
    char row[40];
    FILE *f;
    ini_set("game", "de");
    ini_set("keys", "1,2,3");
    ini_set("buttons", "5,6,7,4,0,3,1,2,16,17,8,9,15,13,14,12");
    ini_set("prompts", "switch");
    CHECK(ini_save());
    lock = CreateFileA("dw2.ini", GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    CHECK(lock != INVALID_HANDLE_VALUE);
    ini_set("game", "fr");
    CHECK(!ini_save());
    CHECK(CloseHandle(lock));
    f = fopen("dw2.ini", "rt");
    CHECK(f && fgets(row, sizeof row, f) && !strcmp(row, "game=de\n"));
    CHECK(fgets(row, sizeof row, f) && !strcmp(row, "keys=1,2,3\n"));
    CHECK(!fclose(f));
    CHECK(ini_save());

    /* The launcher owns display and language settings. A save through
       its controls must preserve the game's prompt and binding choices. */
    while (nline) free(line[--nline]);
    ini_load();
    CHECK(!strcmp(ini_get("game", ""), "fr"));
    CHECK(settings_store());
    while (nline) free(line[--nline]);
    ini_load();
    CHECK(!strcmp(ini_get("keys", ""), "1,2,3"));
    CHECK(!strcmp(ini_get("buttons", ""), "5,6,7,4,0,3,1,2,16,17,8,9,15,13,14,12"));
    CHECK(!strcmp(ini_get("prompts", ""), "switch"));

    /* Values without an entry of their own survive a save, and so do choices
       whose disc is away. A list the player changes is written. */
    ini_set("voice", "eu");
    ini_set("movies", "subtitled");
    ini_set("fps", "unlocked");
    ini_set("antialiasing", "4x");
    pick(ID_VOICE, 0);
    pick(ID_FPS, choice_entry(choice(ID_FPS)));
    pick(ID_AA, choice_entry(choice(ID_AA)));
    pick(ID_ASPECT, 3);
    EnableWindow(C(ID_MOVIES), FALSE);
    pick(ID_MOVIES, 0);
    CHECK(settings_store());
    CHECK(!strcmp(ini_get("voice", ""), "eu"));
    CHECK(!strcmp(ini_get("movies", ""), "subtitled"));
    CHECK(!strcmp(ini_get("fps", ""), "unlocked"));
    CHECK(!strcmp(ini_get("antialiasing", ""), "4x"));
    CHECK(!strcmp(ini_get("aspect", ""), "21:9"));
    pick(ID_AA, 1);
    CHECK(settings_store());
    CHECK(!strcmp(ini_get("antialiasing", ""), "fxaa"));
}

/* every value the launcher writes is read back as the same entry */
static void check_choices(void)
{
    int k, i;
    for (k = 0; k < COUNT(choices); ++k)
        for (i = 0; i < choices[k].n; ++i) {
            ini_set(choices[k].key, choices[k].value[i]);
            CHECK(choice_entry(&choices[k]) == i);
        }
}

int main(int argc, char **argv)
{
    char root[MAX_PATH], path[128];
    INITCOMMONCONTROLSEX icc = { sizeof icc, ICC_BAR_CLASSES | ICC_STANDARD_CLASSES };
    int r;
    CHECK(GetCurrentDirectoryA(sizeof root, root) < sizeof root - 40);
    snprintf(dir, sizeof dir, "%s\\language-test-%lu\\", root, (unsigned long)GetCurrentProcessId());
    CHECK(CreateDirectoryA(dir, 0) && SetCurrentDirectoryA(dir));
    CHECK(CreateDirectoryA("gamefiles", 0));
    CHECK(CreateDirectoryA("gamefiles\\sub", 0));
    fixture("gamefiles\\sub\\german.iso", 4, 0);
    fixture("gamefiles\\undub.iso", 1, 0);
    CHECK(InitCommonControlsEx(&icc));
    win = CreateWindowA("STATIC", "", WS_POPUP, 0, 0, 660, 540, 0, 0, GetModuleHandleA(0), 0);
    CHECK(win);
    controls_make();
    CHECK(!IsWindowEnabled(C(ID_PLAY)));
    {
        FILE *game = fopen("dw2.exe", "wb");
        CHECK(game && !fclose(game));
    }
    files_show();
    CHECK(IsWindowEnabled(C(ID_PLAY)));
    CHECK(files_scan() == 1 && discs.game[4][0] && discs.undub[0]);
    CHECK(SendMessageA(C(ID_TEXT), CB_GETCOUNT, 0, 0) == 2 && text_region[1] == 4);
    CHECK(MoveFileA("gamefiles", "game files"));
    for (r = 0; r < 4; ++r) {
        snprintf(path, sizeof path, "game files\\%d.bin", r);
        fixture(path, r, 1);
    }
    check_menu();
    strcpy(files_pref, "game files\\sub");
    CHECK(files_scan() == 1 && !discs.undub[0]);
    if (argc == 2) {
        lstrcpynA(files_pref, argv[1], sizeof files_pref);
        check_menu();
        puts("Five supplied releases identified and selected by the launcher.");
    }
    check_settings();
    check_choices();
    check_handoff();
    DestroyWindow(win);
    for (r = 0; r < 4; ++r) {
        snprintf(path, sizeof path, "game files\\%d.bin", r);
        CHECK(DeleteFileA(path));
    }
    CHECK(DeleteFileA("game files\\sub\\german.iso"));
    CHECK(DeleteFileA("game files\\undub.iso"));
    CHECK(RemoveDirectoryA("game files\\sub") && RemoveDirectoryA("game files"));
    CHECK(DeleteFileA("dw2.ini") && DeleteFileA("dw2.exe"));
    CHECK(SetCurrentDirectoryA(root) && RemoveDirectoryA(dir));
    puts("Disc scan, text menu, controller settings, file lock and 25 language handoffs passed.");
    return 0;
}
