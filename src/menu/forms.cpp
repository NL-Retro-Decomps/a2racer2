// forms.cpp: windows with controls.
#include "com.h"

#pragma auto_inline(off)

extern IUnknown_ *object_4fa56c;

// FUNCTION: MENU 0x40f900
void release_4fa56c()
{
    if (object_4fa56c) {
        object_4fa56c->Release();
        object_4fa56c = 0;
    }
}

struct Control {
    int x, y;
    int type;                // +0x08 -1 behind the last one
    int f0c;
    int state;               // +0x10
    int old_state;           // +0x14
    void *window;            // +0x18
};
extern "C" __declspec(dllimport) void *__stdcall SetFocus(void *window);
extern "C" __declspec(dllimport) void *__stdcall GetFocus();

extern int last_control;
extern Control *controls;
#pragma pack(push, 1)
struct ControlType {
    char used;               // +0x00
    char pad01[0x14];
    int (__stdcall *message)(void *window, unsigned int message, unsigned int wparam, long lparam); // +0x15
};
#pragma pack(pop)
extern ControlType control_types[];

// FUNCTION: MENU 0x411970
int get_control_index(void *window);

// FUNCTION: MENU 0x410dd0
int dispatch_form_message(void *window, unsigned int message, unsigned int wparam, long lparam)
{
    int type = controls[get_control_index(window)].type;
    if (type != -1 && control_types[type].used) {
        if (control_types[type].message)
            return control_types[type].message(window, message, wparam, lparam);
    } else
        fatal_error(" %s(%d) : (dispatch_form_message) Unused control type found (%d) ", "C:\\work\\winlib\\Forms.cpp", 58, type);
    return 0;
}

// FUNCTION: MENU 0x410e40
void focus_next_control(void *window)
{
    int i = get_control_index(window);
    do {
        if (i == last_control)
            i = 0;
        else
            i++;
    } while (!SetFocus(controls[i].window));
}

// FUNCTION: MENU 0x410e80
void focus_prev_control(void *window)
{
    int i = get_control_index(window);
    do {
        if (i == 0)
            i = last_control;
        else
            i--;
    } while (!SetFocus(controls[i].window));
}

// FUNCTION: MENU 0x4110e0
int get_focused_control()
{
    return get_control_index(GetFocus());
}

// FUNCTION: MENU 0x411780
int get_last_control()
{
    return last_control;
}

// FUNCTION: MENU 0x411790
int get_old_control_state(int index)
{
    if (!controls[index].window || index < 0 || index > last_control)
        fatal_error(" %s(%d) : (get_old_control_state) control doesn't existed (%d) ", "C:\\work\\winlib\\Forms.cpp", 588, index);
    return controls[index].old_state;
}

// FUNCTION: MENU 0x4117e0
int get_control_type(int index)
{
    if (!controls[index].window || index < 0 || index > last_control)
        fatal_error(" %s(%d) : (get_control_type) control doesn't existe (%d) ", "C:\\work\\winlib\\Forms.cpp", 606, index);
    return controls[index].type;
}

// FUNCTION: MENU 0x411830
int get_control_state(int index)
{
    if (!controls[index].window || index < 0 || index > last_control)
        fatal_error(" %s(%d) : (get_control_state) control doesn't existed (%d) ", "C:\\work\\winlib\\Forms.cpp", 625, index);
    return controls[index].state;
}

// FUNCTION: MENU 0x411880
void *get_control_window(int index)
{
    if (!controls[index].window || index < 0 || index > last_control)
        fatal_error(" %s(%d) : (get_control_x) control doesn't existed (%d) ", "C:\\work\\winlib\\Forms.cpp", 643, index);
    return controls[index].window;
}

// FUNCTION: MENU 0x4118d0
int get_control_x(int index)
{
    if (!controls[index].window || index < 0 || index > last_control)
        fatal_error(" %s(%d) : (get_control_x) control doesn't existed (%d) ", "C:\\work\\winlib\\Forms.cpp", 661, index);
    return controls[index].x;
}

// FUNCTION: MENU 0x411920
int get_control_y(int index)
{
    if (!controls[index].window || index < 0 || index > last_control)
        fatal_error(" %s(%d) : (get_control_y) control doesn't existed (%d) ", "C:\\work\\winlib\\Forms.cpp", 679, index);
    return controls[index].y;
}

// FUNCTION: MENU 0x411970
int get_control_index(void *window)
{
    for (int i = 0; controls[i].type != -1; i++)
        if (controls[i].window == window)
            return i;
    fatal_error(" %s(%d) : (get_control_index) window isn't a control (%d) ", "C:\\work\\winlib\\Forms.cpp", 709, window);
    return -1;
}

// FUNCTION: MENU 0x411b90
Control *get_controls()
{
    return controls;
}
