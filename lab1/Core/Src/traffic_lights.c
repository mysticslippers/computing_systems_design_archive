#include "traffic_lights.h"
#include "button_driver.h"
#include "led_driver.h"
#include "stm32f4xx_hal.h"

#define RED_NORMAL_MS         12000U
#define RED_SHORT_MS           3000U
#define GREEN_MS               3000U
#define GREEN_BLINK_MS         3000U
#define YELLOW_MS              1000U
#define BLINK_HALF_PERIOD_MS    500U

typedef enum{
    STATE_RED,
    STATE_GREEN,
    STATE_GREEN_BLINK,
    STATE_YELLOW
} TrafficState;

void run_traffic_lights(void){
    static TrafficState current_state = STATE_RED;
    static uint32_t current_state_started = 0U;
    static uint32_t planned_red_duration = RED_NORMAL_MS;

    static bool is_first_run = true;
    static bool was_filtered_button_pressed = false;
    static bool should_shorten_next_red = false;

    uint32_t now = HAL_GetTick();

    if (is_first_run){
        current_state_started = now;
        is_first_run = false;
    }

    uint32_t elapsed = (uint32_t)(now - current_state_started);
    bool button_pressed = is_button_pressed(now);

    if (button_pressed && !was_filtered_button_pressed){
        if (current_state == STATE_RED){
            if (elapsed < planned_red_duration && planned_red_duration - elapsed > RED_SHORT_MS){
                planned_red_duration = elapsed + RED_SHORT_MS;
            }
        } else if (current_state == STATE_GREEN_BLINK || current_state == STATE_YELLOW){
            should_shorten_next_red = true;
        }
    }

    was_filtered_button_pressed = button_pressed;

    uint32_t duration = RED_NORMAL_MS;
    TrafficState next_state = STATE_GREEN;

    switch (current_state){
        case STATE_RED:
            duration = planned_red_duration;
            next_state = STATE_GREEN;
            break;

        case STATE_GREEN:
            duration = GREEN_MS;
            next_state = STATE_GREEN_BLINK;
            break;

        case STATE_GREEN_BLINK:
            duration = GREEN_BLINK_MS;
            next_state = STATE_YELLOW;
            break;

        case STATE_YELLOW:
            duration = YELLOW_MS;
            next_state = STATE_RED;
            break;
    }

    if (elapsed >= duration){
        current_state = next_state;
        current_state_started = now;

        if (current_state == STATE_RED){
            planned_red_duration = should_shorten_next_red ? RED_SHORT_MS : RED_NORMAL_MS;

            should_shorten_next_red = false;
        }
    }

    elapsed = (uint32_t)(now - current_state_started);

    bool green_enabled = (current_state == STATE_GREEN);

    if (current_state == STATE_GREEN_BLINK){
        green_enabled = ((elapsed / BLINK_HALF_PERIOD_MS) % 2U) == 0U;
    }

    set_green_color(green_enabled);
    set_red_color(current_state == STATE_RED);
    set_yellow_color(current_state == STATE_YELLOW);
}
