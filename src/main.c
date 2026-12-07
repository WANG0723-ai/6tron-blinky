#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

static const struct gpio_dt_spec led =
    GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

static const struct gpio_dt_spec button =
    GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);

static struct  button_cb;
static struct k_timer my_timer;gpio_callback

static const int speeds[] = {1000, 500, 250, 125};
static int speed_index = 0;

// Timer callback
void timer_expiry(struct k_timer *timer_id)
{
    gpio_pin_toggle_dt(&led);
}

// Button callback
void button_pressed(const struct device *dev,
                    struct gpio_callback *cb,
                    uint32_t pins)
{
    speed_index = (speed_index + 1) % 4;

    k_timer_start(&my_timer,
                  K_NO_WAIT,
                  K_MSEC(speeds[speed_index]));
}

int main(void)
{
    gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    gpio_pin_configure_dt(&button, GPIO_INPUT);

    // Initialize and start timer
    k_timer_init(&my_timer, timer_expiry, NULL);

    k_timer_start(&my_timer,
                  K_NO_WAIT,
                  K_MSEC(speeds[speed_index]));

    // Configure button callback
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