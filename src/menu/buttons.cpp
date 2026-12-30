// buttons.cpp: push buttons made of the frames of an animation (C:\work\winlib\Buttons.cpp).
// COMPILED BY: vc50sp1
#include "controls.h"

#pragma auto_inline(off)

#define BUTTONS_FILE "C:\\work\\winlib\\Buttons.cpp"

#pragma pack(push, 1)
struct Button {
    int anim;                // +0x00 frames: normal, focus, disabled, pressed
    int width;               // +0x04
    int height;              // +0x08
    unsigned char hotkey;    // +0x0c
    const char *text;        // +0x0d
    int text_type;           // +0x11
    int font;                // +0x15
    int align;               // +0x19
    int focus_anim;          // +0x1d
    int focus_frame;         // +0x21
};
#pragma pack(pop)

// GLOBAL: MENU 0x44f928
extern FARPROC button_proc;
// GLOBAL: MENU 0x44f930
extern DRAWITEMSTRUCT button_item;

LRESULT CALLBACK button_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

// FUNCTION: MENU 0x41b0a0
void animate_button(Control *control)
{
    Button *button = (Button *)control->data;
    if (button->focus_anim != -1) {
        int index = get_control_index(control->window);
        int frames = anims[button->focus_anim].count;
        int x = button->width / 2;
        int y = button->height / 2;
        int image = get_control_frame_image(button->focus_anim, button->focus_frame);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        if (button->focus_frame < frames - 1)
            button->focus_frame++;
        else
            button->focus_frame = 0;
    }
}

// FUNCTION: MENU 0x41b150
void destroy_button(Control *control)
{
    if (!control->window)
        fatal_error(" %s(%d) : (destroy_button) no valid window handle.", BUTTONS_FILE, 85);
    DestroyWindow(control->window);
}

// FUNCTION: MENU 0x41b180
void create_button(Control *control, int index)
{
    Button *button = (Button *)control->data;
    int image = get_control_frame_image(button->anim, 0);
    if (button->width == -1)
        button->width = track_data[image].width;
    if (button->height == -1)
        button->height = track_data[image].height;
    if (anims[button->anim].count < 4)
        fatal_error(" %s(%d) : (create_button) not enough button states/frames in anim (4) (%d) ", BUTTONS_FILE, 111, anims[button->anim].count);
    check_control_position(index, control->x, control->y, button->width, button->height);
    control->window = CreateWindowEx(0, "BUTTON", button->text, 0x5001000b, control->x, control->y, button->width, button->height,
                                     di_window, (HMENU)index, (HINSTANCE)GetWindowLong(di_window, GWL_HINSTANCE), 0);
    if (!control->window)
        fatal_error("Unable to create a window for controlbutton (%d)", index);
    button_proc = (FARPROC)SetWindowLong(control->window, GWL_WNDPROC, (LONG)button_message);
    button->focus_frame = 0;
    if (button->focus_anim == -1)
        button->focus_anim = -1;
    else {
        get_control_frame_image(button->focus_anim, 0);
        if (anims[button->focus_anim].count == 1)
            fatal_error(" %s(%d) : (create_button) Anim focus needs more frames then 1 (%d) ", BUTTONS_FILE, 142, button->focus_anim);
    }
    if (control->state == 4)
        control->state = 1;
    set_control_state(index, control->state);
}

// FUNCTION: MENU 0x41b2e0
void redraw_button(Control *control)
{
    int index = get_control_index(control->window);
    Button *button = (Button *)get_control_pointer(control->window);
    int x = button->width / 2;
    int y = button->height / 2;
    int image;
    switch (get_control_state(index)) {
    case 1:
    case 4:
        image = get_control_frame_image(button->anim, 1);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        break;
    default:
        image = get_control_frame_image(button->anim, 0);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        break;
    }
    if (button->text)
        draw_control_window_text(index, button->text_type, button->font, button->font, button->align);
}

// FUNCTION: MENU 0x41b3c0
void draw_button(DRAWITEMSTRUCT *item)
{
    int index = get_control_index(item->hwndItem);
    Button *button = (Button *)get_control_pointer(item->hwndItem);
    int x = button->width / 2;
    int y = button->height / 2;
    int image;
    if (index == -1)
        fatal_error(" %s(%d) : (draw_button) no valid window handle, not in form.", BUTTONS_FILE, 198);
    mouse_hide();
    switch (item->itemState) {
    case ODS_SELECTED | ODS_FOCUS:
        set_control_state(index, 4);
        image = get_control_frame_image(button->anim, 1);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        break;
    case ODS_FOCUS:
        set_control_state(index, 1);
        image = get_control_frame_image(button->anim, 3);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        break;
    case ODS_DISABLED:
        set_control_state(index, 2);
        if (!button->text)
            image = get_control_frame_image(button->anim, 2);
        else
            image = get_control_frame_image(button->anim, 0);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        break;
    default:
        set_control_state(index, 0);
        image = get_control_frame_image(button->anim, 0);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        break;
    }
    if (button->text)
        draw_control_window_text(index, button->text_type, button->font, button->font, button->align);
    if (item->itemState == ODS_DISABLED) {
        if (button->text)
            image = get_control_frame_image(button->anim, 2);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
    }
    mouse_show();
}

// FUNCTION: MENU 0x41b530
LRESULT CALLBACK button_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    switch (message) {
    case WM_KILLFOCUS:
        if (on_kill_focus) {
            on_kill_focus(window, WM_KILLFOCUS, wparam, lparam);
            return 0;
        }
        break;
    case WM_SETFOCUS:
        if (on_set_focus) {
            on_set_focus(window, WM_SETFOCUS, wparam, lparam);
            return 0;
        }
        break;
    case WM_ERASEBKGND:
        return 1;
    case WM_DRAWITEM:
        draw_button((DRAWITEMSTRUCT *)lparam);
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
            button_item.hwndItem = window;
            button_item.itemState = ODS_SELECTED | ODS_FOCUS;
            SendMessage(window, WM_DRAWITEM, 0, (LPARAM)&button_item);
            return 1;
        }
        return 1;
    case WM_SYSKEYDOWN:
        check_form_key_pressed(wparam);
        break;
    case WM_KEYUP:
        if (wparam == VK_RETURN) {
            button_item.hwndItem = window;
            button_item.itemState = GetFocus() == window ? ODS_FOCUS : 0;
            SendMessage(window, WM_DRAWITEM, 0, (LPARAM)&button_item);
        }
        break;
    case WM_RBUTTONDOWN:
        return 1;
    }
    CallWindowProc(button_proc, window, message, wparam, lparam);
    return 1;
}
