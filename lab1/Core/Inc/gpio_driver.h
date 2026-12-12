#ifndef GPIO_DRIVER_H
#define GPIO_DRIVER_H

#include "stm32f4xx.h"
#include <stdbool.h>

typedef enum {
    GPIO_DRIVER_MODE_INPUT     = 0U,
    GPIO_DRIVER_MODE_OUTPUT    = 1U,
    GPIO_DRIVER_MODE_ALTERNATE = 2U,
    GPIO_DRIVER_MODE_ANALOG    = 3U
} GpioMode;

typedef enum {
    GPIO_DRIVER_PUSH_PULL  = 0U,
    GPIO_DRIVER_OPEN_DRAIN = 1U
} GpioOutputType;

typedef enum {
    GPIO_DRIVER_PULL_NONE = 0U,
    GPIO_DRIVER_PULL_UP   = 1U,
    GPIO_DRIVER_PULL_DOWN = 2U
} GpioPull;

typedef enum {
    GPIO_DRIVER_SPEED_LOW       = 0U,
    GPIO_DRIVER_SPEED_MEDIUM    = 1U,
    GPIO_DRIVER_SPEED_HIGH      = 2U,
    GPIO_DRIVER_SPEED_VERY_HIGH = 3U
} GpioSpeed;

typedef struct {
    GpioMode mode;
    GpioOutputType output_type;
    GpioPull pull;
    GpioSpeed speed;
    uint8_t alternate;
    bool output_high;
} GpioConfig;

void gpio_init(GPIO_TypeDef *port, uint8_t pin_number, const GpioConfig *config);
void gpio_get_config(GPIO_TypeDef *port, uint8_t pin_number, GpioConfig *config);

bool gpio_read_pin(GPIO_TypeDef *port, uint8_t pin_number);
void gpio_write_pin(GPIO_TypeDef *port, uint8_t pin_number, bool high);

uint16_t gpio_read_port(GPIO_TypeDef *port, uint16_t mask);
void gpio_write_port(GPIO_TypeDef *port, uint16_t mask, uint16_t values);

#endif /* GPIO_DRIVER_H */
