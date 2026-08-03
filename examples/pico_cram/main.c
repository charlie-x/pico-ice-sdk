/*
 * MIT License
 *
 * Copyright (c) 2023 tinyVision.ai
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/stdio.h"
#include "boards/pico_ice.h"
#include "ice_cram.h"
#include "ice_fpga.h"
#include "ice_led.h"
#include "ice_spi.h"
#include "rgb_blink.h"

int main(void) {
    stdio_init_all();
    ice_led_init();

    printf("pico-ice CRAM test - badge baseline\n");
    printf("starting fpga...\n");
    ice_fpga_start();
    printf("fpga start returned\n");

    printf("opening cram...\n");
    ice_cram_open();
    printf("cram open done\n");

    printf("writing bitstream (%zu bytes)...\n", sizeof(rgb_blink));
    ice_cram_write(rgb_blink, sizeof(rgb_blink));
    printf("bitstream write done\n");

    printf("closing cram...\n");
    bool ok = ice_cram_close();
    printf("cram close done. CDONE=%s\n", ok ? "HIGH (success)" : "LOW (failed)");

    printf("\n=== TEST %s ===\n", ok ? "PASSED" : "FAILED");

    while (1) {
        sleep_ms(1000);
        printf("CDONE=%s uptime=%lus\n",
               gpio_get(ICE_FPGA_CDONE_PIN) ? "HIGH" : "LOW",
               to_us_since_boot(get_absolute_time()) / 1000000);
    }
    return 0;
}
