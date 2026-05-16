#include <chosenos/types.h>

void terminal_write(const char* s);
void terminal_putchar(char c);
void terminal_clear(void);
void pci_scan(void);
void e1000_info(void);

#define MAX_NODES 64
#define NAME_LEN 24
#define DATA_LEN 256

typedef struct {
    int used;
    int is_dir;
    int parent;
    char name[NAME_LEN];
    char data[DATA_LEN];
} node_t;

static node_t nodes[MAX_NODES];
static int cwd = 0;

static char line[128];
static char clipboard[128];
static int len = 0;
static int use_tr = 0;

static inline u8 inb(u16 port) {
    u8 ret;
    __asm__ volatile("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static const char keymap_us[128] = {
    0,27,'1','2','3','4','5','6','7','8','9','0','-','=', '\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    0,'a','s','d','f','g','h','j','k','l',';','\'','`',
    0,'\\','z','x','c','v','b','n','m',',','.','/',
    0,'*',0,' '
};

static const char keymap_tr[128] = {
    0,27,'1','2','3','4','5','6','7','8','9','0','*','-', '\b',
    '\t','q','w','e','r','t','y','u','i','o','p','g','u','\n',
    0,'a','s','d','f','g','h','j','k','l','s','i','`',
    0,'\\','z','x','c','v','b','n','m','o','c','.',
    0,'*',0,' '
};

static int streq(const char* a, const char* b) {
    while (*a && *b && *a == *b) {
        a++;
        b++;
    }

    return *a == 0 && *b == 0;
}

static int starts(const char* s, const char* p) {
    while (*p) {
        if (*s++ != *p++) return 0;
    }

    return 1;
}

static void copy_limit(char* dst, const char* src, int max) {
    int i = 0;

    while (src[i] && i < max - 1) {
        dst[i] = src[i];
        i++;
    }

    dst[i] = 0;
}

static int find_child(int parent, const char* name) {
    for (int i = 0; i < MAX_NODES; i++) {
        if (nodes[i].used && nodes[i].parent == parent && streq(nodes[i].name, name)) {
            return i;
        }
    }

    return -1;
}

static int alloc_node(void) {
    for (int i = 1; i < MAX_NODES; i++) {
        if (!nodes[i].used) return i;
    }

    return -1;
}

static void fs_init(void) {
    nodes[0].used = 1;
    nodes[0].is_dir = 1;
    nodes[0].parent = 0;
    copy_limit(nodes[0].name, "/", NAME_LEN);

    int desktop = alloc_node();
    nodes[desktop].used = 1;
    nodes[desktop].is_dir = 1;
    nodes[desktop].parent = 0;
    copy_limit(nodes[desktop].name, "desktop", NAME_LEN);

    int users = alloc_node();
    nodes[users].used = 1;
    nodes[users].is_dir = 1;
    nodes[users].parent = 0;
    copy_limit(nodes[users].name, "users", NAME_LEN);

    int system = alloc_node();
    nodes[system].used = 1;
    nodes[system].is_dir = 1;
    nodes[system].parent = 0;
    copy_limit(nodes[system].name, "system", NAME_LEN);

    int readme = alloc_node();
    nodes[readme].used = 1;
    nodes[readme].is_dir = 0;
    nodes[readme].parent = 0;
    copy_limit(nodes[readme].name, "readme.txt", NAME_LEN);
    copy_limit(nodes[readme].data, "Welcome to ChosenOS.", DATA_LEN);
}

static void print_path(int id) {
    if (id == 0) {
        terminal_write("/");
        return;
    }

    if (nodes[id].parent != 0) {
        print_path(nodes[id].parent);
    }

    terminal_write(nodes[id].name);
    terminal_write("/");
}

static void prompt(void) {
    terminal_write("chosen:");
    print_path(cwd);
    terminal_write("$ ");
}

static void cmd_ls(void) {
    int found = 0;

    for (int i = 0; i < MAX_NODES; i++) {
        if (nodes[i].used && nodes[i].parent == cwd && i != cwd) {
            terminal_write(nodes[i].name);
            if (nodes[i].is_dir) terminal_write("/");
            terminal_write("  ");
            found = 1;
        }
    }

    if (found) terminal_write("\n");
}

static void cmd_cd(const char* name) {
    if (streq(name, "/")) {
        cwd = 0;
        return;
    }

    if (streq(name, "..")) {
        cwd = nodes[cwd].parent;
        return;
    }

    if (streq(name, "~")) {
        int id = find_child(0, "users");
        if (id >= 0) cwd = id;
        return;
    }

    int id = find_child(cwd, name);

    if (id < 0 || !nodes[id].is_dir) {
        terminal_write("cd: no such directory\n");
        return;
    }

    cwd = id;
}

static void cmd_mkdir(const char* name) {
    if (name[0] == 0) {
        terminal_write("mkdir: missing operand\n");
        return;
    }

    if (find_child(cwd, name) >= 0) {
        terminal_write("mkdir: already exists\n");
        return;
    }

    int id = alloc_node();

    if (id < 0) {
        terminal_write("mkdir: no space left\n");
        return;
    }

    nodes[id].used = 1;
    nodes[id].is_dir = 1;
    nodes[id].parent = cwd;
    copy_limit(nodes[id].name, name, NAME_LEN);
}

static void cmd_touch(const char* name) {
    if (name[0] == 0) {
        terminal_write("touch: missing operand\n");
        return;
    }

    if (find_child(cwd, name) >= 0) return;

    int id = alloc_node();

    if (id < 0) {
        terminal_write("touch: no space left\n");
        return;
    }

    nodes[id].used = 1;
    nodes[id].is_dir = 0;
    nodes[id].parent = cwd;
    copy_limit(nodes[id].name, name, NAME_LEN);
    nodes[id].data[0] = 0;
}

static void cmd_cat(const char* name) {
    int id = find_child(cwd, name);

    if (id < 0 || nodes[id].is_dir) {
        terminal_write("cat: no such file\n");
        return;
    }

    terminal_write(nodes[id].data);
    terminal_write("\n");
}

static void cmd_write(const char* args) {
    char file[NAME_LEN];
    int i = 0;

    while (args[i] && args[i] != ' ' && i < NAME_LEN - 1) {
        file[i] = args[i];
        i++;
    }

    file[i] = 0;

    while (args[i] == ' ') i++;

    if (file[0] == 0) {
        terminal_write("write: missing file\n");
        return;
    }

    int id = find_child(cwd, file);

    if (id < 0 || nodes[id].is_dir) {
        terminal_write("write: no such file\n");
        return;
    }

    copy_limit(nodes[id].data, args + i, DATA_LEN);
}

static void cmd_rm(const char* name) {
    int id = find_child(cwd, name);

    if (id < 0) {
        terminal_write("rm: no such file\n");
        return;
    }

    if (nodes[id].is_dir) {
        for (int i = 0; i < MAX_NODES; i++) {
            if (nodes[i].used && nodes[i].parent == id) {
                terminal_write("rm: directory not empty\n");
                return;
            }
        }
    }

    nodes[id].used = 0;
}

static void erase_line(void) {
    while (len > 0) {
        len--;
        terminal_putchar('\b');
    }

    line[0] = 0;
}

static void run_command(const char* cmd) {
    if (streq(cmd, "")) return;

    if (streq(cmd, "help")) {
        terminal_write("commands: help clear clean ls pwd cd mkdir touch cat write rm keymap net scan net info uname mem\n");
        return;
    }

    if (streq(cmd, "clear") || streq(cmd, "clean")) {
        terminal_clear();
        return;
    }

    if (streq(cmd, "ls")) {
        cmd_ls();
        return;
    }

    if (streq(cmd, "pwd")) {
        print_path(cwd);
        terminal_write("\n");
        return;
    }

    if (streq(cmd, "mkdir")) {
        terminal_write("mkdir: missing operand\n");
        return;
    }

    if (streq(cmd, "cd")) {
        terminal_write("cd: missing operand\n");
        return;
    }

    if (starts(cmd, "cd ")) {
        cmd_cd(cmd + 3);
        return;
    }

    if (starts(cmd, "mkdir ")) {
        cmd_mkdir(cmd + 6);
        return;
    }

    if (starts(cmd, "touch ")) {
        cmd_touch(cmd + 6);
        return;
    }

    if (starts(cmd, "cat ")) {
        cmd_cat(cmd + 4);
        return;
    }

    if (starts(cmd, "write ")) {
        cmd_write(cmd + 6);
        return;
    }

    if (starts(cmd, "rm ")) {
        cmd_rm(cmd + 3);
        return;
    }

    if (streq(cmd, "keymap tr")) {
        use_tr = 1;
        terminal_write("keymap: tr\n");
        return;
    }

    if (streq(cmd, "keymap us")) {
        use_tr = 0;
        terminal_write("keymap: us\n");
        return;
    }

    if (streq(cmd, "keymap")) {
        terminal_write(use_tr ? "keymap: tr\n" : "keymap: us\n");
        return;
    }

    if (streq(cmd, "net scan")) {
        pci_scan();
        return;
    }

    if (streq(cmd, "net info")) {
        e1000_info();
        return;
    }

    if (streq(cmd, "uname")) {
        terminal_write("ChosenOS i386\n");
        return;
    }

    if (streq(cmd, "mem")) {
        terminal_write("memory: 512 MiB\n");
        return;
    }

    terminal_write("command not found\n");
}

static void input_char(char c) {
    if (c == '\n') {
        terminal_write("\n");
        line[len] = 0;
        run_command(line);
        len = 0;
        prompt();
        return;
    }

    if (c == '\b') {
        if (len > 0) {
            len--;
            line[len] = 0;
            terminal_putchar('\b');
        }

        return;
    }

    if (len < 127) {
        line[len++] = c;
        line[len] = 0;
        terminal_putchar(c);
    }
}

void shell_init(void) {
    fs_init();

    terminal_write("ChosenOS ready\n\n");
    prompt();

    int ctrl = 0;

    for (;;) {
        if (inb(0x64) & 1) {
            u8 status = inb(0x64);
            if (status & 0x20) continue;

            u8 scancode = inb(0x60);

            if (scancode == 0x1D) {
                ctrl = 1;
                continue;
            }

            if (scancode == 0x9D) {
                ctrl = 0;
                continue;
            }

            if (scancode < 128) {
                char c = use_tr ? keymap_tr[scancode] : keymap_us[scancode];

                if (ctrl && c == 'a') {
                    copy_limit(clipboard, line, 128);
                    continue;
                }

                if (ctrl && c == 'c') {
                    copy_limit(clipboard, line, 128);
                    continue;
                }

                if (ctrl && c == 'x') {
                    copy_limit(clipboard, line, 128);
                    erase_line();
                    continue;
                }

                if (ctrl && c == 'v') {
                    int i = 0;

                    while (clipboard[i] && len < 127) {
                        line[len++] = clipboard[i];
                        line[len] = 0;
                        terminal_putchar(clipboard[i]);
                        i++;
                    }

                    continue;
                }

                if (c) input_char(c);
            }
        }
    }
}