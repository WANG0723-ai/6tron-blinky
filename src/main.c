#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

static const struct gpio_dt_spec led =
    GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

static const struct gpio_dt_spec button =
    GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);

int main(void)
{
    gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    gpio_pin_configure_dt(&button, GPIO_INPUT);

    while (1) {
        int state = gpio_pin_get_dt(&button);

        if (state == 1) {
            gpio_pin_set_dt(&led, 1);
        } else if (state == 0) {
            gpio_pin_set_dt(&led, 0);
        }

        k_msleep(10);
    }

    return 0;
}