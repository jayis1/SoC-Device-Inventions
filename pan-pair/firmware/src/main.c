#include "pan_pair.h"
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include <stdio.h>

#define SPI_PORT spi0
#define SCK_PIN 18
#define MISO_PIN 16
#define CS_A_PIN 17
#define CS_B_PIN 15
#define SAMPLE_MS 250

static pan_reading_t read_converter(uint cs_pin) {
    uint8_t rx[4] = {0};
    gpio_put(cs_pin, 0);
    sleep_us(1);
    spi_read_blocking(SPI_PORT, 0, rx, sizeof(rx));
    gpio_put(cs_pin, 1);
    uint32_t word = ((uint32_t)rx[0] << 24) | ((uint32_t)rx[1] << 16) |
                    ((uint32_t)rx[2] << 8) | rx[3];
    return pan_pair_decode(word);
}

int main(void) {
    stdio_init_all();
    spi_init(SPI_PORT, 1000000);
    spi_set_format(SPI_PORT, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    gpio_set_function(SCK_PIN, GPIO_FUNC_SPI);
    gpio_set_function(MISO_PIN, GPIO_FUNC_SPI);
    gpio_init(CS_A_PIN); gpio_set_dir(CS_A_PIN, GPIO_OUT); gpio_put(CS_A_PIN, 1);
    gpio_init(CS_B_PIN); gpio_set_dir(CS_B_PIN, GPIO_OUT); gpio_put(CS_B_PIN, 1);
    sleep_ms(1500); /* allow USB CDC host to enumerate */
    printf("ms,probe_a_c,probe_b_c,fault_a,fault_b\n");
    absolute_time_t next = get_absolute_time();
    for (;;) {
        pan_reading_t a = read_converter(CS_A_PIN);
        pan_reading_t b = read_converter(CS_B_PIN);
        char row[96];
        pan_pair_format(row, to_ms_since_boot(get_absolute_time()), a, b);
        fputs(row, stdout);
        fflush(stdout);
        next = delayed_by_ms(next, SAMPLE_MS);
        sleep_until(next);
    }
}
