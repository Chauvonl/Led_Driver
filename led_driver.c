#include "led_driver.h"
#include <stdlib.h>
#include <string.h>

static uint32_t* led_buffer = NULL;
static size_t led_count = 0;

int led_init (size_t numpixels)
{
    if(numpixels == 0) return -1;

    led_buffer = (uint32_t*) malloc(numpixels * sizeof(uint32_t));

    if(!led_buffer) return -1;

    led_count = numpixels;
    memset(led_buffer, 0, numpixels * sizeof(uint32_t));

    return 0;
}

void led_shutdown(void)
{
    if (led_buffer)
    {
        free(led_buffer);
        led_buffer = NULL;
        led_count = 0;
    }
}

void led_set_pixel_color(size_t index, uint8_t r, uint8_t g, uint8_t b)
{
    if (!led_buffer || index >= led_count) return;
    
    uint32_t color = ((uint32_t)g << 16) | ((uint32_t)r << 8) | b;
    led_buffer[index] = color;
}

void led_fill(uint8_t r, uint8_t g, uint8_t b)
{
    if (!led_buffer) return;

    uint32_t color = ((uint32_t)g << 16) | ((uint32_t)r << 8) | b;
    for (size_t i = 0; i < led_count; i++)
    {
        led_buffer[i] = color;
    } 
}

void led_clear(void)
{
    led_fill(0,0,0);
}

const uint32_t* led_get_buffer(void)
{
    return led_buffer;
}

size_t led_get_pixel_count(void)
{
    return led_count;
}
