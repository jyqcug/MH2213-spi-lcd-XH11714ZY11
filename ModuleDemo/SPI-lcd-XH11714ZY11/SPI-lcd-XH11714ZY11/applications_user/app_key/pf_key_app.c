#include "pf_key_app.h"
#include "key_data_manager.h"
#include "../ui_app/ui_beep.h"

keyIODev_t globalKeyDevt;
uint8_t keyMapStat[KEYNUMMAX + 1] = {0};

#if 1
    //
void keycb_Y1(key_status_t *cbKey);
void keycb_Y2(key_status_t *cbKey);
void keycb_Y3(key_status_t *cbKey);
void keycb_Y4(key_status_t *cbKey);
void keycb_Y5(key_status_t *cbKey);
//
void keycb_Y1_X1(key_status_t *cbKey);
void keycb_Y1_X2(key_status_t *cbKey);
void keycb_Y1_X3(key_status_t *cbKey);
void keycb_Y1_X4(key_status_t *cbKey);
void keycb_Y1_X5(key_status_t *cbKey);
//
void keycb_Y2_X1(key_status_t *cbKey);
void keycb_Y2_X2(key_status_t *cbKey);
void keycb_Y2_X3(key_status_t *cbKey);
void keycb_Y2_X4(key_status_t *cbKey);
void keycb_Y2_X5(key_status_t *cbKey);
//
void keycb_Y3_X1(key_status_t *cbKey);
void keycb_Y3_X2(key_status_t *cbKey);
void keycb_Y3_X3(key_status_t *cbKey);
void keycb_Y3_X4(key_status_t *cbKey);
void keycb_Y3_X5(key_status_t *cbKey);
//
void keycb_Y4_X1(key_status_t *cbKey);
void keycb_Y4_X2(key_status_t *cbKey);
void keycb_Y4_X3(key_status_t *cbKey);
void keycb_Y4_X4(key_status_t *cbKey);
void keycb_Y4_X5(key_status_t *cbKey);
//
void keycb_Y5_X1(key_status_t *cbKey);
void keycb_Y5_X2(key_status_t *cbKey);
void keycb_Y5_X3(key_status_t *cbKey);
void keycb_Y5_X4(key_status_t *cbKey);
void keycb_Y5_X5(key_status_t *cbKey);
#endif

void (*keycb_list_xy[KeyXnum][KeyYnum])(key_status_t *cbKey) =
{
    {keycb_Y1_X1, keycb_Y2_X1, keycb_Y3_X1, keycb_Y4_X1, keycb_Y5_X1},
    {keycb_Y1_X2, keycb_Y2_X2, keycb_Y3_X2, keycb_Y4_X2, keycb_Y5_X2},
    {keycb_Y1_X3, keycb_Y2_X3, keycb_Y3_X3, keycb_Y4_X3, keycb_Y5_X3},
    {keycb_Y1_X4, keycb_Y2_X4, keycb_Y3_X4, keycb_Y4_X4, keycb_Y5_X4},
    {keycb_Y1_X5, keycb_Y2_X5, keycb_Y3_X5, keycb_Y4_X5, keycb_Y5_X5},
};

#if 1
void keycb_Y1_X1(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
    cb_key_yes(cbKey);
}

void keycb_Y1_X2(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
#endif
}

void keycb_Y1_X3(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif

}


void keycb_Y1_X4(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
    cb_key_7(cbKey);
}

void keycb_Y1_X5(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
#endif
    cb_key_xin(cbKey);
}

void keycb_Y2_X1(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
    cb_key_lift(cbKey);
}
void keycb_Y2_X2(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
}
void keycb_Y2_X3(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
}
void keycb_Y2_X4(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
#endif
    cb_key_8(cbKey);
}
void keycb_Y2_X5(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
    cb_key_0(cbKey);
}

void keycb_Y3_X1(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
#endif
    cb_key_down(cbKey);
}
void keycb_Y3_X2(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
#endif
    cb_key_3(cbKey);
}
void keycb_Y3_X3(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
#endif
    cb_key_6(cbKey);
}
void keycb_Y3_X4(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
#endif
    cb_key_9(cbKey);
}
void keycb_Y3_X5(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
    cb_key_jin(cbKey);
}

void keycb_Y4_X1(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
#endif
    cb_key_right(cbKey);
}
void keycb_Y4_X2(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
#endif
    cb_key_2(cbKey);
}
void keycb_Y4_X3(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
    cb_key_5(cbKey);
}
void keycb_Y4_X4(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
}
void keycb_Y4_X5(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
}

void keycb_Y5_X1(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
#endif
    cb_key_up(cbKey);
}
void keycb_Y5_X2(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
    cb_key_1(cbKey);
}
void keycb_Y5_X3(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
    cb_key_4(cbKey);
}
void keycb_Y5_X4(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
}
void keycb_Y5_X5(key_status_t *cbKey)
{
    #if indexKey_test
    printf("cb: x%d, y%d\r\n", cbKey->nowIOH, cbKey->nowIOY);
    #endif
}

#endif


#if 1
void cb_key_up(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        keyMapStat[keyMap_up] = 1;
        printf("cb_key_up, key[%d] = %x", keyMap_up, keyMapStat[keyMap_up]);
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_up] = 0;
        //printf("cb_key_up, key[%d] = 0\r\n", keyMap_up);
        //printf("ccdd\r\n");
        //printf(" ,");
    }
}
void cb_key_down(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_down");
        keyMapStat[keyMap_down] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_down] = 0;
    }
}
void cb_key_lift(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_lift");
        keyMapStat[keyMap_lift] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_lift] = 0;
    }
}
void cb_key_right(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_right");
        keyMapStat[keyMap_right] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_right] = 0;
    }
}

uint8_t i_yesf = 0;
void cb_key_yes(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_yes");
        keyMapStat[keyMap_yes] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_yes] = 0;
    }
}
void cb_key_0(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_0");
        keyMapStat[keyMap_0] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_0] = 0;
    }
}
void cb_key_1(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_1");
        keyMapStat[keyMap_1] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_1] = 0;
    }
    //ui_beep_KHz(1865);
}
void cb_key_2(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_2");
        keyMapStat[keyMap_2] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_2] = 0;
    }
    //ui_beep_KHz(2094);
}
void cb_key_3(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_3");
        keyMapStat[keyMap_3] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_3] = 0;
    }
    //ui_beep_KHz(2351);
}
void cb_key_4(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_4");
        keyMapStat[keyMap_4] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_4] = 0;
    }
    //ui_beep_KHz(2633);
}
void cb_key_5(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_5");
        keyMapStat[keyMap_5] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_5] = 0;
    }
    //ui_beep_KHz(2792);
}
void cb_key_6(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_6");
        keyMapStat[keyMap_6] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_6] = 0;
    }
    //ui_beep_KHz(3134);
}
void cb_key_7(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_7");
        keyMapStat[keyMap_7] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_7] = 0;
    }
    //ui_beep_KHz(3517);
}
void cb_key_8(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_8");
        keyMapStat[keyMap_8] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_8] = 0;
    }
}
void cb_key_9(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_9");
        keyMapStat[keyMap_9] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_9] = 0;
    }
}
void cb_key_jin(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_jin");
        keyMapStat[keyMap_jin] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_jin] = 0;
    }
}
void cb_key_xin(key_status_t *cbKey)
{
    if (cbKey->key_now_stat == key_now_down)
    {
        printf("cb_key_xin");
        keyMapStat[keyMap_xin] = 1;
    }
    else if (cbKey->key_now_stat == key_now_none)
    {
        keyMapStat[keyMap_xin] = 0;
    }
}
#endif

void setKeyDevStat(uint8_t reg, uint8_t *data)
{

}

uint8_t getKeyDevStat(uint8_t reg)
{
    switch(reg)
    {
    case getWireStat:
        return globalKeyDevt.getAckWireStat;
        break;
    }
}






