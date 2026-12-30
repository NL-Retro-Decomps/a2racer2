// controls.h: what the files of the form controls share (Ownedit, Editbox, Radiobut, Animbuts, areabuts,
// Tgglbuts and Buttons.cpp of C:\work\winlib). The names of the types and fields are ours.
#ifndef MENU_CONTROLS_H
#define MENU_CONTROLS_H

#include <windows.h>

// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);

struct Control {
    int x, y;
    int type;                // +0x08
    void *data;              // +0x0c what the control's own file needs
    int state;               // +0x10
    int old_state;           // +0x14
    HWND window;             // +0x18
};
struct AnimFrame {
    int f00;
    int index;
};
struct Anim {
    int count;
    int f04;
    AnimFrame *frames;
};
struct Picture {
    void *data;
    void *surface;
    int width;               // +0x08
    int height;              // +0x0c
    int f10, f14, f18, f1c;
};
typedef void (*focus_callback)(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

// GLOBAL: MENU 0x43ff64
extern HWND di_window;
// GLOBAL: MENU 0x445170
extern Anim *anims;
// GLOBAL: MENU 0x445498
extern Picture *track_data;
// GLOBAL: MENU 0x445144
extern focus_callback on_kill_focus;
// GLOBAL: MENU 0x445148
extern focus_callback on_set_focus;

// FUNCTION: MENU 0x410060
void mouse_hide();
// FUNCTION: MENU 0x4100c0
void mouse_show();
// FUNCTION: MENU 0x410e40
void focus_next_control(HWND window);
// FUNCTION: MENU 0x410e80
void focus_prev_control(HWND window);
// FUNCTION: MENU 0x410ec0
void set_control_state(int index, int state);
// FUNCTION: MENU 0x411490
void draw_control_window_text(int index, int text_type, int font0, int font1, int align);
// FUNCTION: MENU 0x411520
void draw_control_text(int index, const char *text, int text_type, int font0, int font1, int align);
// FUNCTION: MENU 0x411590
int get_control_frame_image(int anim, int frame);
// FUNCTION: MENU 0x4115e0
void check_control_position(int index, int x, int y, int w, int h);
// FUNCTION: MENU 0x4116a0
int get_previous_control_index(int index, int type);
// FUNCTION: MENU 0x411710
int get_next_control_index(int index, int type);
// FUNCTION: MENU 0x411780
int get_last_control();
// FUNCTION: MENU 0x411790
int get_old_control_state(int index);
// FUNCTION: MENU 0x4117e0
int get_control_type(int index);
// FUNCTION: MENU 0x411830
int get_control_state(int index);
// FUNCTION: MENU 0x411880
HWND get_control_window(int index);
// FUNCTION: MENU 0x4118d0
int get_control_x(int index);
// FUNCTION: MENU 0x411920
int get_control_y(int index);
// FUNCTION: MENU 0x411970
int get_control_index(HWND window);
// FUNCTION: MENU 0x4119c0
void *get_control_pointer(HWND window);
// FUNCTION: MENU 0x411a20
void *get_control_pointer_by_index(int index);
// FUNCTION: MENU 0x411b90
Control *get_controls();
// FUNCTION: MENU 0x411ca0
void check_form_key_pressed(int key);
// FUNCTION: MENU 0x411ff0
void blit_region(int from, int to, int x, int y, int x2, int y2, int flags);
// FUNCTION: MENU 0x4126a0
void clip_blit(int focus, int image, int x, int y, int mode);

#endif
