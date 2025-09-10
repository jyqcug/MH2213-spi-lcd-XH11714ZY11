#include "key_data_manager.h"
#include "pf_key_scan.h"
#include "pf_key_app.h"
#include "../ui_app/ui_app.h"
extern uint8_t keyMapStat[KEYNUMMAX + 1];
static lv_key_t key_map[KEYNUMMAX + 1] = {
    0,
    keyMap_up,
    keyMap_down,
    0,
};

lv_obj_t *ui_PanelKeyFormulaNumb;


uint32_t keypad_get_key(void)
{

    for (uint8_t i = 1; i < KEYNUMMAX + 1; i++)
    {
        if (keyMapStat[i] != 0)
        {
            return i;
        }
    }
    return 0;
}

static uint32_t last_key = 0;
static uint8_t last_btn = 0;
uint16_t keypad_read_cb_cnt = 0;
void keypad_read_cb(lv_indev_drv_t *drv, lv_indev_data_t *data)
{
    keyScanUpdateTask(NULL);
    /*Get the pressed button's ID*/
    int8_t btn_act = keypad_get_key();
    if (btn_act != 0)
    {
        //printf("get key=%d\r\n");
        last_key = LV_KEY_ENTER;
        data->state = LV_INDEV_STATE_PR;
        last_btn = btn_act;
        data->key = last_key;
    }
    else
    {
        //printf("rel\r\n");
        data->state = LV_INDEV_STATE_REL;
    }
    data->btn_id = last_btn;
}
lv_indev_t *keypad_indevt;
lv_indev_drv_t indev_drvt;
void testlvgl_keypad_init(void)
{
    // 1. 初始化输入设备驱动
    lv_indev_drv_init(&indev_drvt);
    indev_drvt.type = LV_INDEV_TYPE_KEYPAD;
    indev_drvt.read_cb = keypad_read_cb; // 设置按键读取回调

    // 2. 注册驱动
    keypad_indevt = lv_indev_drv_register(&indev_drvt);
}
void key_panel_event_handler(lv_event_t *e)
{

    lv_event_code_t event_code = lv_event_get_code(e);
    lv_obj_t *target = lv_event_get_target(e);
    if (event_code == LV_EVENT_CLICKED)
    {
        if (last_btn == keyMap_up)
        {
            task_uiFormulaAdd();
        }
        else if(last_btn == keyMap_down)
        {
            task_uiFormulaDele();
        }
        else if(last_btn == keyMap_yes)
        {
            task_uiFormulaOK();
        }
    }
}

lv_group_t *groupx;
void keyPanelInit(void)
{

    ui_PanelKeyFormulaNumb = lv_obj_create(ui_ScreenMain);
    lv_obj_set_width(ui_PanelKeyFormulaNumb, 20);
    lv_obj_set_height(ui_PanelKeyFormulaNumb, 20);
    lv_obj_set_x(ui_PanelKeyFormulaNumb, 17);
    lv_obj_set_y(ui_PanelKeyFormulaNumb, 159);
    lv_obj_set_align(ui_PanelKeyFormulaNumb, LV_ALIGN_CENTER);
    lv_obj_clear_flag(ui_PanelKeyFormulaNumb, LV_OBJ_FLAG_SCROLLABLE); /// Flags

    lv_obj_add_event_cb(ui_PanelKeyFormulaNumb, key_panel_event_handler, LV_EVENT_ALL, NULL);

    groupx = lv_group_create();
    lv_group_add_obj(groupx, ui_PanelKeyFormulaNumb);
    //////输入设备绑定到组
    lv_indev_set_group(keypad_indevt, groupx);
}
