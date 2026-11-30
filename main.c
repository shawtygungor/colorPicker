#include <systemd/sd-bus.h>

#include <errno.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#ifndef _cleanup_
#define _cleanup_(f) __attribute__((cleanup(f)))
#endif

#define DESTINATION "org.kde.KWin"
#define PATH        "/ColorPicker"
#define INTERFACE   "org.kde.kwin.ColorPicker"
#define MEMBER      "pick"

typedef struct {
	uint8_t alpha;
	uint8_t red;
	uint8_t green;
	uint8_t blue;

} RgbColor;

//static int parseByte(const char *s, uint8_t *out)
static RgbColor getRGB(uint32_t x)
{
	return(RgbColor){
	.alpha = (x >> 24) & 0xFF,
	.red = (x >> 16) & 0xFF,
	.green = (x >> 8) & 0xFF,
	.blue = x & 0xFF,
	};
}


static int log_error(int error, const char *message) {
	fprintf(stderr, "%s: %s\n", message, strerror(-error));
        return error;
}

int main(int argc, char **argv) {

	// clean this after they're used
	(void)argc;
	(void)argv;

	_cleanup_(sd_bus_flush_close_unrefp) sd_bus *bus = NULL;
	_cleanup_(sd_bus_error_free) sd_bus_error error = SD_BUS_ERROR_NULL;
	_cleanup_(sd_bus_message_unrefp) sd_bus_message *reply = NULL;
	
	int r;

	r = sd_bus_open_user(&bus);

	 if (r < 0)
		 return log_error(r, "Failed to acquire bus");

	 r = sd_bus_call_method(bus, DESTINATION, PATH, INTERFACE, MEMBER, &error, &reply,"");
	 if (r < 0)
		 return log_error(r, MEMBER " call failed");

	 uint32_t ans;
	 r = sd_bus_message_read(reply, "(u)", &ans);
	 if (r < 0)
		 return log_error(r, "Failed to read reply");
	

	 RgbColor c = getRGB(ans);

	 printf("Color : \x1b[48;2;%u;%u;%um%*s\x1b[0m\n", c.red, c.green, c.blue, 2, "");
	 printf("argb : %u, %u, %u, %u\n",c.alpha ,c.red, c.green, c.blue);
	 printf("Hex : #%02X%02X%02X\n", c.red, c.green, c.blue);

	 return 0;
}
