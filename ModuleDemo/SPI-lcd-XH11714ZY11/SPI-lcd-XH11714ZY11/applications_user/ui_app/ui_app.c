#include "ui_app.h"
#include "ui_beep.h"
#include "../app_key/pf_key_scan.h"
#include "ui_task.h"


void ui_app_task(void *p);
uint8_t wait_te_ok = 0;

void TEio_Read(void)
{
    if (gpio_read(TEIO) == 1)
    {
        if (wait_te_ok == 0)
        {
            wait_te_ok = 1;
        }
    }
}

void BLio_Init(void)
{
    gpio_set_direction(BLio, 0);
    gpio_write(BLio, 1);
}



void ui_app_task_init(void)
{
    Key5x5IO_Init();
    keyUartInit();
    BLio_Init();
    //ui_beep_init();
    //ui_beep_KHz(300);
    //ui_beep_duty(0);
    printf("ui_app_task_init\r\n");
    //os_task_create(ui_app_task, NULL, 31, 1024 * 2, NULL, "ui_app_task");
    task_lvglCreateTimeTaskInit();
}

void ui_app_task(void *p)
{
    uint8_t apptask_heart = 0;
    while(1)
    {
        apptask_heart++;
        //printf("tick=%d\r\n", apptask_heart);
        if (apptask_heart >= 100)
        {
            apptask_heart = 0;
        }
        os_time_dly(600);
    }
}
//

//
