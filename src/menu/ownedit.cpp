// ownedit.cpp: custom bitmap-font edit box control (C:\work\winlib\Ownedit.cpp).
// COMPILED BY: vc50sp1
#include <io.h>
#include <stdio.h>
#include <string.h>
#include "controls.h"

#pragma auto_inline(off)

struct GlyphImage {
    void *surface;           // +0x00
    int width;               // +0x04
    int height;              // +0x08
};
struct Glyph {
    GlyphImage *image;       // +0x00
    int picture;             // +0x04
    int kind;                // +0x08
};
struct Font {
    char name[100];          // +0x00
    int count;               // +0x64
    Glyph *glyphs;           // +0x68
    char pad6c[0x14];
    int width;               // +0x80
    int height;              // +0x84
    int f88, f8c;
    int loaded;              // +0x90
};

struct OwnEdit {
    int cols;                // +0x00
    int rows;                // +0x04
    const char *text;        // +0x08 what is in it at first
    Font *font;              // +0x0c
    int f10;                 // +0x10
    int f14;                 // +0x14
    int f18;                 // +0x18
    int f1c;                 // +0x1c
    int f20;                 // +0x20
    int f24;                 // +0x24
    int f28;
    int cur_col;             // +0x2c
    int cur_line;            // +0x30
    int insert;              // +0x34
    int f38;
    int old_col;             // +0x3c where the cursor was drawn last
    int old_line;            // +0x40
    int char_height;         // +0x44
    int char_width;          // +0x48
    int focus;               // +0x4c
    char lines[10][101];     // +0x50 (stride 101 = 0x65)
};

// GLOBAL: MENU 0x43ffcc
extern Font *current_font;
// GLOBAL: MENU 0x44f320
extern char ownedit_keys_allowed[400];
// GLOBAL: MENU 0x44f4b0
extern FARPROC ownedit_proc;
// GLOBAL: MENU 0x44f4b4
extern char ownedit_ready;

// FUNCTION: MENU 0x40ece0
Font *get_font();
// FUNCTION: MENU 0x40ecf0
void set_font(Font *font);
// FUNCTION: MENU 0x40f4f0
void set_font_color(int color);
// FUNCTION: MENU 0x40f520
void set_font_color2(int color);
// FUNCTION: MENU 0x40f670
int print_text(int surface, int x, int y, const char *fmt, ...);
// FUNCTION: MENU 0x40f890
int text_width_n(const char *text, int n);
// FUNCTION: MENU 0x4198d0
int set_edit_box_colors(HDC dc, HWND window);
LRESULT CALLBACK ownedit_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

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

// FUNCTION: MENU 0x417530
int show_cursor(OwnEdit *edit, Control *control)
{
    int x = control->x;
    if (!edit->font->loaded)
        fatal_error(" %s(%d) : (show_cursor) trying to print text with illegal img font (not loaded)", OWNEDIT_FILE, 79);
    if (!edit->focus)
        return 0;
    set_font_color(edit->f1c);
    set_font_color2(edit->f18);
    if (edit->old_col != -1 && edit->old_line != -1 && !(edit->old_line == edit->cur_line && edit->old_col == edit->cur_col)) {
        // The original measures the current line here, not the old one.
        x += text_width_n(edit->lines[edit->cur_line], edit->old_col);
        if (!edit->lines[edit->old_line][edit->old_col])
            print_text(0, x, control->y + edit->char_height * edit->old_line, " ");
        else
            print_text(0, x, control->y + edit->char_height * edit->old_line, "%c", (unsigned char)edit->lines[edit->old_line][edit->old_col]);
    }
    edit->old_line = edit->cur_line;
    edit->old_col = edit->cur_col;
    x = control->x;
    set_font_color(edit->f24);
    set_font_color2(edit->f20);
    x += text_width_n(edit->lines[edit->cur_line], edit->cur_col);
    if (!edit->lines[edit->cur_line][edit->cur_col])
        print_text(0, x, control->y + edit->char_height * edit->cur_line, " ");
    else
        print_text(0, x, control->y + edit->char_height * edit->cur_line, "%c", (unsigned char)edit->lines[edit->cur_line][edit->cur_col]);
    return 1;
}

// FUNCTION: MENU 0x4176d0
void clear_edit_line(OwnEdit *edit, Control *control)
{
    char text[101];
    int n;
    sprintf(text, "%-99s", " ");
    int width = current_font->glyphs[' '].image->width;
    if (width <= 0)
        n = edit->cols + 1;
    else
        n = (edit->cols + 1) * current_font->width / width;
    if (n > 101)
        n = 100;
    text[n] = 0;
    if (!edit->focus) {
        set_font_color(edit->f14);
        set_font_color2(edit->f10);
    } else {
        set_font_color(edit->f1c);
        set_font_color2(edit->f18);
    }
    print_text(0, control->x, control->y + edit->cur_line * edit->char_height, "%s", text);
}

// FUNCTION: MENU 0x417790
void show_edit_string(OwnEdit *edit, Control *control)
{
    if (!edit->font->loaded)
        fatal_error(" %s(%d) : (show_edit_string) trying to print text with illegal img font (not loaded)", OWNEDIT_FILE, 182);
    clear_edit_line(edit, control);
    print_text(0, control->x, control->y + edit->char_height * edit->cur_line, "%s", edit->lines[edit->cur_line]);
    show_cursor(edit, control);
}

// FUNCTION: MENU 0x417810
void insert_edit_char(OwnEdit *edit, Control *control, char c)
{
    if (edit->cur_col < strlen(edit->lines[edit->cur_line])) {
        for (int i = strlen(edit->lines[edit->cur_line]) + 1; i >= edit->cur_col; i--)
            edit->lines[edit->cur_line][i + 1] = edit->lines[edit->cur_line][i];
    }
    edit->lines[edit->cur_line][edit->cur_col] = c;
    edit->cur_col++;
    if (edit->cur_col > strlen(edit->lines[edit->cur_line]))
        edit->lines[edit->cur_line][edit->cur_col] = 0;
    show_edit_string(edit, control);
}

// FUNCTION: MENU 0x4178d0
void overwrite_edit_char(OwnEdit *edit, Control *control, char c)
{
    edit->lines[edit->cur_line][edit->cur_col] = c;
    edit->cur_col++;
    if (edit->cur_col > strlen(edit->lines[edit->cur_line]))
        edit->lines[edit->cur_line][edit->cur_col] = 0;
    show_edit_string(edit, control);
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

// FUNCTION: MENU 0x4179d0
int handle_ownedit_key(HWND window, int key, int unused)
{
    int i;
    int index = get_control_index(window);
    OwnEdit *edit = (OwnEdit *)get_control_pointer(window);
    Control *control = &get_controls()[index];
    show_cursor(edit, control);
    switch (key & 0xff) {
    case VK_HOME:
        edit->cur_col = 0;
        show_cursor(edit, control);
        break;
    case VK_END:
        edit->cur_col = strlen(edit->lines[edit->cur_line]);
        show_cursor(edit, control);
        break;
    case VK_UP:
        if (edit->cur_line > 0) {
            edit->cur_line--;
            if (edit->cur_col > strlen(edit->lines[edit->cur_line]))
                edit->cur_col = strlen(edit->lines[edit->cur_line]);
            show_cursor(edit, control);
        }
        break;
    case VK_RETURN:
    case VK_DOWN:
        if (edit->cur_line < edit->rows - 1) {
            edit->cur_line++;
            if (edit->cur_col > strlen(edit->lines[edit->cur_line]))
                edit->cur_col = strlen(edit->lines[edit->cur_line]);
            show_cursor(edit, control);
        }
        break;
    case VK_LEFT:
        if (edit->cur_col > 0) {
            edit->cur_col--;
            show_cursor(edit, control);
        }
        break;
    case VK_RIGHT:
        if (edit->cur_col < strlen(edit->lines[edit->cur_line])) {
            edit->cur_col++;
            show_cursor(edit, control);
        }
        break;
    case VK_INSERT:
        edit->insert = !edit->insert;
        break;
    case VK_BACK:
        if (edit->cur_col) {
            if (edit->cur_col < strlen(edit->lines[edit->cur_line])) {
                for (i = edit->cur_col; i < strlen(edit->lines[edit->cur_line]) + 1; i++)
                    edit->lines[edit->cur_line][i - 1] = edit->lines[edit->cur_line][i];
                edit->cur_col--;
                show_edit_string(edit, control);
            } else {
                edit->cur_col--;
                edit->lines[edit->cur_line][edit->cur_col] = 0;
                show_edit_string(edit, control);
            }
        }
        break;
    case VK_ESCAPE:
        edit->cur_col = 0;
        edit->lines[edit->cur_line][0] = 0;
        show_edit_string(edit, control);
        break;
    case VK_DELETE:
        if (edit->cur_col != strlen(edit->lines[edit->cur_line])) {
            for (i = edit->cur_col; i < strlen(edit->lines[edit->cur_line]); i++)
                edit->lines[edit->cur_line][i] = edit->lines[edit->cur_line][i + 1];
            show_edit_string(edit, control);
        }
        break;
    default:
        if (!strstr(ownedit_keys_allowed, (char *)&key))
            return 0;
        int length = strlen(edit->lines[edit->cur_line]);
        if (edit->cur_col < edit->cols && length < edit->cols) {
            if (edit->insert)
                insert_edit_char(edit, control, key);
            else
                overwrite_edit_char(edit, control, key);
        }
        break;
    }
    return 1;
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

// FUNCTION: MENU 0x417e60
void create_ownedit_box(Control *control, int index)
{
    OwnEdit *edit = (OwnEdit *)control->data;
    if (edit->rows <= 0 || edit->rows > 10)
        fatal_error(" %s(%d) : (create_ownedit_box) number of lines may not be zero or negative and max. (%d) value (%d)", OWNEDIT_FILE, 458, 10, edit->rows);
    if (edit->cols <= 0 || edit->cols > 100)
        fatal_error(" %s(%d) : (create_ownedit_box) number of chars may not be zero or negative or higher than %d ", OWNEDIT_FILE, 463, 100);
    if (!edit->font->loaded)
        fatal_error(" %s(%d) : (create_ownedit_box) trying to print text with illegal img font (not loaded)", OWNEDIT_FILE, 469);
    edit->char_height = edit->font->height;
    edit->char_width = edit->font->width;
    check_control_position(index, control->x, control->y, edit->cols * edit->char_width, edit->rows * edit->char_height);
    control->window = CreateWindowEx(0, "BUTTON", 0, 0x5001000b, control->x, control->y, edit->cols * edit->char_width, edit->rows * edit->char_height,
                                     di_window, (HMENU)index, (HINSTANCE)GetWindowLong(di_window, GWL_HINSTANCE), 0);
    if (!control->window)
        fatal_error("Unable to create a window for ownedit box (%d)", index);
    edit->cur_col = 0;
    edit->cur_line = 0;
    edit->insert = 0;
    edit->f38 = 0;
    edit->old_col = -1;
    edit->old_line = -1;
    edit->focus = 0;
    set_ownedit_colors(edit, 254, 1, 2, 254, 200, 201);
    if (edit->text) {
        if (strlen(edit->text) > edit->cols || strlen(edit->text) > 100)
            fatal_error(" %s(%d) : (create_ownedit_box) default string is longer than max (%d) string length", OWNEDIT_FILE, 502, 100);
        strncpy(edit->lines[0], edit->text, 100);
    }
    ownedit_proc = (FARPROC)SetWindowLong(control->window, GWL_WNDPROC, (LONG)ownedit_message);
    set_control_state(index, control->state);
}

// FUNCTION: MENU 0x418020
LRESULT CALLBACK ownedit_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    int index = get_control_index(window);
    OwnEdit *edit = (OwnEdit *)get_control_pointer(window);
    Control *controls = get_controls();
    Font *old_font = get_font();
    set_font(edit->font);
    switch (message) {
    case WM_KILLFOCUS:
        edit->focus = 0;
        mouse_hide();
        show_edit_string(edit, &controls[index]);
        mouse_show();
        break;
    case WM_SETFOCUS:
        edit->focus = 1;
        mouse_hide();
        show_edit_string(edit, &controls[index]);
        mouse_show();
        break;
    case WM_ERASEBKGND:
        return 1;
    case WM_DRAWITEM:
        mouse_hide();
        show_edit_string(edit, &controls[index]);
        mouse_show();
        return 1;
    case WM_KEYDOWN:
        check_form_key_pressed(wparam);
        switch (wparam) {
        case VK_TAB:
            if (GetKeyState(VK_SHIFT) < 0) {
                focus_prev_control(GetFocus());
                return 1;
            }
            focus_next_control(GetFocus());
            return 1;
        case VK_RETURN:
        case VK_END:
        case VK_HOME:
        case VK_LEFT:
        case VK_UP:
        case VK_RIGHT:
        case VK_DOWN:
        case VK_INSERT:
        case VK_DELETE:
            mouse_hide();
            handle_ownedit_key(window, wparam, wparam);
            mouse_show();
            return 1;
        }
        break;
    case WM_CHAR:
        mouse_hide();
        if (!handle_ownedit_key(window, wparam, wparam))
            return 0;
        mouse_show();
        break;
    case WM_SYSKEYDOWN:
        check_form_key_pressed(wparam);
        break;
    case WM_CTLCOLOREDIT:
        return set_edit_box_colors((HDC)wparam, (HWND)lparam);
    case WM_RBUTTONDOWN:
        return 0;
    }
    set_font(old_font);
    CallWindowProc(ownedit_proc, window, message, wparam, lparam);
    return 1;
}
