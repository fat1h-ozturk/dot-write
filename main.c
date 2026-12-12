// uygulumayı sade başlattığımızda /dev/input/eventX dosyalarını sıralasın
// uygulama + /dev/input/eventX yazdığımızda ise o cihazı alıp nokta tuşuna tıklanırken basılan tuşları ~/yakaladim.txt yi tuş bilgileriyle yaz
// uygulama ilk başta 5 saniye çalışsın, daha sonra işi becerebilmeye başladığında ctrl c ile kapanabilir olsun
// bu kadar


#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/limits.h>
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
				printf("/dev/input/%s\n", ent->d_name);
                // sprintf(path, "/dev/input/%s", ent->d_name);
                // int fd = open(path, O_RDONLY);
                // if (fd < 0) {
                //     continue;
                // }
                // // Get device name
                // char name[256];
                // if (ioctl(fd, EVIOCGNAME(sizeof(name)), name) < 0) { // if it gets error, it returns -1
                //     sprintf(name, "Unknown Device");
                //     close(fd);
                //     continue;
                // }
                //
                // // Check if device supports KEY_POTATO
                // unsigned long keybits[(KEY_MAX + 1) / (sizeof(unsigned long) * 8) + 1];
                // memset(keybits, 0, sizeof(keybits));
                // if (ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(keybits)), keybits) < 0) {
                //     close(fd);
                //     continue;
                // }
                // int kb_idx = KEY_POTATO / (sizeof(unsigned long) * 8);
                // int kb_bit = KEY_POTATO % (sizeof(unsigned long) * 8);
                // if (!(keybits[kb_idx] & (1UL << kb_bit))) {
                //     close(fd);
                //     continue;
                // }
                //
                // struct input_id id;
                // if (ioctl(fd, EVIOCGID, &id) < 0) {
                //     close(fd);
                //     continue;
                // }
                //
                // char phys[256] = "";
                // ioctl(fd, EVIOCGPHYS(sizeof(phys)), phys);
                //
                // printf("[ 0x%04x:0x%04x:%s ] %s: %s\n", id.vendor, id.product, phys,
                //        path, name);
                // close(fd);
            }
        }
        closedir(dir);
    }
}

typedef struct {
    int x;
    int y;
    int type;
    int code;
    int value;
    bool shift;
    bool mouse;
} Event;

// static Event ev;
// pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
// static int uinput_fd;

// static void do_event_fn(int type, int code, int value) {
//     struct input_event ev;
//     gettimeofday(&ev.time, NULL);
//     ev.type = type;
//     ev.code = code;
//     ev.value = value;
//     write(uinput_fd, &ev, sizeof(ev));
// }
//
// static void do_event(int type, int code, int value) {
// #ifdef DEBUG
//     printf("type:%d code:%d value:%d\n", type, code, value);
// #endif
//     do_event_fn(type, code, value);
//     do_event_fn(EV_SYN, SYN_REPORT, 0);
//     usleep(50);
// }

// static bool loop_enabled = false;
// static char text[512] = "";
//
// static void process_event(struct input_event e) {
//     if (e.type != EV_KEY || e.code != KEY_DOT) {
// 		return;
//     } 
// }

int main(int argc, char *argv[]){
	if(argv[1] == NULL){
		list_devices();
		return 0;
	}
	char *home = getenv("HOME");
	if(home == NULL){
		fprintf(stderr, "HOME tanimli degil!");
		return 0;
	}
	char yol[512];
	sprintf(yol, "%s/yahni.txt", home);
	FILE *yahni = fopen(yol, "a");

	struct input_event ev;
	ssize_t n;
	bool noktabasili = false;
	
	// process_event(struct input_event e)
	int fd = open(argv[1], O_RDONLY);
	if (fd < 0) {
        perror("Failed to open device");
        exit(1);
    }

	while(((n = read(fd, &ev, sizeof(ev))) == (sizeof(ev)))){
		if(ev.type != EV_KEY){
			continue;
		}
		if(ev.code == KEY_DOT){
			noktabasili = ev.value;
			continue;
		}
		if(!noktabasili || ev.value != 1){
			continue;
		}
		fprintf(yahni, "code=%u value=%d\n", ev.code, ev.value);
		fflush(yahni);
	}

	close(fd);
	
	fclose(yahni);
	
	return 0;
}
