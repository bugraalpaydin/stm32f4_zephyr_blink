#include "zephyr/device.h"
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

/* LEDs device binding */
#define LED0_NODE DT_ALIAS(led0)
#define LED1_NODE DT_ALIAS(led1)
#define LED2_NODE DT_ALIAS(led2)
#define LED3_NODE DT_ALIAS(led3)

static const struct gpio_dt_spec led0 = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static const struct gpio_dt_spec led1 = GPIO_DT_SPEC_GET(LED1_NODE, gpios);
static const struct gpio_dt_spec led2 = GPIO_DT_SPEC_GET(LED2_NODE, gpios);
static const struct gpio_dt_spec led3 = GPIO_DT_SPEC_GET(LED3_NODE, gpios);

/* stack size for threads */
#define STACK_SIZE 512 

/* thread priorities */
#define PRIORITY 5 

/* Define a toplevel kernel stack memory region */
K_THREAD_STACK_DEFINE(thread1_stack, STACK_SIZE);
K_THREAD_STACK_DEFINE(thread2_stack, STACK_SIZE);

/*
 * Thread Structure, for thread api 
 */
struct k_thread thread1_data;
struct k_thread thread2_data;

/* thread functions section */
void led_pair1_thread(void *p1, void *p2, void *p3)
{
    for (;;) {
        gpio_pin_toggle_dt(&led0);
        gpio_pin_toggle_dt(&led1);
        k_msleep(300);
    }
}

void led_pair2_thread(void *p1, void *p2, void *p3)
{
    for (;;) {
        gpio_pin_toggle_dt(&led2);
        gpio_pin_toggle_dt(&led3);
        k_msleep(700);
    }
}

int main(void) {
    const struct gpio_dt_spec *leds[] = {&led0, &led1, &led2, &led3};
    for (int i = 0; i < 4; i++) {
        if (!device_is_ready(leds[i]->port)) {
            return 0;
        }
        gpio_pin_configure_dt(leds[i], GPIO_OUTPUT_INACTIVE);
    }
    /* create thread 1 and 2 */
    k_thread_create(&thread1_data, thread1_stack, STACK_SIZE,
                    led_pair1_thread, NULL, NULL, NULL,
                    PRIORITY, 0, K_NO_WAIT);

    k_thread_create(&thread2_data, thread2_stack, STACK_SIZE,
                    led_pair2_thread, NULL, NULL, NULL,
                    PRIORITY, 0, K_NO_WAIT);
}
