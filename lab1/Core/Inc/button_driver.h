#ifndef INC_BUTTON_DRIVER_H_
#define INC_BUTTON_DRIVER_H_

#include <stdbool.h>
#include <stdint.h>

void init_button(void);
bool is_button_pressed(uint32_t now);

#endif /* INC_BUTTON_DRIVER_H_ */
