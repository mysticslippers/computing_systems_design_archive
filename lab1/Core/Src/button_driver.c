#include "button_driver.h"
#include "gpio_driver.h"

#define BUTTON_DEBOUNCE_MS 30U

void init_button(void){
    GpioConfig config = {
        .mode = GPIO_DRIVER_MODE_INPUT,
        .output_type = GPIO_DRIVER_PUSH_PULL,
        .pull = GPIO_DRIVER_PULL_NONE,
        .speed = GPIO_DRIVER_SPEED_LOW,
        .alternate = 0U,
        .output_high = false
    };

    gpio_init(GPIOC, 15U, &config);
}

bool is_button_pressed(uint32_t now){
    static bool is_previous_state_pressed = false;
    static bool is_filtered_state_pressed = false;
    static uint32_t previous_state_changed_at = 0U;

    bool raw_pressed = !gpio_read_pin(GPIOC, 15U);

    if (raw_pressed != is_previous_state_pressed){
        is_previous_state_pressed = raw_pressed;
        previous_state_changed_at = now;
    }

    if ((uint32_t)(now - previous_state_changed_at) >= BUTTON_DEBOUNCE_MS){
        is_filtered_state_pressed = raw_pressed;
    }

    return is_filtered_state_pressed;
}
