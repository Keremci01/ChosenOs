#include <chosenos/vfs.h>
#include <chosenos/terminal.h>

static const char* cwd = "/";

static int streq(const char* a, const char* b) {
    while (*a && *b && *a == *b) { a++; b++; }
    return *a == 0 && *b == 0;
}

const char* vfs_pwd(void) {
    return cwd;
}

void vfs_ls(void) {
    if (streq(cwd, "/")) {
        terminal_write("boot  dev  etc  home  sys  usr\n");
        terminal_write("kernel.bin  README.txt\n");
        return;
    }
    if (streq(cwd, "/home")) {
        terminal_write("chosen  guest\n");
        return;
    }
    if (streq(cwd, "/dev")) {
        terminal_write("kbd  mouse  tty0  vga\n");
        return;
    }
    if (streq(cwd, "/sys")) {
        terminal_write("cpu  memory  interrupts\n");
        return;
    }
    terminal_write(".  ..\n");
}

int vfs_cd(const char* path) {
    if (streq(path, "/") || streq(path, "..")) { cwd = "/"; return 0; }
    if (streq(path, "home") || streq(path, "/home")) { cwd = "/home"; return 0; }
    if (streq(path, "dev") || streq(path, "/dev")) { cwd = "/dev"; return 0; }
    if (streq(path, "sys") || streq(path, "/sys")) { cwd = "/sys"; return 0; }
    return -1;
}
