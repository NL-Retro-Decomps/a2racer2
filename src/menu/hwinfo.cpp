// hwinfo.cpp: drives, display cards, and screen modes (C:\work\winlib\Hwinfo.cpp).
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "com.h"

#pragma auto_inline(off)

struct Drive {
    int letter;
    int kind;
};
extern int drives_listed;
extern int drive_count;
extern Drive *drives;

// FUNCTION: MENU 0x418d20
int find_cdrom()
{
    if (!drives_listed)
        fatal_error(" s(%d) : error attempting to find cdrom before drive list was made\n", "C:\\work\\winlib\\Hwinfo.cpp", 40);
    for (int i = 0; i < drive_count; i++)
        if (drives[i].kind == 3)
            return i + 'A';
    return -1;
}

extern void *(__stdcall *global_alloc)(int flags, int size);
extern "C" __declspec(dllimport) unsigned __stdcall GetDriveTypeA(const char *root);

// FUNCTION: MENU 0x418d70
int list_drives(int n)
{
    char root[100];
    if (drives_listed)
        return 0;
    drives = (Drive *)global_alloc(0x40, n * sizeof(Drive));
    if (!drives)
        fatal_error(" %s(%d) : error not enough memory to allocate a palette\n", "C:\\work\\winlib\\Hwinfo.cpp", 63);
    drive_count = n;
    for (int i = 0; i < n; i++) {
        sprintf(root, "%c:\\", i + 'A');
        drives[i].letter = i;
        switch (GetDriveTypeA(root)) {
        case 0:
            drives[i].kind = 0;
            trace("%s = UNAVAILABLE\n", root);
            break;
        case 1:
            drives[i].kind = 0;
            trace("%s = UNAVAILABLE\n", root);
            break;
        case 4:
            drives[i].kind = 4;
            trace("%s = NETWORK\n", root);
            break;
        case 5:
            drives[i].kind = 3;
            trace("%s = CDROM\n", root);
            break;
        case 3:
            drives[i].kind = 2;
            trace("%s = HDD\n", root);
            break;
        case 6:
            drives[i].kind = 5;
            trace("%s = RAM\n", root);
            break;
        case 2:
            drives[i].kind = 1;
            trace("%s = FLOPPY\n", root);
            break;
        }
    }
    drives_listed = 1;
    return 0;
}

struct MemoryStatus {
    unsigned long length;
    unsigned long load;
    unsigned long physical;
    unsigned long free;
    unsigned long rest[4];
};
struct SystemInfo {
    char pad00[0x18];
    unsigned long processor;
    char pad1c[8];
};
extern "C" {
__declspec(dllimport) int __stdcall GetComputerNameA(char *name, unsigned long *size);
__declspec(dllimport) int __stdcall GetUserNameA(char *name, unsigned long *size);
__declspec(dllimport) void __stdcall GlobalMemoryStatus(MemoryStatus *m);
__declspec(dllimport) void __stdcall GetSystemInfo(SystemInfo *i);
__declspec(dllimport) int __stdcall GetSystemMetrics(int index);
}
extern char computer_name[];
extern char user_name[];
extern int has_mouse;
extern int has_network;
extern int slow_machine;
extern int safe_mode;
extern int processor;
extern int physical_memory;
extern int free_memory;
extern int memory_load;

// FUNCTION: MENU 0x418f00
int read_system_info()
{
    unsigned long size;
    MemoryStatus memory;
    SystemInfo info;
    trace("Getting system information\n");
    size = 39;
    if (GetComputerNameA(computer_name, &size))
        trace("Computername = %s\n", computer_name);
    size = 39;
    if (GetUserNameA(user_name, &size))
        trace("Username = %s\n", user_name);
    list_drives(27);
    GlobalMemoryStatus(&memory);
    physical_memory = memory.physical;
    free_memory = memory.free;
    memory_load = memory.load;
    trace("Total Physical Memory     : %d Kb\n", physical_memory / 1024);
    trace("Available Physical Memory : %d Kb\n", free_memory / 1024);
    trace("Memory Load (of total)    : %d\n", memory_load);
    GetSystemInfo(&info);
    processor = info.processor;
    switch (processor) {
    case 386:
        trace("386 processor installed\n");
        break;
    case 486:
        trace("486 processor installed\n");
        break;
    case 586:
        trace("Pentium processor installed\n");
        break;
    default:
        trace("Unknown processor installed\n");
        break;
    }
    switch (GetSystemMetrics(67)) {
    case 0:
        safe_mode = 0;
        trace("Startup = Normal Boot\n");
        break;
    case 1:
        safe_mode = 1;
        trace("Startup = Safe Mode Boot\n");
        break;
    case 2:
        safe_mode = 1;
        trace("Startup = Safe Mode Boot With Network\n");
        break;
    }
    if (GetSystemMetrics(19)) {
        trace("Mouse is present\n");
        has_mouse = 1;
    }
    if (GetSystemMetrics(63)) {
        trace("Network is present\n");
        has_network = 1;
    }
    if (GetSystemMetrics(73)) {
        trace("Windows 95 thinks this is a slow machine\n");
        slow_machine = 1;
    }
    return 0;
}

struct DisplayMode {
    int width;
    int height;
    int bpp;
    int lores;
    int available;
};
extern DisplayMode display_modes[18];

// FUNCTION: MENU 0x4190e0
int find_display_mode(int width, int height, int bpp)
{
    for (int i = 0; i < 18; i++)
        if (display_modes[i].width == width && display_modes[i].height == height && display_modes[i].bpp == bpp)
            return i;
    return -1;
}

struct DisplayCard {
    GUID_ id;
    char description[100];
    char name[100];
};
extern DisplayCard *display_cards;
extern int display_card_next;
extern int display_card_count;
extern int display_cards_allocated;
extern int last_display_card;
extern int card_3dfx;
extern int second_card;

// FUNCTION: MENU 0x419120
int alloc_display_cards(int n)
{
    if (!display_cards_allocated) {
        display_cards = (DisplayCard *)global_alloc(0x40, n * 216);
        if (!display_cards) {
            fatal_error(" %s(%d) : not enough memory to retrieve driver info\n");
            return 2000;
        }
        display_card_count = n;
        display_card_next = 0;
        display_cards_allocated = 1;
    }
    return 0;
}

// FUNCTION: MENU 0x419180
int next_display_card()
{
    if (display_card_next < display_card_count)
        return display_card_next++;
    return -1;
}

int compare_names(const char *a, const char *b);

// FUNCTION: MENU 0x4191a0
int __stdcall display_card_found(GUID_ *id, char *description, char *name, void *context)
{
    int i = next_display_card();
    if (i == -1)
        return 0;
    trace("%s, %s\n", description, name);
    strcpy(display_cards[i].description, description);
    strcpy(display_cards[i].name, name);
    if (strstr(strupr(name), "3DFX")) {
        trace("3dfx driver found %d\n", i);
        card_3dfx = i;
    }
    if (!strnicmp(name, "DD3Dfx", 6)) {
        trace("dd3ddfx driver found %d\n", i);
        card_3dfx = i;
    }
    if (!strnicmp(name, "R3D", 3)) {
        trace("Righteous dd3ddfx driver found %d\n", i);
        card_3dfx = i;
    }
    if (!strnicmp(name, "mnstr2", 6)) {
        trace("Monster 2 driver found %d\n", i);
        card_3dfx = i;
    }
    if (strnicmp(name, "display", 6) && !compare_names(name, ".VXD")) {
        trace("secondary driver found %d\n", i);
        second_card = i;
    }
    if (strrchr(name, '.') && !compare_names(name, ".VXD")) {
        trace("secondary driver found %d\n", i);
        second_card = i;
    }
    if (id)
        display_cards[i].id = *id;
    return 1;
}

typedef int (__stdcall *enumerate_callback)();
long __stdcall DirectDrawEnumerateA(enumerate_callback callback, void *context);

// FUNCTION: MENU 0x419380
int find_display_cards()
{
    int result = alloc_display_cards(20);
    if (result)
        return result;
    DirectDrawEnumerateA((enumerate_callback)display_card_found, 0);
    return 0;
}

// FUNCTION: MENU 0x4193a0
DisplayCard *choose_display_card(int kind)
{
    switch (kind) {
    case 3:
        if (card_3dfx != -1) {
            trace("using 3dfx driver %d\n", card_3dfx);
            return &display_cards[card_3dfx];
        }
        break;
    case 2:
        if (second_card != -1) {
            trace("using unknown secondary driver %d\n", second_card);
            return &display_cards[second_card];
        }
        break;
    case 1:
        if (card_3dfx != -1) {
            trace("using 3dfx driver %d\n", card_3dfx);
            return &display_cards[card_3dfx];
        }
        if (second_card != -1) {
            trace("using unknown secondary driver %d\n", second_card);
            return &display_cards[second_card];
        }
        break;
    case 4:
        if (last_display_card != -1) {
            trace("using user defined driver %d\n", last_display_card);
            return &display_cards[last_display_card];
        }
        break;
    }
    return 0;
}

struct ModeDescription {
    unsigned long size, flags;
    int height;
    int width;
    char pad10[0x44];
    int bpp;
};

// FUNCTION: MENU 0x4194b0
int __stdcall found_mode(ModeDescription *d, void *context)
{
    int width = d->width;
    int height = d->height;
    int bpp = d->bpp;
    trace("mode %d,%d,%d\n", width, height, bpp);
    int i = find_display_mode(width, height, bpp);
    if (i == -1)
        return 1;
    display_modes[i].available = 1;
    return 1;
}

struct IDirectDraw_ : IUnknown_ {
    virtual void __stdcall m0c() = 0; virtual void __stdcall m10() = 0; virtual void __stdcall m14() = 0;
    virtual void __stdcall m18() = 0; virtual void __stdcall m1c() = 0;
    virtual long __stdcall EnumDisplayModes(unsigned long flags, void *desc, void *context, int (__stdcall *cb)(ModeDescription *, void *)) = 0; // +0x20
};
// FUNCTION: MENU 0x40d8c0
const char *dd_error(long result);
extern IDirectDraw_ *display_draw;

// FUNCTION: MENU 0x419500
int list_modes()
{
    trace("getting screen mode info\n");
    long result = display_draw->EnumDisplayModes(0, 0, 0, found_mode);
    if (result)
        fatal_error(" %s(%d) : could not get mode information (%s)\n", "C:\\work\\winlib\\Hwinfo.cpp", 435, dd_error(result));
    trace("done getting screen mode info\n");
    return 0;
}

// FUNCTION: MENU 0x419560
int is_mode_available(int mode)
{
    if (mode < 0 || mode >= 18)
        fatal_error(" %s(%d) : illegal mode index, undefined internal mode\n", "C:\\work\\winlib\\Hwinfo.cpp", 446);
    return display_modes[mode].available;
}

// An empty function, which the options screen calls in its loop. What it once did, and its name, are not known.
// FUNCTION: MENU 0x4195a0
void opties_loop_nop()
{
}
