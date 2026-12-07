#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

static const struct gpio_dt_spec led =
    GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

static const struct gpio_dt_spec button =
    GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);

static struct gpio_callback button_cb;

void button_pressed(const struct device *dev,
                    struct gpio_callback *cb,
                    uint32_t pins)
{
    int state = gpio_pin_get_dt(&button);

    if (state == 1) {
        gpio_pin_toggle_dt(&led);
    }
}

int main(void)
{
    gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    gpio_pin_configure_dt(&button, GPIO_INPUT);

    gpio_init_callback(&button_cb,
                       button_pressed,
                       BIT(button.pin));

    gpio_add_callback_dt(&button, &button_cb);

    gpio_pin_interrupt_configure_dt(
        &button, GPIO_INT_EDGE_TO_ACTIVE);

    while (1) {
        k_msleep(1000);
    }

    return 0;
}