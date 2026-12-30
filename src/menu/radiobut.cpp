// radiobut.cpp: radio buttons, one of a form's is on (C:\work\winlib\Radiobut.cpp).
// COMPILED BY: vc50sp1
#include "controls.h"

#pragma auto_inline(off)

#define RADIOBUT_FILE "C:\\work\\winlib\\Radiobut.cpp"

#pragma pack(push, 1)
struct RadioButton {
    int anim;                // +0x00 frames: off, off with focus, on, on with focus, disabled
    int width;               // +0x04
    int height;              // +0x08
    unsigned char hotkey;    // +0x0c
    const char *text;        // +0x0d
    int text_type;           // +0x11
    int font;                // +0x15
    int align;               // +0x19
    int state;               // +0x1d 4: on
};
#pragma pack(pop)

// GLOBAL: MENU 0x44f8b0
extern FARPROC radiobutton_proc;
// GLOBAL: MENU 0x44f880
extern DRAWITEMSTRUCT radiobutton_item;

LRESULT CALLBACK radiobutton_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

// The push buttons and toggle buttons use it too: the linker joined their equal functions.
// FUNCTION: MENU 0x419ae0
int is_radiobutton_hotkey(Control *control, int key)
{
    RadioButton *button = (RadioButton *)control->data;
    return button->hotkey == key;
}

// FUNCTION: MENU 0x419b00
void destroy_radiobutton(Control *control)
{
    if (!control->window)
        fatal_error(" %s(%d) : (destroy_radiobutton) no valid window handle.", RADIOBUT_FILE, 62);
    DestroyWindow(control->window);
}

// FUNCTION: MENU 0x419b30
void create_radiobutton(Control *control, int index)
{
    RadioButton *button = (RadioButton *)control->data;
    int image = get_control_frame_image(button->anim, 0);
    if (button->width == -1)
        button->width = track_data[image].width;
    if (button->height == -1)
        button->height = track_data[image].height;
    if (anims[button->anim].count < 5)
        fatal_error(" %s(%d) : (create_radiobutton) not enough button states/frames in anim (5) (%d) ", RADIOBUT_FILE, 88, anims[button->anim].count);
    check_control_position(index, control->x, control->y, button->width, button->height);
    control->window = CreateWindowEx(0, "BUTTON", button->text, 0x5001000b, control->x, control->y, button->width, button->height,
                                     di_window, (HMENU)index, (HINSTANCE)GetWindowLong(di_window, GWL_HINSTANCE), 0);
    if (!control->window)
        fatal_error("Unable to create a window for radiobutton (%d)", index);
    radiobutton_proc = (FARPROC)SetWindowLong(control->window, GWL_WNDPROC, (LONG)radiobutton_message);
    set_control_state(index, control->state);
    button->state = control->state;
}

// FUNCTION: MENU 0x419c40
void release_radiobutton(int index)
{
    RadioButton *button;
    int i = index;
    while (1) {
        i = get_previous_control_index(i, 6);
        if (i != -1) {
            button = (RadioButton *)get_control_pointer_by_index(i);
            if (button->state != 4)
                continue;
            button->state = 0;
            radiobutton_item.hwndItem = get_control_window(i);
            radiobutton_item.itemState = 0;
            SendMessage(radiobutton_item.hwndItem, WM_DRAWITEM, 0, (LPARAM)&radiobutton_item);
            return;
        }
        break;
    }
    i = index;
    while (1) {
        i = get_next_control_index(i, 6);
        if (i != -1) {
            button = (RadioButton *)get_control_pointer_by_index(i);
            if (button->state != 4)
                continue;
            button->state = 0;
            radiobutton_item.hwndItem = get_control_window(i);
            radiobutton_item.itemState = 0;
            SendMessage(radiobutton_item.hwndItem, WM_DRAWITEM, 0, (LPARAM)&radiobutton_item);
            return;
        }
        break;
    }
}

// FUNCTION: MENU 0x419cd0
void redraw_radiobutton(Control *control)
{
    RadioButton *button = (RadioButton *)control->data;
    int index = get_control_index(control->window);
    int x = button->width / 2;
    int y = button->height / 2;
    int image = get_control_frame_image(button->anim, 0);
    clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
    if (button->text)
        draw_control_window_text(index, button->text_type, button->font, button->font, button->align);
}

// FUNCTION: MENU 0x419d60
void draw_radiobutton(DRAWITEMSTRUCT *item)
{
    int index = get_control_index(item->hwndItem);
    RadioButton *button = (RadioButton *)get_control_pointer(item->hwndItem);
    int x = button->width / 2;
    int y = button->height / 2;
    int image;
    if (index == -1)
        fatal_error(" %s(%d) : (draw_radiobutton) no valid window handle, not in form.", RADIOBUT_FILE, 203);
    mouse_hide();
    switch (item->itemState) {
    case ODS_SELECTED | ODS_FOCUS:
        set_control_state(index, 4);
        button->state = 4;
        image = get_control_frame_image(button->anim, 3);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        release_radiobutton(index);
        break;
    case ODS_FOCUS:
        set_control_state(index, 1);
        if (button->state == 4) {
            image = get_control_frame_image(button->anim, 3);
            clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        } else {
            image = get_control_frame_image(button->anim, 1);
            clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        }
        break;
    case ODS_DISABLED:
        set_control_state(index, 2);
        image = get_control_frame_image(button->anim, 4);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        break;
    default:
        set_control_state(index, 0);
        if (button->state == 4) {
            image = get_control_frame_image(button->anim, 2);
            clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        } else {
            image = get_control_frame_image(button->anim, 0);
            clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        }
        break;
    }
    if (button->text)
        draw_control_window_text(index, button->text_type, button->font, button->font, button->align);
    mouse_show();
}

// FUNCTION: MENU 0x419f30
LRESULT CALLBACK radiobutton_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    switch (message) {
    case WM_KILLFOCUS:
        break;
    case WM_SETFOCUS:
        break;
    case WM_ERASEBKGND:
        return 1;
    case WM_DRAWITEM:
        draw_radiobutton((DRAWITEMSTRUCT *)lparam);
        return 1;
    case WM_KEYDOWN:
        check_form_key_pressed(wparam);
        switch (wparam) {
        case VK_TAB:
            if (GetKeyState(VK_SHIFT) < 0)
                focus_prev_control(GetFocus());
            else
                focus_next_control(GetFocus());
            break;
        case VK_RETURN:
            radiobutton_item.hwndItem = window;
            radiobutton_item.itemState = ODS_SELECTED | ODS_FOCUS;
            SendMessage(window, WM_DRAWITEM, 0, (LPARAM)&radiobutton_item);
            break;
        }
        break;
    case WM_SYSKEYDOWN:
        check_form_key_pressed(wparam);
        break;
    case WM_KEYUP:
        if (wparam == VK_RETURN) {
            radiobutton_item.hwndItem = window;
            radiobutton_item.itemState = GetFocus() == window ? ODS_FOCUS : 0;
            SendMessage(window, WM_DRAWITEM, 0, (LPARAM)&radiobutton_item);
        }
        break;
    case WM_RBUTTONDOWN:
        return 1;
    }
    CallWindowProc(radiobutton_proc, window, message, wparam, lparam);
    return 1;
}
