#include <gpio_driver.h>
#include <stddef.h>

static bool gpio_enable_clock(GPIO_TypeDef *port){
    uint32_t clock_mask;

    if      (port == GPIOA) clock_mask = RCC_AHB1ENR_GPIOAEN;
    else if (port == GPIOB) clock_mask = RCC_AHB1ENR_GPIOBEN;
    else if (port == GPIOC) clock_mask = RCC_AHB1ENR_GPIOCEN;
    else if (port == GPIOD) clock_mask = RCC_AHB1ENR_GPIODEN;
    else if (port == GPIOE) clock_mask = RCC_AHB1ENR_GPIOEEN;
    else if (port == GPIOF) clock_mask = RCC_AHB1ENR_GPIOFEN;
    else if (port == GPIOG) clock_mask = RCC_AHB1ENR_GPIOGEN;
    else if (port == GPIOH) clock_mask = RCC_AHB1ENR_GPIOHEN;
    else if (port == GPIOI) clock_mask = RCC_AHB1ENR_GPIOIEN;
    else if (port == GPIOJ) clock_mask = RCC_AHB1ENR_GPIOJEN;
    else if (port == GPIOK) clock_mask = RCC_AHB1ENR_GPIOKEN;
    else return false;

    RCC->AHB1ENR |= clock_mask;

    (void)RCC->AHB1ENR;

    return true;
}

void gpio_write_port(GPIO_TypeDef *port, uint16_t mask, uint16_t values){
    if (port == NULL){
        return;
    }

    uint32_t set_bits = (uint32_t)mask & (uint32_t)values;
    uint32_t reset_bits = (uint32_t)mask & ~(uint32_t)values;

    port->BSRR = set_bits | (reset_bits << 16U);
}

void gpio_write_pin(GPIO_TypeDef *port, uint8_t pin_number, bool high){
    if (pin_number > 15U){
        return;
    }

    uint16_t mask = (uint16_t)(1U << pin_number);

    gpio_write_port(port, mask, high ? mask : 0U);
}

uint16_t gpio_read_port(GPIO_TypeDef *port, uint16_t mask){
    if (port == NULL){
        return 0U;
    }

    return (uint16_t)(port->IDR & (uint32_t)mask);
}

bool gpio_read_pin(GPIO_TypeDef *port, uint8_t pin_number){
    if (pin_number > 15U){
        return false;
    }

    uint16_t mask = (uint16_t)(1U << pin_number);

    return gpio_read_port(port, mask) != 0U;
}

void gpio_init(GPIO_TypeDef *port, uint8_t pin_number, const GpioConfig *config){
    if (config == NULL || pin_number > 15U){
        return;
    }

    if ((uint32_t)config->mode > 3U || (uint32_t)config->output_type > 1U || (uint32_t)config->pull > 2U ||
        (uint32_t)config->speed > 3U || config->alternate > 15U){
        return;
    }

    if (!gpio_enable_clock(port)){
        return;
    }

    uint32_t pin_mask = 1U << pin_number;

    uint32_t shift = (uint32_t)pin_number * 2U;
    uint32_t field_mask = 3U << shift;

    uint32_t af_index = (uint32_t)pin_number / 8U;
    uint32_t af_shift = ((uint32_t)pin_number % 8U) * 4U;
    uint32_t af_mask = 15U << af_shift;

    uint32_t old_mode = (port->MODER >> shift) & 3U;
    uint32_t old_type = (port->OTYPER >> pin_number) & 1U;
    uint32_t old_af = (port->AFR[af_index] >> af_shift) & 15U;

    bool disconnect_output = (old_mode == GPIO_DRIVER_MODE_OUTPUT && (config->mode != GPIO_DRIVER_MODE_OUTPUT || old_type != (uint32_t)config->output_type)) ||
        (old_mode == GPIO_DRIVER_MODE_ALTERNATE && (config->mode != GPIO_DRIVER_MODE_ALTERNATE ||
          old_type != (uint32_t)config->output_type || old_af != config->alternate));

    if (disconnect_output){
        port->MODER &= ~field_mask;
    }

    port->OTYPER =
        (port->OTYPER & ~pin_mask) |
        ((uint32_t)config->output_type << pin_number);

    port->OSPEEDR =
        (port->OSPEEDR & ~field_mask) |
        ((uint32_t)config->speed << shift);

    port->PUPDR =
        (port->PUPDR & ~field_mask) |
        ((uint32_t)config->pull << shift);

    port->AFR[af_index] =
        (port->AFR[af_index] & ~af_mask) |
        ((uint32_t)config->alternate << af_shift);

    gpio_write_pin(port, pin_number, config->output_high);

    port->MODER =
        (port->MODER & ~field_mask) |
        ((uint32_t)config->mode << shift);
}

void gpio_get_config(GPIO_TypeDef *port, uint8_t pin_number, GpioConfig *config){
    if (config == NULL || pin_number > 15U){
        return;
    }

    if (!gpio_enable_clock(port)){
        return;
    }

    uint32_t shift = (uint32_t)pin_number * 2U;
    uint32_t af_index = (uint32_t)pin_number / 8U;
    uint32_t af_shift = ((uint32_t)pin_number % 8U) * 4U;

    config->mode =
        (GpioMode)((port->MODER >> shift) & 3U);

    config->output_type =
        (GpioOutputType)((port->OTYPER >> pin_number) & 1U);

    config->pull =
        (GpioPull)((port->PUPDR >> shift) & 3U);

    config->speed =
        (GpioSpeed)((port->OSPEEDR >> shift) & 3U);

    config->alternate =
        (uint8_t)((port->AFR[af_index] >> af_shift) & 15U);

    config->output_high =
        (port->ODR & (1U << pin_number)) != 0U;
}
