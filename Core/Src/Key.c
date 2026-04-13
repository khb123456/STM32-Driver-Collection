#include "Key.h"

#define KEY_DEBOUNCE_TIME   5
#define KEY_LONG_TIME       80
#define KEY_DOUBLE_GAP      20

void Key_Init(Key_t *key,GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin,uint8_t ActiveLevel)
{
	key->GPIOx=GPIOx;
	key->GPIO_Pin=GPIO_Pin;
	key->ActiveLevel=ActiveLevel;
	key->state=KEY_STATE_IDLE;
	key->event=KEY_NONE;
	key->debounce_cnt=0;
	key->long_cnt=0;
	key->double_cnt=0;
};

void Key_Scan(Key_t *key)
{
	uint8_t pin_state=(HAL_GPIO_ReadPin(key->GPIOx,key->GPIO_Pin)==GPIO_PIN_SET)?1:0;
	uint8_t press=(pin_state==key->ActiveLevel)?1:0;
	key->event=KEY_NONE;
	
	switch(key->state)
	{
		case KEY_STATE_IDLE:
			if(press)
			{
				key->debounce_cnt=0;
				key->state=KEY_STATE_DEBOUNCE;
			}
			break;
		case KEY_STATE_DEBOUNCE:
			if(press)
			{
				key->debounce_cnt++;
				if(key->debounce_cnt>=KEY_DEBOUNCE_TIME)
				{
					key->state=KEY_STATE_PRESS;
					key->event=KEY_DOWN;
					key->long_cnt=0;
				}
				else
				{
					key->state=KEY_STATE_IDLE;
				}
			}
			break;
		case KEY_STATE_PRESS:
			if(!press)
			{
				key->event=KEY_UP;
				key->double_cnt=0;
				key->state=KEY_STATE_WAIT_DOUBLE;
			}
			else
			{
				key->long_cnt++;
				if(key->long_cnt>=KEY_LONG_TIME)
				{
					key->event=KEY_LONG;
					key->state=KEY_STATE_LONG;
				}
			}
			break;
		case KEY_STATE_LONG:
			if(!press)
			{
				key->state=KEY_STATE_IDLE;
			}
			else
			{
				key->event=KEY_HOLD;
			}
			break;
		case KEY_STATE_WAIT_DOUBLE:
			key->double_cnt++;
			if(key->double_cnt>KEY_DOUBLE_GAP)
			{
				key->event=KEY_CLICK;
				key->state=KEY_STATE_IDLE;
			}
			else
			{
				if(press)
				{
					key->debounce_cnt=0;
					key->state=KEY_STATE_DEBOUNCE;
					key->event=KEY_DOUBLE;
				}
			}
			break;
		default:
			key->state=KEY_STATE_IDLE;
			break;
	}
}