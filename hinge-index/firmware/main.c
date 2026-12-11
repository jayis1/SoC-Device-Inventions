#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "sweep.h"
#include <stdio.h>

#define SDA_PIN 4
#define SCL_PIN 5
#define BUTTON_PIN 14
#define LED_PIN 15
#define AS5600_ADDR 0x36

static bool read_angle(uint16_t *value) {
    uint8_t reg = 0x0e, data[2];
    if (i2c_write_blocking(i2c0, AS5600_ADDR, &reg, 1, true) != 1) return false;
    if (i2c_read_blocking(i2c0, AS5600_ADDR, data, 2, false) != 2) return false;
    *value = ((uint16_t)(data[0] & 0x0f) << 8) | data[1];
    return true;
}
int main(void) {
    stdio_init_all();
    i2c_init(i2c0, 100000);
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C); gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN); gpio_pull_up(SCL_PIN);
    gpio_init(BUTTON_PIN); gpio_set_dir(BUTTON_PIN, GPIO_IN); gpio_pull_up(BUTTON_PIN);
    gpio_init(LED_PIN); gpio_set_dir(LED_PIN, GPIO_OUT);
    sweep_t sweep = {0}; bool running = false, previous_button = true;
    absolute_time_t started = get_absolute_time();
    while (true) {
        bool button = gpio_get(BUTTON_PIN);
        if (previous_button && !button) {
            sleep_ms(25);
            if (!gpio_get(BUTTON_PIN)) {
                running = !running;
                if (running) { sweep_start(&sweep); started = get_absolute_time(); puts("elapsed_ms,angle_deg,range_deg,event"); }
                else { sweep_stop(&sweep); printf("%lld,,,END\n", to_ms_since_boot(get_absolute_time()) - to_ms_since_boot(started)); }
            }
            while (!gpio_get(BUTTON_PIN)) sleep_ms(5);
        }
        previous_button = button;
        gpio_put(LED_PIN, running);
        if (running) {
            uint16_t raw; int32_t angle;
            if (!read_angle(&raw)) { puts("0,,,I2C_ERROR"); sweep_stop(&sweep); running = false; }
            else if (sweep_push(&sweep, raw, &angle)) {
                int32_t span = sweep.maximum - sweep.minimum;
                int64_t ms = to_ms_since_boot(get_absolute_time()) - to_ms_since_boot(started);
                printf("%lld,%ld.%ld,%ld.%ld,SAMPLE\n", ms, (long)(angle / 10), labs(angle % 10), (long)(span / 10), labs(span % 10));
            }
            sleep_ms(20);
        } else sleep_ms(10);
    }
}
