// areabuts.cpp: areas of the screen that can be clicked (C:\work\winlib\areabuts.CPP).
// COMPILED BY: vc50sp1
#include <stdio.h>
#include "controls.h"

#pragma auto_inline(off)

#define AREABUTS_FILE "C:\\work\\winlib\\areabuts.CPP"

#pragma pack(push, 1)
struct AreaButton {
    int width;               // +0x00
    int height;              // +0x04
    int anim;                // +0x08 -1: nothing is drawn
    int f0c;
    unsigned char hotkey;    // +0x10
};
#pragma pack(pop)

// GLOBAL: MENU 0x44f8ec
extern FARPROC areabutton_proc;

LRESULT CALLBACK areabutton_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

// FUNCTION: MENU 0x41a7e0
int is_areabutton_hotkey(Control *control, int key)
{
    AreaButton *button = (AreaButton *)control->data;
    return button->hotkey == key;
}

// FUNCTION: MENU 0x41a800
void destroy_areabutton(Control *control)
{
    if (!control->window)
        fatal_error(" %s(%d) : (destroy_areabutton) no valid window handle.", AREABUTS_FILE, 43);
    DestroyWindow(control->window);
}

// FUNCTION: MENU 0x41a830
void create_areabutton(Control *control, int index)
{
    AreaButton *button = (AreaButton *)control->data;
    int x = button->width / 2;
    int y = button->height / 2;
    if (button->anim != -1 && button->f0c && (button->width == -1 || button->height == -1))
        fatal_error(" %s(%d) : (create_areabutton) no width or height given width (%d) height (%d).", AREABUTS_FILE, 66, button->width, button->height);
    if (button->anim != -1) {
        int image = get_control_frame_image(button->anim, 0);
        if (button->width == -1)
            button->width = track_data[image].width;
        if (button->height == -1)
            button->height = track_data[image].height;
        check_control_position(index, control->x, control->y, button->width, button->height);
        clip_blit(0, image, x + control->x, y + control->y, 1);
    }
    check_control_position(index, control->x, control->y, button->width, button->height);
    control->window = CreateWindowEx(0, "STATIC", 0, 0x50000000, control->x, control->y, button->width, button->height,
                                     di_window, (HMENU)index, (HINSTANCE)GetWindowLong(di_window, GWL_HINSTANCE), 0);
    if (!control->window)
        fatal_error("Unable to create a window for areabutton (%d)", index);
    areabutton_proc = (FARPROC)SetWindowLong(control->window, GWL_WNDPROC, (LONG)areabutton_message);
    set_control_state(index, control->state);
}

// FUNCTION: MENU 0x41a9a0
void redraw_areabutton(Control *control)
{
    get_control_index(control->window);
    AreaButton *button = (AreaButton *)get_control_pointer(control->window);
    int w = button->width;
    int h = button->height;
    blit_region(2, 0, control->x, control->y, control->x + w, control->y + h, 0);
}

// FUNCTION: MENU 0x41a9e0
LRESULT CALLBACK areabutton_message(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    PAINTSTRUCT paint;
    switch (message) {
    case WM_SETFOCUS:
        if (GetKeyState(VK_SHIFT) < 0)
            focus_prev_control(GetFocus());
        else
            focus_next_control(GetFocus());
        break;
    case WM_PAINT:
        BeginPaint(window, &paint);
        EndPaint(window, &paint);
        return 1;
    case WM_ERASEBKGND:
        return 1;
    case WM_DRAWITEM:
        return 1;
    case WM_KEYDOWN:
        check_form_key_pressed(wparam);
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
    CallWindowProc(areabutton_proc, window, message, wparam, lparam);
    return 1;
}
