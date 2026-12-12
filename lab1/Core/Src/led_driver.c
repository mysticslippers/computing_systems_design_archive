#include "led_driver.h"
#include "gpio_driver.h"

static void set_bicolor_pin(uint8_t pin, bool is_set){
	if(is_set){
		uint16_t mask = (uint16_t)((1U << 14U) | (1U << 15U));

		uint16_t values = (uint16_t)(1U << pin);

		gpio_write_port(GPIOD, mask, values);
	} else {
		gpio_write_pin(GPIOD, pin, false);
	}
}

void init_leds(void){
	GpioConfig config = {
	        .mode = GPIO_DRIVER_MODE_OUTPUT,
	        .output_type = GPIO_DRIVER_PUSH_PULL,
	        .pull = GPIO_DRIVER_PULL_NONE,
	        .speed = GPIO_DRIVER_SPEED_LOW,
	        .alternate = 0U,
	        .output_high = false
	    };

	    gpio_init(GPIOD, 13U, &config);
	    gpio_init(GPIOD, 14U, &config);
	    gpio_init(GPIOD, 15U, &config);
}

void set_green_color(bool is_set){
	gpio_write_pin(GPIOD, 13U, is_set);
}

void set_yellow_color(bool is_set){
	set_bicolor_pin(14U, is_set);
}

void set_red_color(bool is_set){
	set_bicolor_pin(15U, is_set);
}
