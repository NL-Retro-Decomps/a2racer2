// main.cpp: menu application helpers and entry point.
#include <stdio.h>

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
            break;
        case 11002:
            switch (init_sound_mode(40, 2)) {
            case 11001:
                trace("%s(%d): SND_INIT_ERROR or SND_FORMAT_ERROR\n", __FILE__, 118);
                break;
                case 11002:
                    switch (init_sound_mode(40, 12)) {
                    case 11001:
                    case 11002:
                        trace("%s(%d): SND_INIT_ERROR or SND_FORMAT_ERROR\n", __FILE__, 126);
                        break;
                    default:
                        trace("Using 11025, 8, mono\n");
                        return;
                    }
                    break;
                default:
                    trace("Using 22050, 8, mono\n");
                    return;
                }
                break;
            default:
                trace("Using 22050, 16, stereo\n");
                return;
            }
            break;
        case 1:
            trace("Setting Sound lib, SAFEMODE (11025, 8, MONO)\n");
            switch (init_sound_mode(40, 12)) {
            case 11001:
            case 11002:
                trace("%s(%d): SND_INIT_ERROR or SND_FORMAT_ERROR\n", __FILE__, 150);
                break;
            default:
                trace("Using 11025, 8, mono\n");
                options.music_on = 1;
                options.sfx_on = 1;
                return;
            }
            break;
        }
    options.music_on = 0;
    options.sfx_on = 0;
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
