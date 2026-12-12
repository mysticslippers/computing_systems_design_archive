#ifndef INC_LED_DRIVER_H_
#define INC_LED_DRIVER_H_

#include <stdbool.h>

void init_leds(void);

void set_green_color(bool is_set);
void set_yellow_color(bool is_set);
void set_red_color(bool is_set);

#endif /* INC_LED_DRIVER_H_ */
