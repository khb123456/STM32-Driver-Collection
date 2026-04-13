#ifndef __KEY_H
#define __KEY_H

#include "main.h"

typedef enum{
	KEY_NONE=0,
	KEY_DOWN=1,
	KEY_UP=2,
	KEY_CLICK=3,
	KEY_DOUBLE=4,
	KEY_LONG=5,
	KEY_HOLD=6
}KeyEvent;

typedef enum
{
	KEY_STATE_IDLE,
	KEY_STATE_DEBOUNCE,
	KEY_STATE_PRESS,
	KEY_STATE_LONG,
	KEY_STATE_WAIT_DOUBLE
}KeyState;

typedef struct{
	GPIO_TypeDef* GPIOx;
	uint16_t GPIO_Pin;
	uint16_t ActiveLevel;
	KeyState state;
	uint8_t is_press;
	uint16_t debounce_cnt;
	uint16_t long_cnt;
	uint16_t double_cnt;
	KeyEvent event;
}Key_t;

void Key_Init(Key_t *key,GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin,uint8_t ActiveLevel);
void Key_Scan(Key_t *key);

#endif
