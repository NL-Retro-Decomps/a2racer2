// winsmall.cpp: small winlib helpers (key list, GDI font metrics, control registration, box list).
// COMPILED BY: vc50sp1
#include <string.h>
#include "com.h"

#pragma auto_inline(off)

extern "C" __declspec(dllimport) void *__stdcall GlobalAlloc(unsigned int flags, unsigned long bytes);
extern "C" __declspec(dllimport) void *__stdcall SelectObject(void *dc, void *obj);
struct Size {
    long cx, cy;
};
extern "C" __declspec(dllimport) int __stdcall GetTextExtentPoint32A(void *dc, const char *str, int count, Size *size);

struct KeyDef {
    int a;
    int b;
    int c;
};
// GLOBAL: MENU 0x439104
extern int key_list_count;
// GLOBAL: MENU 0x445170
extern KeyDef *key_list;
// GLOBAL: MENU 0x445174
extern int key_list_ready;

// FUNCTION: MENU 0x4137f0
int alloc_key_list(int n)
{
    key_list_count = n;
    key_list = (KeyDef *)GlobalAlloc(0x40, n * sizeof(KeyDef));
    if (!key_list)
        return 2000;
    for (int i = 0; i < n; i++) {
        key_list[i].c = 0;
        key_list[i].b = 0;
        key_list[i].a = 0;
    }
    return 0;
}

// FUNCTION: MENU 0x413750
int init_key_list(KeyDef *defs)
{
    int count = 0;
    for (int i = 0; defs[i].b != -1 && defs[i].a != -1; i++)
        count++;
    key_list_count = count;
    if (alloc_key_list(count))
        return 2000;
    for (int j = 0; j < key_list_count; j++) {
        key_list[j].a = defs[j].a;
        key_list[j].b = defs[j].b;
        key_list[j].c = defs[j].c;
    }
    key_list_ready = 1;
    return 0;
}

struct SurfaceC;
struct SurfaceMethods {
    void *slots[17];
    long (__stdcall *GetDC)(SurfaceC *self, void **dc);          // +0x44
    void *slots48[8];
    long (__stdcall *ReleaseDC)(SurfaceC *self, void *dc);       // +0x68
};
struct SurfaceC {
    SurfaceMethods *lpVtbl;
};
void restore_surface(SurfaceC *surface);
// GLOBAL: MENU 0x43ff6c
extern SurfaceC *back_buffer;
// GLOBAL: MENU 0x4454f4
extern int gdi_font_ready;
// GLOBAL: MENU 0x439d38
extern int current_gdi_font;
struct WinFont {
    void *font;              // +0x00
    int bk_mode;             // +0x04
    unsigned long bk_color;  // +0x08
    unsigned long text_color;// +0x0c
};
// GLOBAL: MENU 0x439d40
extern WinFont win_fonts[];

// FUNCTION: MENU 0x416350
long get_gdi_text_height(const char *text, int len)
{
    void *dc;
    Size size;
    restore_surface(back_buffer);
    if (back_buffer->lpVtbl->GetDC(back_buffer, &dc) == 0) {
        if (gdi_font_ready)
            SelectObject(dc, win_fonts[current_gdi_font].font);
        GetTextExtentPoint32A(dc, text, len, &size);
        back_buffer->lpVtbl->ReleaseDC(back_buffer, dc);
        return size.cy;
    }
    return -1;
}

// FUNCTION: MENU 0x4163e0
void *get_current_gdi_font()
{
    if (current_gdi_font != -1)
        return win_fonts[current_gdi_font].font;
    return 0;
}

#pragma pack(push, 1)
struct ControlType {
    char used;               // +0x00
    void *create;            // +0x01
    void *destroy;           // +0x05
    void *hotkey;            // +0x09
    void *help;              // +0x0d
    void *on_focus;          // +0x11
    void *message;           // +0x15
};
#pragma pack(pop)
// GLOBAL: MENU 0x4455d0
extern ControlType control_types[];

// FUNCTION: MENU 0x4171b0
void add_control_to_list(int type, void *create, void *destroy, void *hotkey, void *help, void *on_focus, void *message)
{
    if (control_types[type].used) {
        fatal_error(" %s(%d) : (add_control_to_list) control is already in use (%d).", "C:\\work\\winlib\\Controls.cpp", 82, type);
        return;
    }
    control_types[type].used = 1;
    control_types[type].create = create;
    control_types[type].destroy = destroy;
    control_types[type].hotkey = hotkey;
    control_types[type].help = help;
    control_types[type].on_focus = on_focus;
    control_types[type].message = message;
}

struct BoxItem {
    int f00;
    int id;
};
struct Box {
    int count;
    int f04;
    BoxItem *items;
};
// GLOBAL: MENU 0x4456d8
extern int box_table[10000];
// GLOBAL: MENU 0x44f318
extern int box_count;
// GLOBAL: MENU 0x44f31c
extern char box_ready;

// FUNCTION: MENU 0x417400
void clear_boxes()
{
    memset(box_table, -1, sizeof(box_table));
    box_count = 0;
    box_ready = 1;
}

// FUNCTION: MENU 0x417430
void add_box(Box *box)
{
    for (int i = 0; i < box->count; i++) {
        int id = box->items[i].id;
        for (int j = 0; j < box_count; j++)
            if (box_table[j] == id)
                goto next;
        box_table[box_count] = id;
        box_count++;
    next:;
    }
}

// FUNCTION: MENU 0x417480
void add_listed_boxes(Box *boxes, const int *list)
{
    for (; *list != -1; list++)
        add_box(&boxes[*list]);
}
