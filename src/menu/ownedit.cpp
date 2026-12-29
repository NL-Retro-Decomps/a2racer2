// ownedit.cpp: custom bitmap-font edit box control (C:\work\winlib\Ownedit.cpp).
// COMPILED BY: vc50sp1
#include <string.h>
#include "com.h"

#pragma auto_inline(off)

extern "C" __declspec(dllimport) int __stdcall DestroyWindow(void *window);

struct Control {
    int x, y;
    int type;                // +0x08
    int f0c;
    int state;               // +0x10
    int old_state;           // +0x14
    void *window;            // +0x18
};

struct OwnEdit {
    int cols;                // +0x00
    int rows;                // +0x04
    int f08;
    int f0c;
    int f10;                 // +0x10
    int f14;                 // +0x14
    int f18;                 // +0x18
    int f1c;                 // +0x1c
    int f20;                 // +0x20
    int f24;                 // +0x24
    int f28;
    int f2c;
    int cur_line;            // +0x30
    char pad34[0x1c];
    char lines[10][101];     // +0x50 (stride 101 = 0x65)
};

struct Font {
    char pad00[0x80];
    int width;               // +0x80
    int height;              // +0x84
};

// GLOBAL: MENU 0x43ffcc
extern Font *current_font;
// GLOBAL: MENU 0x44f320
extern char ownedit_keys_allowed[400];
// GLOBAL: MENU 0x44f4b4
extern char ownedit_ready;

int get_control_index(void *window);
void *get_control_pointer(void *window);
void *get_control_pointer_by_index(int index);
int get_control_type(int index);
void blit_region(int from, int to, int x, int y, int x2, int y2, int flags);

#define OWNEDIT_FILE "C:\\work\\winlib\\Ownedit.cpp"

void reset_ownedit_keys_allowed();

// FUNCTION: MENU 0x4174b0
void init_ownedit_box()
{
    reset_ownedit_keys_allowed();
    ownedit_ready = 1;
}

// FUNCTION: MENU 0x4174c0
void set_ownedit_keys_allowed(const char *keys)
{
    if (strlen(keys) > 400)
        fatal_error(" %s(%d) : (set_ownedit_keys_allowed) string to long max. (%d).", OWNEDIT_FILE, 47, 400);
    strcpy(ownedit_keys_allowed, keys);
}

// FUNCTION: MENU 0x417520
void reset_ownedit_keys_allowed()
{
    set_ownedit_keys_allowed("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890.<,/?![]\\%$&*+-=>:;' ");
}

// FUNCTION: MENU 0x417940
void get_ownedit_box_text(int index, int unused, char *out, int max_len)
{
    OwnEdit *edit = (OwnEdit *)get_control_pointer_by_index(index);
    if (get_control_type(index) != 7)
        fatal_error(" %s(%d) : (get_ownedit_box_text) control isn't a owneditbox (%d) ", OWNEDIT_FILE, 258, index);
    strncpy(out, edit->lines[edit->cur_line], max_len);
}

// FUNCTION: MENU 0x4179a0
void set_ownedit_colors(OwnEdit *edit, int a, int b, int c, int d, int e, int f)
{
    edit->f14 = a;
    edit->f10 = b;
    edit->f1c = c;
    edit->f18 = d;
    edit->f24 = e;
    edit->f20 = f;
}

// FUNCTION: MENU 0x417dd0
void restore_ownedit_bg(Control *control)
{
    get_control_index(control->window);
    OwnEdit *edit = (OwnEdit *)get_control_pointer(control->window);
    int h = edit->rows * current_font->height;
    int w = edit->cols * current_font->width;
    blit_region(2, 0, control->x, control->y, control->x + w, control->y + h, 0);
}

// FUNCTION: MENU 0x417e30
void destroy_ownedit_box(Control *control)
{
    if (!control->window)
        fatal_error(" %s(%d) : (destroy_ownedit_box) no valid window handle.", OWNEDIT_FILE, 444);
    DestroyWindow(control->window);
}
