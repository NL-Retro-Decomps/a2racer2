// help.cpp: help keys and help text for controls.
// COMPILED BY: vc50sp1
#include <string.h>

#pragma auto_inline(off)

// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x410120
void mouse_on();
// FUNCTION: MENU 0x410160
void mouse_off();
// FUNCTION: MENU 0x411780
int get_last_control();
// FUNCTION: MENU 0x411a60
void call_help_function(int index);
// FUNCTION: MENU 0x4130b0
int handle_messages_2();
int is_key_down(int key);
void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
void clear_help_screen(int flag);
int play_help_sound(const char *name, int loop);
int is_sound_playing(int id);
void stop_help_sound(int id);

extern "C" {
__declspec(dllimport) void *__stdcall GetCapture();
__declspec(dllimport) void *__stdcall SetCapture(void *hwnd);
}

extern void *di_window;
extern int display_width;
extern int display_height;
extern int help_keys[10];

struct HelpEntry {
    int control;
    const char *sound;
};

// FUNCTION: MENU 0x40fde0
int check_help_keys();

// FUNCTION: MENU 0x40fcb0
void play_help(HelpEntry *entries, int backup_surf)
{
    int aborted = 0;
    mouse_off();
    void *old_cap = GetCapture();
    SetCapture(di_window);
    blit_screen_rect(0, backup_surf, 0, 0, display_width, display_height, 0);
    int last = get_last_control();
    if (!last)
        fatal_error(" %s(%d) : (play_help) empty form or no form is active ", "C:\\work\\winlib\\Help.cpp", 252);
    int snd = backup_surf;
    while (entries->control != -1 && !aborted) {
        clear_help_screen(aborted);
        if (entries->control < 0 || entries->control > last)
            fatal_error(" %s(%d) : (play_help) illegal form index found (%d)", "C:\\work\\winlib\\Help.cpp", 261, entries->control);
        snd = play_help_sound(entries->sound, 0);
        call_help_function(entries->control);
        while (is_sound_playing(snd)) {
            if (check_help_keys()) {
                aborted = 1;
                break;
            }
        }
        entries++;
    }
    stop_help_sound(snd);
    blit_screen_rect(backup_surf, 0, 0, 0, display_width, display_height, 0);
    SetCapture(old_cap);
    mouse_on();
}

// FUNCTION: MENU 0x40fde0
int check_help_keys()
{
    for (int i = 0; i < 10; i++) {
        if (help_keys[i] != -1 && is_key_down(help_keys[i])) {
            while (is_key_down(help_keys[i]))
                handle_messages_2();
            return 1;
        }
    }
    return 0;
}

// FUNCTION: MENU 0x40fe50
int find_free_help_key()
{
    for (int i = 0; i < 10; i++)
        if (help_keys[i] == -1)
            return i;
    return -1;
}

// FUNCTION: MENU 0x40fe70
void clear_help_keys()
{
    memset(help_keys, -1, sizeof(help_keys));
}

// FUNCTION: MENU 0x40fe90
void set_help_key(int key)
{
    int i = find_free_help_key();
    if (i != -1)
        help_keys[i] = key;
    else
        fatal_error(" %s(%d) : (set_help_key) No free key availible max. : %d.", "C:\\work\\winlib\\Help.cpp", 359, 10);
}
