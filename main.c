#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <linux/input.h>
#include <linux/uinput.h>

#ifndef PATH_MAX
#define PATH_MAX 1024
#endif

#ifndef KEY_POTATO
#define KEY_POTATO KEY_RIGHTCTRL
#endif

#ifndef TOGGLE
#define TOGGLE false
#endif

static void list_devices(){
	DIR *dir;
	struct dirent *ent;
    char path[1024];
    printf("Searching for input devices:\n");
    if ((dir = opendir("/dev/input/")) != NULL) {
        while ((ent = readdir(dir)) != NULL) {
            if (strncmp(ent->d_name, "event", 5) == 0) { // does it start with event?
                sprintf(path, "/dev/input/%s", ent->d_name);
                int fd = open(path, O_RDONLY);
                if (fd < 0) {
                    continue;
                }
                // Get device name
                char name[256];
                if (ioctl(fd, EVIOCGNAME(sizeof(name)), name) < 0) { // if it gets error, it returns -1
                    sprintf(name, "Unknown Device");
                    close(fd);
                    continue;
                }

                // Check if device supports KEY_POTATO
                unsigned long keybits[(KEY_MAX + 1) / (sizeof(unsigned long) * 8) + 1];
                memset(keybits, 0, sizeof(keybits));
                if (ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(keybits)), keybits) < 0) {
                    close(fd);
                    continue;
                }
                int kb_idx = KEY_POTATO / (sizeof(unsigned long) * 8);
                int kb_bit = KEY_POTATO % (sizeof(unsigned long) * 8);
                if (!(keybits[kb_idx] & (1UL << kb_bit))) {
                    close(fd);
                    continue;
                }

                struct input_id id;
                if (ioctl(fd, EVIOCGID, &id) < 0) {
                    close(fd);
                    continue;
                }

                char phys[256] = "";
                ioctl(fd, EVIOCGPHYS(sizeof(phys)), phys);

                printf("[ 0x%04x:0x%04x:%s ] %s: %s\n", id.vendor, id.product, phys,
                       path, name);
                close(fd);
            }
        }
        closedir(dir);
    }
}
