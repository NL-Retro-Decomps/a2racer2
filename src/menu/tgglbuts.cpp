// tgglbuts.cpp: buttons that step through a list of states (C:\work\winlib\Tgglbuts.cpp).
// COMPILED BY: vc50sp1
#include "controls.h"

#pragma auto_inline(off)

#define TGGLBUTS_FILE "C:\\work\\winlib\\Tgglbuts.cpp"

#pragma pack(push, 1)
struct ToggleButton {
    int anim;                // +0x00 two frames for each state: normal and focus
    int width;               // +0x04
    int height;              // +0x08
    unsigned char hotkey;    // +0x0c
    int state;               // +0x0d
    const char **texts;      // +0x11 one for each state
    int text_type;           // +0x15
    int font;                // +0x19
    int align;               // +0x1d
};
#pragma pack(pop)

// GLOBAL: MENU 0x44f8f0
extern FARPROC togglebutton_proc;
// GLOBAL: MENU 0x44f8f8
extern DRAWITEMSTRUCT togglebutton_item;

LRESULT CALLBACK togglebutton_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

// FUNCTION: MENU 0x41ab00
void set_togglebutton_togglestate(int index, int state)
{
    if (index < 0 || index > get_last_control())
        fatal_error(" %s(%d) : (set_togglebutton_togglestate) control doesn't exist (%d) ", TGGLBUTS_FILE, 97, index);
    if (get_control_type(index) != 2)
        fatal_error(" %s(%d) : (get_togglebutton_togglestate) control isn't a togglebutton (%d) ", TGGLBUTS_FILE, 102, index);
    ToggleButton *button = (ToggleButton *)get_control_pointer_by_index(index);
    int states = anims[button->anim].count / 2;
    if (state > states)
        fatal_error(" %s(%d) : (set_togglebutton_togglestate) state doesn't exist (max.) (%d) ", TGGLBUTS_FILE, 109, states);
    button->state = state;
}

// FUNCTION: MENU 0x41ab90
void destroy_togglebutton(Control *control)
{
    if (!control->window)
        fatal_error(" %s(%d) : (destroy_togglebutton) no valid window handle.", TGGLBUTS_FILE, 122);
    DestroyWindow(control->window);
}

// FUNCTION: MENU 0x41abc0
void create_togglebutton(Control *control, int index)
{
    ToggleButton *button = (ToggleButton *)control->data;
    int image = get_control_frame_image(button->anim, 0);
    if (button->width == -1)
        button->width = track_data[image].width;
    if (button->height == -1)
        button->height = track_data[image].height;
    check_control_position(index, control->x, control->y, button->width, button->height);
    control->window = CreateWindowEx(0, "BUTTON", 0, 0x5001000b, control->x, control->y, button->width, button->height,
                                     di_window, (HMENU)index, (HINSTANCE)GetWindowLong(di_window, GWL_HINSTANCE), 0);
    if (!control->window)
        fatal_error("Unable to create a window for togglebutton (%d)", index);
    set_togglebutton_togglestate(index, button->state);
    togglebutton_proc = (FARPROC)SetWindowLong(control->window, GWL_WNDPROC, (LONG)togglebutton_message);
    set_control_state(index, control->state);
}

// FUNCTION: MENU 0x41acb0
void redraw_togglebutton(Control *control)
{
    ToggleButton *button = (ToggleButton *)control->data;
    int index = get_control_index(control->window);
    int state = button->state;
    int x = button->width / 2;
    int y = button->height / 2;
    int image = get_control_frame_image(button->anim, state * 2);
    clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
    if (button->texts && button->texts[state])
        draw_control_text(index, button->texts[state], button->text_type, button->font, button->font, button->align);
}

// FUNCTION: MENU 0x41ad50
void draw_togglebutton(DRAWITEMSTRUCT *item)
{
    int index = get_control_index(item->hwndItem);
    ToggleButton *button = (ToggleButton *)get_control_pointer(item->hwndItem);
    int state = button->state;
    int x = button->width / 2;
    int y = button->height / 2;
    int image;
    if (index == -1)
        fatal_error(" %s(%d) : (draw_togglebutton) no valid window handle, not in form.", TGGLBUTS_FILE, 209);
    mouse_hide();
    switch (item->itemState) {
    case ODS_SELECTED | ODS_FOCUS:
        set_control_state(index, 4);
        if (state == anims[button->anim].count / 2 - 1)
            state = 0;
        else
            state++;
        set_togglebutton_togglestate(index, state);
        image = get_control_frame_image(button->anim, state * 2 + 1);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        break;
    case ODS_FOCUS:
        set_control_state(index, 1);
        image = get_control_frame_image(button->anim, state * 2 + 1);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        break;
    case ODS_DISABLED:
        set_control_state(index, 2);
        if (!button->texts)
            image = get_control_frame_image(button->anim, state * 2);
        else
            image = get_control_frame_image(button->anim, state * 2);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        break;
    default:
        set_control_state(index, 0);
        image = get_control_frame_image(button->anim, state * 2);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
        break;
    }
    if (button->texts && button->texts[state])
        draw_control_text(index, button->texts[state], button->text_type, button->font, button->font, button->align);
    if (item->itemState == ODS_DISABLED) {
        if (button->texts)
            image = get_control_frame_image(button->anim, state * 2);
        clip_blit(0, image, get_control_x(index) + x, get_control_y(index) + y, 1);
    }
    mouse_show();
}

// FUNCTION: MENU 0x41af20
LRESULT CALLBACK togglebutton_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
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
        return 0;
    case WM_DRAWITEM:
        draw_togglebutton((DRAWITEMSTRUCT *)lparam);
        return 0;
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
            togglebutton_item.hwndItem = window;
            togglebutton_item.itemState = ODS_SELECTED | ODS_FOCUS;
            SendMessage(window, WM_DRAWITEM, 0, (LPARAM)&togglebutton_item);
            break;
        }
        break;
    case WM_SYSKEYDOWN:
        check_form_key_pressed(wparam);
        break;
    case WM_KEYUP:
        if (wparam == VK_RETURN) {
            togglebutton_item.hwndItem = window;
            togglebutton_item.itemState = GetFocus() == window ? ODS_FOCUS : 0;
            SendMessage(window, WM_DRAWITEM, 0, (LPARAM)&togglebutton_item);
        }
        break;
    case WM_RBUTTONDOWN:
        return 0;
    }
    CallWindowProc(togglebutton_proc, window, message, wparam, lparam);
    return 1;
}
