#ifndef LED_DRIVER_H
#define LED_DRIVER_H

#include <stdint.h>
#include <stddef.h>

int led_init(size_t numpixels);
void led_shutdown(void); // free memory
void led_set_pixel_color(size_t index, uint8_t r, uint8_t g, uint8_t b);
void led_fill(uint8_t r, uint8_t g, uint8_t b);
void led_clear(void);
const uint32_t *led_get_buffer(void);
size_t led_get_pixel_count(void);

#endif 


