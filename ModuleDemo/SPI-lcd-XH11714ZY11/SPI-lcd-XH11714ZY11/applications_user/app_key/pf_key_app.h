#ifndef _PF_KEY_APP_H
#define _PF_KEY_APP_H

#include "pf_key_scan.h"




#define indexKey_test 0

#define getWireStat 0

void cb_key_up(key_status_t *cbKey);
void cb_key_down(key_status_t *cbKey);
void cb_key_lift(key_status_t *cbKey);
void cb_key_right(key_status_t *cbKey);
void cb_key_yes(key_status_t *cbKey);
void cb_key_0(key_status_t *cbKey);
void cb_key_1(key_status_t *cbKey);
void cb_key_2(key_status_t *cbKey);
void cb_key_3(key_status_t *cbKey);
void cb_key_4(key_status_t *cbKey);
void cb_key_5(key_status_t *cbKey);
void cb_key_6(key_status_t *cbKey);
void cb_key_7(key_status_t *cbKey);
void cb_key_8(key_status_t *cbKey);
void cb_key_9(key_status_t *cbKey);
void cb_key_jin(key_status_t *cbKey);
void cb_key_xin(key_status_t *cbKey);

#define keyMap_up 1
#define keyMap_down 2
#define keyMap_lift 3
#define keyMap_right 4
#define keyMap_yes 5
#define keyMap_0 6
#define keyMap_1 7
#define keyMap_2 8
#define keyMap_3 9
#define keyMap_4 10
#define keyMap_5 11
#define keyMap_6 12
#define keyMap_7 13
#define keyMap_8 14
#define keyMap_9 15
#define keyMap_jin 16
#define keyMap_xin 17

typedef struct
{
    uint8_t keySendWireStat;
    uint8_t getAckWireStat;
    uint8_t *wireData;
} keyIODev_t;

#endif

