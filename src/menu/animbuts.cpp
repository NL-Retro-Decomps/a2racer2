// animbuts.cpp: buttons that play an animation when their state changes (C:\work\winlib\Animbuts.cpp).
// COMPILED BY: vc50sp1
#include "controls.h"

#pragma auto_inline(off)

#define ANIMBUTS_FILE "C:\\work\\winlib\\Animbuts.cpp"

#pragma pack(push, 1)
struct AnimButton {
    int normal;              // +0x00 the animations
    int pressed;             // +0x04
    int disabled;            // +0x08
    int focus;               // +0x0c
    int width;               // +0x10
    int height;              // +0x14
    int delay;               // +0x18 milliseconds for each frame
    unsigned char hotkey;    // +0x1c
    const char *text;        // +0x1d
    int text_type;           // +0x21
    int font;                // +0x25
    int align;               // +0x29
};
#pragma pack(pop)

// GLOBAL: MENU 0x44f8e8
extern FARPROC animbutton_proc;
// GLOBAL: MENU 0x44f8b8
extern DRAWITEMSTRUCT animbutton_item;

LRESULT CALLBACK animbutton_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

// FUNCTION: MENU 0x41a060
int is_animbutton_hotkey(Control *control, int key)
{
    AnimButton *button = (AnimButton *)control->data;
    return button->hotkey == key;
}

// FUNCTION: MENU 0x41a080
void destroy_animbutton(Control *control)
{
    if (!control->window)
        fatal_error(" %s(%d) : (destroy_animbutton) no valid window handle.", ANIMBUTS_FILE, 62);
    DestroyWindow(control->window);
}

// FUNCTION: MENU 0x41a0b0
void create_animbutton(Control *control, int index)
{
    AnimButton *button = (AnimButton *)control->data;
    int image = get_control_frame_image(button->normal, 0);
    if (button->width == -1)
        button->width = track_data[image].width;
    if (button->height == -1)
        button->height = track_data[image].height;
    check_control_position(index, control->x, control->y, button->width, button->height);
    control->window = CreateWindowEx(0, "BUTTON", button->text, 0x5001000b, control->x, control->y, button->width, button->height,
                                     di_window, (HMENU)index, (HINSTANCE)GetWindowLong(di_window, GWL_HINSTANCE), 0);
    if (!control->window)
        fatal_error("Unable to create a window for animbutton (%d)", index);
    animbutton_proc = (FARPROC)SetWindowLong(control->window, GWL_WNDPROC, (LONG)animbutton_message);
    if (control->state == 4)
        control->state = 1;
    set_control_state(index, control->state);
    control->old_state = 0;
}

// FUNCTION: MENU 0x41a1b0
void play_button_anim(int anim, int index, int delay, int direction)
{
    AnimButton *button = (AnimButton *)get_control_pointer_by_index(index);
    int frames = anims[anim].count;
    int x = button->width / 2;
    int y = button->height / 2;
    int i, image;
    switch (direction) {
    case 2:
        for (i = frames - 1; i >= 0; i--) {
            image = get_control_frame_image(anim, i);
            clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
            if (button->text)
                draw_control_window_text(index, button->text_type, button->font, button->font, button->align);
            Sleep(delay);
        }
        break;
    default:
        for (i = 0; i < frames; i++) {
            image = get_control_frame_image(anim, i);
            clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
            if (button->text)
                draw_control_window_text(index, button->text_type, button->font, button->font, button->align);
            Sleep(delay);
        }
        break;
    }
}

// FUNCTION: MENU 0x41a300
void redraw_animbutton(Control *control)
{
    AnimButton *button = (AnimButton *)control->data;
    int index = get_control_index(control->window);
    int x = button->width / 2;
    int y = button->height / 2;
    int image = get_control_frame_image(button->normal, anims[button->normal].count - 1);
    clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
    switch (get_control_state(index)) {
    case 1:
    case 4:
        image = get_control_frame_image(button->focus, anims[button->focus].count - 1);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        break;
    default:
        image = get_control_frame_image(button->normal, anims[button->normal].count - 1);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        break;
    }
    if (button->text)
        draw_control_window_text(index, button->text_type, button->font, button->font, button->align);
}

// FUNCTION: MENU 0x41a400
void draw_animbutton(DRAWITEMSTRUCT *item)
{
    int index = get_control_index(item->hwndItem);
    AnimButton *button = (AnimButton *)get_control_pointer(item->hwndItem);
    int x = button->width / 2;
    int y = button->height / 2;
    int image;
    if (index == -1)
        fatal_error(" %s(%d) : (draw_animbutton) no valid window handle, not in form.", ANIMBUTS_FILE, 198);
    mouse_hide();
    switch (item->itemState) {
    case ODS_SELECTED | ODS_FOCUS:
        set_control_state(index, 4);
        play_button_anim(button->pressed, index, button->delay, 1);
        break;
    case ODS_FOCUS:
        if (get_control_state(index) != 4) {
            set_control_state(index, 1);
            play_button_anim(button->focus, index, button->delay, 1);
        } else {
            set_control_state(index, 1);
            image = get_control_frame_image(button->focus, anims[button->focus].count - 1);
            clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        }
        break;
    case ODS_DISABLED:
        if (get_old_control_state(index) != 2) {
            set_control_state(index, 2);
            play_button_anim(button->disabled, index, button->delay, 1);
        }
        break;
    default:
        switch (get_control_state(index)) {
        case 0:
            if (get_old_control_state(index) == 0) {
                set_control_state(index, 0);
                play_button_anim(button->normal, index, button->delay, 1);
            }
            break;
        case 1:
        case 4:
            set_control_state(index, 0);
            image = get_control_frame_image(button->normal, anims[button->normal].count - 1);
            clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
            break;
        case 2:
            set_control_state(index, 0);
            play_button_anim(button->disabled, index, button->delay, 2);
            break;
        default:
            set_control_state(index, 0);
            play_button_anim(button->normal, index, button->delay, 1);
            break;
        }
        break;
    }
    if (button->text)
        draw_control_window_text(index, button->text_type, button->font, button->font, button->align);
    mouse_show();
}

// FUNCTION: MENU 0x41a640
LRESULT CALLBACK animbutton_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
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
        draw_animbutton((DRAWITEMSTRUCT *)lparam);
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
            animbutton_item.hwndItem = window;
            animbutton_item.itemState = ODS_SELECTED | ODS_FOCUS;
            SendMessage(window, WM_DRAWITEM, 0, (LPARAM)&animbutton_item);
            break;
        }
        break;
    case WM_KEYUP:
        if (wparam == VK_RETURN) {
            animbutton_item.hwndItem = window;
            animbutton_item.itemState = GetFocus() == window ? ODS_FOCUS : 0;
            SendMessage(window, WM_DRAWITEM, 0, (LPARAM)&animbutton_item);
        }
        break;
    case WM_SYSKEYDOWN:
        check_form_key_pressed(wparam);
        break;
    case WM_LBUTTONDOWN:
        set_control_state(get_control_index(window), 4);
        break;
    case WM_RBUTTONDOWN:
        return 1;
    }
    CallWindowProc(animbutton_proc, window, message, wparam, lparam);
    return 1;
}
