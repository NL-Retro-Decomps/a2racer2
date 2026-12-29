// filepath.cpp: CD-ROM check and file path resolution (C:\work\winlib\Filepath.cpp).
// COMPILED BY: vc50sp1
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "com.h"

int find_cdrom();

// GLOBAL: MENU 0x43a378
extern char install_error[256];
// GLOBAL: MENU 0x4456cc
extern const char *cdrom_folder;
// GLOBAL: MENU 0x4456d0
extern char cdrom_letter[4];
// GLOBAL: MENU 0x43e570
extern const char ini_default[];

// FUNCTION: MENU 0x417220
void set_install_error(const char *text)
{
    if (!text)
        fatal_error("%s[%d]: Null string as error string not allowed\n", "C:\\work\\winlib\\Filepath.cpp", 32);
    strncpy(install_error, text, 255);
}

// FUNCTION: MENU 0x417260
void check_cdrom(const char *folder, const char *name)
{
    char path[260];
    if (folder) {
        cdrom_folder = folder;
        sprintf(path, "x:%s\\%s", folder, name);
    } else {
        cdrom_folder = "\\";
        sprintf(path, "x:\\%s", name);
    }
    if (getenv("NOCD")) {
        cdrom_letter[0] = *getenv("NOCD");
        return;
    }
    int letter = find_cdrom();
    if (letter == -1)
        fatal_error("fatal error : no program cdrom was found\n");
    cdrom_letter[0] = letter;
    path[0] = letter;
    if (access(path, 0))
        fatal_error(install_error);
}

// FUNCTION: MENU 0x417330
char *add_path(char *path, const char *file)
{
    char drive[4];
    char dir[256];
    char name[256];
    char extension[256];
    _splitpath(file, drive, dir, name, extension);
    _makepath(path, ini_default, ini_default, name, extension);
    trace("path=%s\n", path);
    FILE *f = fopen(path, "r");
    if (!f) {
        _makepath(path, cdrom_letter, cdrom_folder, name, extension);
        trace("failed goto path=%s\n", path);
        return path;
    }
    fclose(f);
    return path;
}
