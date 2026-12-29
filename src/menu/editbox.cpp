// editbox.cpp: Windows edit box control helpers (C:\work\winlib\Editbox.cpp).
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

// GLOBAL: MENU 0x44f6e8
extern char edit_keys_allowed[400];
// GLOBAL: MENU 0x44f87c
extern char edit_box_ready;

#define EDITBOX_FILE "C:\\work\\winlib\\Editbox.cpp"

void reset_edit_keys_allowed();

// FUNCTION: MENU 0x4195b0
void init_edit_box()
{
    reset_edit_keys_allowed();
    edit_box_ready = 1;
}

// FUNCTION: MENU 0x4195c0
void set_edit_keys_allowed(const char *keys)
{
    if (strlen(keys) > 400)
        fatal_error(" %s(%d) : (set_edit_keys_allowed) string to long max. (%d).", EDITBOX_FILE, 49, 400);
    strcpy(edit_keys_allowed, keys);
}

// FUNCTION: MENU 0x419620
void reset_edit_keys_allowed()
{
    set_edit_keys_allowed("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890.<,/?![]\\%$&*+-=>:;' ");
}

// FUNCTION: MENU 0x419630
void destroy_edit_box(Control *control)
{
    if (!edit_box_ready)
        fatal_error(" %s(%d) : (destroy_edit_box) edit box not initialised. (call init_edit_box) ", EDITBOX_FILE, 142);
    if (!control->window)
        fatal_error(" %s(%d) : (destroy_edit_box) no valid window handle.", EDITBOX_FILE, 147);
    DestroyWindow(control->window);
}
