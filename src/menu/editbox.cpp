// editbox.cpp: Windows edit box control helpers (C:\work\winlib\Editbox.cpp).
// COMPILED BY: vc50sp1
#include <string.h>
#include "controls.h"

#pragma auto_inline(off)

struct EditBox {
    int width;               // +0x00
    int height;              // +0x04
    int chars;               // +0x08
    int lines;               // +0x0c
    const char *text;        // +0x10
    COLORREF back_color;     // +0x14
    COLORREF text_color;     // +0x18
    HBRUSH brush;            // +0x1c
    COLORREF focus_back_color; // +0x20
    COLORREF focus_text_color; // +0x24
    HBRUSH focus_brush;      // +0x28
};

// FUNCTION: MENU 0x416350
long get_gdi_text_height(const char *text, int len);
// FUNCTION: MENU 0x4163e0
void *get_current_gdi_font();
// GLOBAL: MENU 0x44f878
extern FARPROC edit_box_proc;
LRESULT CALLBACK edit_box_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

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

// FUNCTION: MENU 0x419680
void create_edit_box(Control *control, int index)
{
    EditBox *edit = (EditBox *)control->data;
    if (!edit_box_ready)
        fatal_error(" %s(%d) : (edit_windows_box) edit box not initialised. (call init_edit_box) ", EDITBOX_FILE, 162);
    if (edit->lines <= 0)
        fatal_error(" %s(%d) : (edit_windows_box) number of lines may not be zero or negative (min. 1)", EDITBOX_FILE, 167);
    if (edit->chars <= 0)
        fatal_error(" %s(%d) : (edit_windows_box) number of chars may not be zero or negative ", EDITBOX_FILE, 172);
    if (edit->height < edit->lines * get_gdi_text_height(" ", 1))
        fatal_error(" %s(%d) : (edit_windows_box) height of edit box (%d) to small for font height (%d) ", EDITBOX_FILE, 177, edit->height, get_gdi_text_height(" ", 1));
    check_control_position(index, control->x, control->y, edit->width, edit->height);
    if (edit->lines == 1) {
        switch (control->type) {
        case 0:
            control->window = CreateWindowEx(0, "EDIT", 0, WS_CHILD | WS_VISIBLE | WS_TABSTOP, control->x, control->y, edit->width, edit->height,
                                             di_window, (HMENU)index, (HINSTANCE)GetWindowLong(di_window, GWL_HINSTANCE), 0);
            break;
        case 3:
            control->window = CreateWindowEx(0, "EDIT", 0, WS_CHILD | WS_VISIBLE | WS_TABSTOP | 0x2000, control->x, control->y, edit->width, edit->height,
                                             di_window, (HMENU)index, (HINSTANCE)GetWindowLong(di_window, GWL_HINSTANCE), 0);
            break;
        }
    } else {
        switch (control->type) {
        case 0:
            control->window = CreateWindowEx(0, "EDIT", 0, WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_MULTILINE, control->x, control->y, edit->width, edit->height,
                                             di_window, (HMENU)index, (HINSTANCE)GetWindowLong(di_window, GWL_HINSTANCE), 0);
            break;
        case 3:
            control->window = CreateWindowEx(0, "EDIT", 0, WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_MULTILINE | 0x2000, control->x, control->y, edit->width, edit->height,
                                             di_window, (HMENU)index, (HINSTANCE)GetWindowLong(di_window, GWL_HINSTANCE), 0);
            break;
        }
    }
    if (!control->window)
        fatal_error("Unable to create a window for edit box (%d)", index);
    edit_box_proc = (FARPROC)SetWindowLong(control->window, GWL_WNDPROC, (LONG)edit_box_message);
    void *font = get_current_gdi_font();
    if (font)
        SendMessage(control->window, WM_SETFONT, (WPARAM)font, 1);
    if (edit->text)
        SendMessage(control->window, WM_SETTEXT, 0, (LPARAM)edit->text);
    edit->back_color = RGB(0, 0, 0);
    edit->text_color = RGB(255, 255, 255);
    edit->brush = CreateSolidBrush(RGB(0, 0, 0));
    edit->focus_back_color = RGB(255, 0, 0);
    edit->focus_text_color = RGB(255, 255, 255);
    edit->focus_brush = CreateSolidBrush(RGB(255, 0, 0));
    set_control_state(index, control->state);
}

// FUNCTION: MENU 0x4198d0
int set_edit_box_colors(HDC dc, HWND window)
{
    EditBox *edit = (EditBox *)get_control_pointer(window);
    if (edit) {
        if (window == GetFocus()) {
            SetTextColor(dc, edit->focus_text_color);
            SetBkColor(dc, edit->focus_back_color);
            return (int)edit->focus_brush;
        } else {
            SetTextColor(dc, edit->text_color);
            SetBkColor(dc, edit->back_color);
            return (int)edit->brush;
        }
    }
    return 0;
}

// FUNCTION: MENU 0x419940
LRESULT CALLBACK edit_box_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    char text[2] = " ";
    switch (message) {
    case WM_SETFOCUS:
        InvalidateRect(window, 0, TRUE);
        PostMessage(window, WM_PAINT, 0, 0);
        break;
    case WM_KILLFOCUS:
        InvalidateRect(window, 0, TRUE);
        PostMessage(window, WM_PAINT, 0, 0);
        break;
    case WM_DRAWITEM:
        return 1;
    case WM_KEYDOWN:
        check_form_key_pressed(wparam);
        if (wparam == VK_TAB) {
            if (GetKeyState(VK_SHIFT) < 0) {
                focus_prev_control(GetFocus());
                return 1;
            }
            focus_next_control(GetFocus());
            return 1;
        }
        break;
    case WM_CHAR:
        text[0] = (char)wparam;
        switch ((unsigned char)wparam) {
        case 3:                  // Ctrl+C
        case 8:                  // backspace
        case 0x16:               // Ctrl+V
        case 0x18:               // Ctrl+X
            break;
        default:
            if (!strstr(edit_keys_allowed, text))
                return 0;
        }
        break;
    case WM_SYSKEYDOWN:
        check_form_key_pressed(wparam);
        break;
    case WM_CTLCOLOREDIT:
        return set_edit_box_colors((HDC)wparam, (HWND)lparam);
    case WM_RBUTTONDOWN:
        return 0;
    }
    CallWindowProc(edit_box_proc, window, message, wparam, lparam);
    return 1;
}
