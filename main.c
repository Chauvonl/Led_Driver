#include <stdio.h>
#include "led_driver.h"

int main()
{
    // khoi tao 10 pixel
    if (led_init(10) != 0)
    {
        printf("khong the khoi tao strip LED!\n");
        return -1;
    }
    
    const uint32_t* buf = led_get_buffer();
    
    for (size_t i = 0; i < led_get_pixel_count(); i++)
    {
        if (buf[i] != 0) printf("Pixel %zu khong phai mau den!\n", i);
    }

    // dat  pixel 3 = do (255, 0 ,0)
    led_set_pixel_color (3, 255, 0, 0);
    
    // dat pixel 9 = xanh duong (0, 0, 255)
    led_set_pixel_color (9, 0, 0, 255);

    //dat pixel 4 = trang (255, 255, 255)
    led_set_pixel_color (4, 255, 255, 255);

    // in gia tri hex de kiem tra
    buf = led_get_buffer();

    printf("Pixel 3: 0x%08X (expected 0x0000FF00)\n", buf[3]);
    printf("Pixel 9: 0x%08X (expected 0x000000FF)\n", buf[9]);
    printf("Pixel 4: 0x%08X (expected 0x00FFFFFF)\n", buf[4]);

    //fill toan bo = xanh la
    led_fill(0, 255, 0);
    buf = led_get_buffer();
    for (size_t i = 0; i < led_get_pixel_count(); i++)
    {
        if (buf[i] != 0x00FF0000)
        {
            printf("Pixel %zu khong phai mau xanh la!\n",i);
        }
    }
    
    for (int i = 0; i < 10; i ++)
    {
        printf("Pixel %d: 0x%08X (expected 0x00FF0000)\n",i, buf[i]);
    }

    led_shutdown();
    return 0;

}// end main

