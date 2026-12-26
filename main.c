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

static void list_devices(){
	DIR *dir;
	struct dirent *ent;
    char path[PATH_MAX];
    printf("Searching for input devices:\n");
    if ((dir = opendir("/dev/input/")) != NULL) {
        while ((ent = readdir(dir)) != NULL) {
            if (strncmp(ent->d_name, "event", 5) == 0) { // does it start with event?

				sprintf(path, "/dev/input/%s", ent->d_name);
                int fd = open(path, O_RDONLY);
                if (fd < 0) {
                    continue;
                }

				struct input_id id;
                if (ioctl(fd, EVIOCGID, &id) < 0) {
                    close(fd);
                    continue;
                }

                char phys[256] = "";
                ioctl(fd, EVIOCGPHYS(sizeof(phys)), phys);

                printf("[ 0x%04x:0x%04x ] %s: %s\n", id.vendor, id.product, phys,
                       path);
                close(fd);
            }
        }
        closedir(dir);
    }
}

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

	char yol[PATH_MAX];
	sprintf(yol, "%s/yahni.txt", home);
	FILE *yahni = fopen(yol, "w");

	struct input_event ev;
	ssize_t n;
	bool noktabasili = false;
	
	int fd = open(argv[1], O_RDONLY);
	if (fd < 0) {
		fprintf(stderr, "Failed to open device: %s\n", strerror(errno));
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
		if(!noktabasili || !(ev.value > 0)){
			continue;
		}
		fprintf(yahni, "code=%u value=%d\n", ev.code, ev.value);
		fflush(yahni);
	}

	close(fd);
	
	fclose(yahni);
	
	return 0;
}
