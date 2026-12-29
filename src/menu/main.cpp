// main.cpp: menu application helpers and entry point.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#pragma auto_inline(off)

// FUNCTION: MENU 0x4012d0
int file_exists(const char *name);
// FUNCTION: MENU 0x40b0f0
int check_slot(const char *file, int line, int slot);
// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
int init_sound_mode(int a, int b);
// FUNCTION: MENU 0x410a10
void set_ini_filename(const char *name);
// FUNCTION: MENU 0x410b40
int read_ini_value_setting(const char *section, const char *key);
// FUNCTION: MENU 0x4110e0
int get_focused_control();
// FUNCTION: MENU 0x4130b0
int handle_messages_2();
int handle_form();
void wait_vblank_or_input();
int is_key_down(int key);
void save_pcx(int focus, const char *name);

extern int screenshot_index;
extern int helpdesk_debugon;
extern int helpdesk_sndfrt;
extern int helpdesk_winmsg;
extern int active_slot;
extern int won_game_flag;
extern int wait_arrow_key_up;

#pragma pack(push, 1)
struct SaveSlot {
    char pad00[0x16];
    int etappe;              // +0x16 (0x43ec3e - 0x43ec28)
    char pad1a[0x218 - 0x1a];
};
#pragma pack(pop)
// GLOBAL: MENU 0x43ec28
extern SaveSlot save_slots[];

struct AnimFrame {
    int f00;
    int index;
};
struct Anim {
    int count;
    int f04;
    AnimFrame *frames;
};
extern Anim *anims;
extern int track_count;

// FUNCTION: MENU 0x409660
void check_screenshot_key()
{
    char buf[20];
    if (is_key_down(0x11) && is_key_down(0x79)) {
        sprintf(buf, "scr%02d.pcx", screenshot_index);
        save_pcx(0, buf);
        screenshot_index++;
    }
}

// FUNCTION: MENU 0x4096c0
void read_helpdesk_ini()
{
    if (file_exists("raser.ini")) {
        set_ini_filename("raser.ini");
        helpdesk_debugon = read_ini_value_setting("HELPDESK", "DEBUGON");
        helpdesk_sndfrt = read_ini_value_setting("HELPDESK", "SNDFRT");
        helpdesk_winmsg = read_ini_value_setting("HELPDESK", "WINMSG");
    }
}

#pragma pack(push, 1)
struct Options {
    int sfx_on;              // +0x00 (0x43e7d8)
    int music_on;            // +0x04 (0x43e7dc)
    unsigned char sfx_vol;
    unsigned char music_vol;
    int resolution;
    int difficulty;
};
#pragma pack(pop)
extern Options options;

// FUNCTION: MENU 0x409730
void init_sound_lib()
{
    set_ini_filename("RASER.INI");
    if (!read_ini_value_setting("SOUND", "ON")) {
        options.music_on = 0;
        options.sfx_on = 0;
        return;
    }
    switch (helpdesk_sndfrt) {
    case 0:
        trace("Setting Sound lib, BEST AS POSSIBLE\n");
        switch (init_sound_mode(40, 9)) {
        case 11001:
            trace("%s(%d): SND_INIT_ERROR or SND_FORMAT_ERROR\n", __FILE__, 111);
            options.music_on = 0;
            options.sfx_on = 0;
            break;
        case 11002:
            switch (init_sound_mode(40, 2)) {
            case 11001:
                trace("%s(%d): SND_INIT_ERROR or SND_FORMAT_ERROR\n", __FILE__, 118);
                options.music_on = 0;
                options.sfx_on = 0;
                break;
            case 11002:
                switch (init_sound_mode(40, 12)) {
                case 11001:
                case 11002:
                    trace("%s(%d): SND_INIT_ERROR or SND_FORMAT_ERROR\n", __FILE__, 126);
                    options.music_on = 0;
                    options.sfx_on = 0;
                    break;
                default:
                    trace("Using 11025, 8, mono\n");
                    break;
                }
                break;
            default:
                trace("Using 22050, 8, mono\n");
                break;
            }
            break;
        default:
            trace("Using 22050, 16, stereo\n");
            break;
        }
        break;
    case 1:
        trace("Setting Sound lib, SAFEMODE (11025, 8, MONO)\n");
        switch (init_sound_mode(40, 12)) {
        case 11001:
        case 11002:
            trace("%s(%d): SND_INIT_ERROR or SND_FORMAT_ERROR\n", __FILE__, 150);
            options.music_on = 0;
            options.sfx_on = 0;
            break;
        default:
            trace("Using 11025, 8, mono\n");
            options.music_on = 1;
            options.sfx_on = 1;
            break;
        }
        break;
    default:
        options.music_on = 0;
        options.sfx_on = 0;
        break;
    }
}

// FUNCTION: MENU 0x409870
void advance_etappe()
{
    if (save_slots[check_slot(__FILE__, 184, active_slot)].etappe < 6) {
        won_game_flag = 0;
        save_slots[check_slot(__FILE__, 187, active_slot)].etappe++;
    } else {
        won_game_flag = 1;
        save_slots[check_slot(__FILE__, 193, active_slot)].etappe++;
    }
}

// FUNCTION: MENU 0x401220
int run_a2menu(int first);
// FUNCTION: MENU 0x401480
void read_movie_settings();
// FUNCTION: MENU 0x401ad0
void read_active_save_game();
// FUNCTION: MENU 0x401cc0
void write_all_game_settings();
// FUNCTION: MENU 0x402390
void read_race_results();
// FUNCTION: MENU 0x4023a0
int read_player_finished();
// FUNCTION: MENU 0x402410
void read_all_menu_settings();
// FUNCTION: MENU 0x4074e0
void stop_menu_music_buf();
// FUNCTION: MENU 0x407500
void start_menu_music_buf();
// FUNCTION: MENU 0x408b00
void init_options(void *opt);
// FUNCTION: MENU 0x409e10
void init_anims(int mode);
// FUNCTION: MENU 0x409e80
int load_menu_anims();
// FUNCTION: MENU 0x409f20
void unload_menu_anims();
// FUNCTION: MENU 0x40a0a0
void play_intro_movie();
// FUNCTION: MENU 0x40a0b0
void play_exit_movie();
// FUNCTION: MENU 0x40aeb0
void sort_slot_highscores();
// FUNCTION: MENU 0x40b120
void save_slot();
// FUNCTION: MENU 0x40b6c0
void init_slots();
// FUNCTION: MENU 0x40d490
void set_4eac10(int a, int b);
// FUNCTION: MENU 0x40d540
void exit_xvga();
// FUNCTION: MENU 0x40d6f0
void flip();
// FUNCTION: MENU 0x40d7f0
void set_init_variable(int var, int val, int extra);
// FUNCTION: MENU 0x40e420
void clear_screen(int focus, int color);
// FUNCTION: MENU 0x40e9a0
int init_xvga_lib(void *hinst, int ncmd, const char *cls, const char *title);
// FUNCTION: MENU 0x40f920
void init_help_grid();
// FUNCTION: MENU 0x40fef0
void set_mouse_type(int type);
// FUNCTION: MENU 0x40ff40
void init_mouse();
// FUNCTION: MENU 0x410160
void mouse_off();
// FUNCTION: MENU 0x4101a0
void set_mouse_anim(int a, int b, int c);
void set_cd_error_msg(const char *msg);
void find_cd_drive(const char *dir, const char *file);
char *make_cd_path(char *buf, const char *name);
int init_fileio(const char *ind, const char *img);
void init_controls();
void set_sound_flag(int flag);
void disable_all_mem_images();
void exit_fileio();
void exit_sound();

extern char cd_img_path[];
extern char cd_ind_path[];

struct WinMsg {
    void *hwnd;
    unsigned int message;
    unsigned int wParam;
    long lParam;
    unsigned long time;
    long pt_x, pt_y;
};

// FUNCTION: MENU 0x4098f0
int __stdcall WinMain(void *hInstance, void *hPrevInstance, char *lpCmdLine, int nCmdShow)
{
    WinMsg msg;
    _strupr(lpCmdLine);
    read_helpdesk_ini();
    if (helpdesk_debugon)
        set_4eac10(0, 1);
    else
        set_4eac10(0, 0);
    trace("--------------------\n");
    trace("- *> WinMain () <* -\n");
    trace("--------------------\n");
    time_t t;
    time(&t);
    srand((unsigned int)t);
    trace("Setting guid\n");
    set_init_variable(2, 0, 0);
    trace("Setting graphics resolution\n");
    set_init_variable(0, 3, 0);
    if (!init_xvga_lib(hInstance, nCmdShow, "Davilex Software", "Autobahn Raser")) {
        trace("error : couldn't initialize graphics resolution\n");
        return 0;
    }
    flip();
    set_cd_error_msg("Kan de A2 Racer II CD-rom niet vinden.");
    find_cd_drive("\\data", "intro.smk");
    trace("\txvga_init_fileio (%s)\n", "Mrcs.img");
    if (init_fileio(make_cd_path(cd_ind_path, "Mrcs.ind"), make_cd_path(cd_img_path, "Mrcs.img")))
        fatal_error("%s(%d) : Unable to initialize resource file %s.\n", __FILE__, 249, "Mrcs.img");
    trace("init_options()\n");
    read_all_menu_settings();
    init_options(&options);
    init_slots();
    trace("Init_controls()\n");
    init_controls();
    trace("Init_sound()\n");
    init_sound_lib();
    trace("Init anims( MI_SURFACE_ALLOC )\n");
    init_anims(2);
    if (load_menu_anims())
        fatal_error("%s(%d): Could not load menu_cfg_anims\n", __FILE__, 273);
    trace("Use windows95 mouse\n");
    set_mouse_type(2);
    set_mouse_anim(2, 0, 0);
    trace("Init_help ()\n");
    init_help_grid();
    trace("Init_mouse ()\n");
    init_mouse();
    mouse_off();
    trace("Done init\n");
    int first = (strstr(lpCmdLine, "\\FIRST") || strstr(lpCmdLine, "/FIRST")) ? 1 : 0;
    set_sound_flag(0);
    read_movie_settings();
    if (first) {
        play_intro_movie();
        clear_screen(1, 0);
        flip();
    } else {
        read_active_save_game();
        if (read_player_finished()) {
            read_race_results();
            advance_etappe();
            sort_slot_highscores();
        }
    }
    start_menu_music_buf();
    switch (run_a2menu(first)) {
    case 40:
        write_all_game_settings();
        msg.wParam = 40;
        save_slot();
        break;
    case 255:
        stop_menu_music_buf();
        play_exit_movie();
        clear_screen(1, 0);
        flip();
        msg.wParam = 255;
        save_slot();
        break;
    }
    unload_menu_anims();
    trace("\tdisable_all_mem_images()\n");
    disable_all_mem_images();
    trace("\tXvga_exit_fileio()\n");
    exit_fileio();
    trace("\tXvga_exit_sound()\n");
    exit_sound();
    trace("\texit_xvga_lib()\n");
    exit_xvga();
    trace("--------\n");
    trace("- exit -\n");
    trace("--------\n");
    return msg.wParam;
}

// FUNCTION: MENU 0x409c80
int m_af_image(const char *file, int line, int anim, int frame)
{
    int img = anims[anim].frames[frame].index;
    if (img < 0 || img > track_count)
        fatal_error("%s(%d), m_af_image ( %d, %d ) : Illegal index %d\n", file, line, anim, frame, img);
    return img;
}

// FUNCTION: MENU 0x409cd0
void wait_key_up(int key)
{
    while (is_key_down(key))
        handle_messages_2();
}

// FUNCTION: MENU 0x409d00
int handle_menu_input()
{
    int res = handle_form();
    switch (res) {
    case -1:
        return res;
    case 10000:
        wait_key_up(27);
        break;
    case 10001:
        if (wait_arrow_key_up)
            wait_key_up(38);
        break;
    case 10002:
        if (wait_arrow_key_up)
            wait_key_up(40);
        break;
    case 10003:
        if (wait_arrow_key_up)
            wait_key_up(37);
        break;
    case 10004:
        if (wait_arrow_key_up)
            wait_key_up(39);
        break;
    default:
        wait_vblank_or_input();
        while (is_key_down(13))
            handle_messages_2();
        break;
    }
    return res;
}

// FUNCTION: MENU 0x409de0
int prev_button(int count)
{
    return (get_focused_control() + count - 1) % count;
}

// FUNCTION: MENU 0x409e00
int next_button(int count)
{
    return (get_focused_control() + 1) % count;
}
