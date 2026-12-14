#include <Bela.h>
#include <libraries/BelaLibpd/BelaLibpd.h>

// My additions to for bela to read the device in the USB A (the foot pedal)
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>

volatile int gPedalValue = -1;               // -1 means no new event
const char* kPedalDevice = "/dev/input/event0";   // change to your pedal's event number

void pedalLoop(void*)
{
    int fd = open(kPedalDevice, O_RDONLY | O_NONBLOCK);
    if(fd < 0) { fprintf(stderr, "Cannot open %s\n", kPedalDevice); return; }
    struct input_event ev;
    while(!Bela_stopRequested()) {
        ssize_t n = read(fd, &ev, sizeof(ev));
        if(n == (ssize_t)sizeof(ev)) {
            if(ev.type == EV_KEY && ev.value != 2)   // 1 = down, 0 = up, 2 = repeat (ignored)
                gPedalValue = ev.value;
        } else {
            usleep(2000);
        }
    }
    close(fd);
}

void Bela_userSettings(BelaInitSettings *settings)
{
	settings->uniformSampleRate = 1;
	settings->interleave = 0;
	settings->analogOutputsPersist = 0;
}

bool setup(BelaContext *context, void *userData)
{
	Bela_runAuxiliaryTask(pedalLoop);
	return BelaLibpd_setup(context, userData, {});
}

void render(BelaContext *context, void *userData)
{
	int v = gPedalValue;
    if(v >= 0) {
        libpd_float("pedal", v);
        gPedalValue = -1;
    }
	BelaLibpd_render(context, userData);
}

void cleanup(BelaContext *context, void *userData)
{
	BelaLibpd_cleanup(context, userData);
}
