// msg.cpp: window messages and keyboard check (C:\work\winlib\Msg.cpp).
#include <stdlib.h>

extern "C" __declspec(dllimport) int __stdcall KillTimer(void *window, unsigned int id);

// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);

struct Msg {
    void *window;            // +0x00
    unsigned int message;    // +0x04
    unsigned int wparam;
    long lparam;
    unsigned long time;
    long x, y;
};
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(Msg *msg, void *window, unsigned int first, unsigned int last, unsigned int remove);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const Msg *msg);
extern "C" __declspec(dllimport) long __stdcall DispatchMessageA(const Msg *msg);
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int key);

extern void (*on_quit)();
extern int has_on_quit;
extern void *di_window;

// FUNCTION: MENU 0x410970
int handle_mouse();

#pragma auto_inline(off)

// FUNCTION: MENU 0x4130b0
int handle_messages()
{
    Msg msg;
    while (PeekMessageA(&msg, 0, 0, 0, 1)) {
        if (msg.message == 0x12) {
            if (!has_on_quit)
                return 1;
            on_quit();
        }
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}

// FUNCTION: MENU 0x413140
int handle_one_message()
{
    Msg msg;
    if (PeekMessageA(&msg, 0, 0, 0, 1)) {
        if (msg.message == 0x12)
            exit(0);
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    } else
        handle_mouse();
    return 0;
}

struct Rect {
    long left, top, right, bottom;
};
struct PaintStruct {
    void *dc;
    int erase;
    Rect paint;
    char pad18[0x28];
};
struct DrawItem {
    unsigned int type, id, item, action, state;
    void *window;            // +0x14
};
extern "C" __declspec(dllimport) long __stdcall DefWindowProcA(void *window, unsigned int message, unsigned int wparam, long lparam);
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int code);
extern "C" __declspec(dllimport) int __stdcall GetUpdateRect(void *window, Rect *rect, int erase);
extern "C" __declspec(dllimport) void *__stdcall BeginPaint(void *window, PaintStruct *paint);
extern "C" __declspec(dllimport) int __stdcall EndPaint(void *window, const PaintStruct *paint);
extern "C" __declspec(dllimport) void *__stdcall SetCursor(void *cursor);

typedef int (*MessageHandler)(void *window, unsigned int message, unsigned int wparam, long lparam);
extern MessageHandler on_command;
extern MessageHandler on_char;
extern MessageHandler on_sys_char;
extern MessageHandler on_sys_key_down;
extern MessageHandler on_mouse_move;
extern MessageHandler on_left_down;
extern MessageHandler on_left_up;
extern MessageHandler on_right_down;
extern MessageHandler on_right_up;
extern MessageHandler on_kill_focus;
extern MessageHandler on_set_focus;
extern MessageHandler on_set_cursor;
extern MessageHandler on_paint;
extern MessageHandler on_key_down;
extern MessageHandler on_init_menu;
extern MessageHandler on_menu_select;
extern MessageHandler on_draw_item;
extern MessageHandler on_measure_item;
extern MessageHandler on_palette_changed;
extern MessageHandler on_query_palette;
extern int window_x;
extern int window_y;
extern int window_active;
extern int window_minimised;
extern int mouse_initialised;
int mouse_visible();
int get_mouse_type();
// FUNCTION: MENU 0x410dd0
int dispatch_form_message(void *window, unsigned int message, unsigned int wparam, long lparam);
int run_timer(int id);

// FUNCTION: MENU 0x4131a0
long __stdcall window_procedure(void *window, unsigned int message, unsigned int wparam, long lparam)
{
    Rect update;
    PaintStruct paint;
    switch (message) {
    case 0x06:
        window_x = wparam & 0xffff;
        window_y = wparam >> 16;
        return 0;
    case 0x0f:
        if (on_paint) {
            on_paint(window, message, wparam, lparam);
            return 0;
        }
        if (GetUpdateRect(window, &update, 0)) {
            BeginPaint(window, &paint);
            EndPaint(window, &paint);
        }
        return 0;
    case 0x8:
        if (on_kill_focus) {
            on_kill_focus(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x7:
        if (on_set_focus) {
            on_set_focus(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x02:
        trace(" %s(%d) : DESTROY MESSAGE\n", "C:\\work\\winlib\\Msg.cpp", 350);
        PostQuitMessage(0);
        break;
    case 0x1:
        break;
    case 0x12:
        trace(" %s(%d) : QUIT MESSAGE\n", "C:\\work\\winlib\\Msg.cpp", 354);
        break;
    case 0x1c:
        window_active = wparam & 0xffff;
        window_minimised = wparam >> 16;
        return 0;
    case 0x20:
        if (mouse_initialised && mouse_visible()) {
            switch (get_mouse_type()) {
            case 2:
                SetCursor(0);
            }
        } else
            SetCursor(0);
        if (on_set_cursor) {
            on_set_cursor(window, message, wparam, lparam);
            return 0;
        }
        return 1;
    case 0x14:
        return 1;
    case 0x2b:
        if (on_draw_item) {
            on_draw_item(window, message, wparam, lparam);
            return 0;
        }
        if (((DrawItem *)lparam)->window != di_window)
            return dispatch_form_message(((DrawItem *)lparam)->window, message, wparam, lparam);
        break;
    case 0x2c:
        if (on_measure_item) {
            on_measure_item(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x100:
        if (on_key_down) {
            on_key_down(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x106:
        if (on_sys_char) {
            on_sys_char(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x104:
        if (on_sys_key_down) {
            on_sys_key_down(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x102:
        if (on_char) {
            on_char(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x111:
        if (on_command) {
            on_command(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x113:
        run_timer(wparam);
        break;
    case 0x116:
        if (on_init_menu) {
            on_init_menu(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x11f:
        if (on_menu_select) {
            on_menu_select(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x200:
        if (on_mouse_move) {
            on_mouse_move(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x201:
        if (on_left_down) {
            on_left_down(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x202:
        if (on_left_up) {
            on_left_up(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x204:
        if (on_right_down) {
            on_right_down(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x205:
        if (on_right_up) {
            on_right_up(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x30f:
        if (on_query_palette) {
            on_query_palette(window, message, wparam, lparam);
            return 0;
        }
        break;
    case 0x311:
        if (on_palette_changed) {
            on_palette_changed(window, message, wparam, lparam);
            return 0;
        }
        break;
    }
    return DefWindowProcA(window, message, wparam, lparam);
}

// FUNCTION: MENU 0x413700
int is_key_down(int key)
{
    if (key & 0x100) {
        if (GetAsyncKeyState(16) < 0)
            return GetAsyncKeyState(key) < 0 ? -1 : 0;
    } else {
        if (GetAsyncKeyState(16) >= 0)
            return GetAsyncKeyState(key) < 0 ? -1 : 0;
    }
    return 0;
}

struct Timer {
    int id;                  // +0x00
    int time;                // +0x04
    void (*run)();           // +0x08
};
// GLOBAL: MENU 0x44f4b8
extern Timer *timers;
// GLOBAL: MENU 0x44f4bc
extern int timer_count;
// GLOBAL: MENU 0x44f4c0
extern int timers_ready;

// It stops timer -1: the number is taken after it is cleared.
// FUNCTION: MENU 0x418290
int stop_timer(int id)
{
    if (!timers_ready)
        return 0;
    for (int i = 0; i < timer_count; i++) {
        if (timers[i].id == id) {
            timers[i].id = -1;
            timers[i].time = -1;
            timers[i].run = 0;
            KillTimer(di_window, timers[i].id);
        }
    }
    return 0;
}

// FUNCTION: MENU 0x418310
int stop_timers()
{
    if (!timers_ready)
        return 0;
    for (int i = 0; i < timer_count; i++)
        if (timers[i].id != -1 && timers[i].time != -1 && timers[i].run)
            stop_timer(timers[i].id);
    return 0;
}

// FUNCTION: MENU 0x418370
int run_timer(int id)
{
    if (!timers_ready)
        return 0;
    for (int i = 0; i < timer_count; i++)
        if (timers[i].id == id && timers[i].time != -1 && timers[i].run)
            timers[i].run();
    return 0;
}
