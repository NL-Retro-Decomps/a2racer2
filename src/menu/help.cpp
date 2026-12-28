// help.cpp: help keys and help text for controls.
// COMPILED BY: vc50sp1
#include <string.h>
#include "com.h"

#pragma auto_inline(off)

// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x40d8c0
const char *dd_error(long hr);
// FUNCTION: MENU 0x40ddf0
void *lock_surface_pitch(void *surface, long *pitch);
// FUNCTION: MENU 0x40df10
void unlock_surface(void *surface, void *data);
// FUNCTION: MENU 0x40df60
void restore_surface(void *surface);
// FUNCTION: MENU 0x40df80
IDirectDrawSurface_ *create_surface(int w, int h);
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
// FUNCTION: MENU 0x4185a0
int convert_color(int color, int bpp);
void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
// FUNCTION: MENU 0x40fa70
void clear_help_screen(int surface);
int play_help_sound(const char *name, int loop);
int is_sound_playing(int id);
void stop_help_sound(int id);

extern "C" {
__declspec(dllimport) void *__stdcall GetCapture();
__declspec(dllimport) void *__stdcall SetCapture(void *hwnd);
}

struct Rect {
    long left, top, right, bottom;
};
struct ColorKey {
    unsigned long low;
    unsigned long high;
};

extern void *di_window;
extern int display_width;
extern int display_height;
// GLOBAL: MENU 0x44f63c
extern int bpp_mode;
extern int help_colorkey;
extern int g_43ffa8;
extern IDirectDrawSurface_ *help_grid_surface;
extern IDirectDrawSurface_ *back_buffer;
extern IDirectDrawSurface_ *front_buffer;
extern IDirectDrawSurface_ *third_surface;
extern unsigned char help_grid_pattern[64];
extern int help_keys[10];

// FUNCTION: MENU 0x40f920
void init_help_grid()
{
    ColorKey ck;
    long pitch;
    help_grid_surface = create_surface(8, 8);
    switch (bpp_mode) {
    case 0:
        ck.high = help_colorkey;
        ck.low = help_colorkey;
        break;
    case 4:
        {
            unsigned long c = convert_color(g_43ffa8, 24);
            ck.high = c;
            ck.low = c;
        }
    case 1:
        {
            unsigned long c = convert_color(help_colorkey, 8);
            ck.high = c;
            ck.low = c;
        }
        break;
    }
    long hr = help_grid_surface->SetColorKey(8, &ck);
    if (hr)
        fatal_error(" %s(%d) : failed to set color key(%s)\n", "C:\\work\\winlib\\Help.cpp", 101, dd_error(hr));
    unsigned char *row = (unsigned char *)lock_surface_pitch(help_grid_surface, &pitch);
    for (int y = 0; y < 8; y++) {
        unsigned short *p16 = (unsigned short *)row;
        unsigned char *p8 = row;
        for (int x = 0; x < 8; x++) {
            switch (bpp_mode) {
            case 0:
                *p8++ = help_grid_pattern[y * 8 + x];
                break;
            case 1:
                *p16++ = (unsigned short)convert_color(help_grid_pattern[y * 8 + x], 8);
                break;
            case 4:
                *p16++ = (unsigned short)convert_color(help_grid_pattern[y * 8 + x] ? g_43ffa8 : 0, 24);
                break;
            }
        }
        row += pitch;
    }
    unlock_surface(help_grid_surface, row);
}

// FUNCTION: MENU 0x40fa70
void clear_help_screen(int surface)
{
    if (!help_grid_surface)
        return;
    Rect src = { 0, 0, 8, 8 };
    Rect dst;
    switch (surface) {
    case 0:
        {
            restore_surface(back_buffer);
            for (int y = 0; y < display_height; y += 8) {
                dst.top = y;
                dst.bottom = y + 8;
                for (int x = 0; x < display_width; x += 8) {
                    dst.left = x;
                    dst.right = x + 8;
                    long hr = back_buffer->Blt(&dst, help_grid_surface, &src, 0x1008000, 0);
                    if (hr)
                        fatal_error(" %s(%d) : help grid blitting error", "C:\\work\\winlib\\Help.cpp", 177, dd_error(hr));
                }
            }
        }
        break;
    case 1:
        {
            restore_surface(front_buffer);
            for (int y1 = 0; y1 < display_height; y1 += 8) {
                dst.top = y1;
                dst.bottom = y1 + 8;
                for (int x1 = 0; x1 < display_width; x1 += 8) {
                    dst.left = x1;
                    dst.right = x1 + 8;
                    long hr = front_buffer->Blt(&dst, help_grid_surface, &src, 0x1008000, 0);
                    if (hr)
                        fatal_error(" %s(%d) : help grid blitting error", "C:\\work\\winlib\\Help.cpp", 197, dd_error(hr));
                }
            }
        }
        break;
    case 2:
        {
            restore_surface(third_surface);
            for (int y2 = 0; y2 < display_height; y2 += 8) {
                dst.top = y2;
                dst.bottom = y2 + 8;
                for (int x2 = 0; x2 < display_width; x2 += 8) {
                    dst.left = x2;
                    dst.right = x2 + 8;
                    long hr = third_surface->Blt(&dst, help_grid_surface, &src, 0x1008000, 0);
                    if (hr)
                        fatal_error(" %s(%d) : help grid blitting error", "C:\\work\\winlib\\Help.cpp", 217, dd_error(hr));
                }
            }
        }
        break;
    }
}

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
