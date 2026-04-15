#include "Key.h"

/*
 * Key.c - 按键状态机实现
 * 说明:
 *  - 本实现假设外部以固定周期调用 `Key_Scan()`（例如每 ~10ms）
 *  - 时间常量以采样周期为单位：
 *      KEY_DEBOUNCE_TIME: 去抖需要的连续采样次数（5 * 10ms = 50ms）
 *      KEY_LONG_TIME:     触发长按所需的采样次数（80 * 10ms = 800ms）
 *      KEY_DOUBLE_GAP:    双击判定的最大间隔（20 * 10ms = 200ms）
 */

#define KEY_DEBOUNCE_TIME   5
#define KEY_LONG_TIME       80
#define KEY_DOUBLE_GAP      20

void Key_Init(Key_t *key,GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin,uint8_t ActiveLevel)
{
	/* 初始化按键结构体 */
	key->GPIOx = GPIOx;
	key->GPIO_Pin = GPIO_Pin;
	key->ActiveLevel = ActiveLevel;
	key->state = KEY_STATE_IDLE;
	key->event = KEY_NONE;
	key->debounce_cnt = 0;
	key->long_cnt = 0;
	key->double_cnt = 0;
	key->double_flag = 0;
}

void Key_Scan(Key_t *key)
{
	
	/* 读取引脚并判断是否按下（1 表示按下） */
	/* 默认本次扫描没有事件，状态机会在必要时设置 event 字段 */
	uint8_t pin_state=(HAL_GPIO_ReadPin(key->GPIOx,key->GPIO_Pin)==GPIO_PIN_SET)?1:0;
	uint8_t press=(pin_state==key->ActiveLevel)?1:0;
	key->event=KEY_NONE;
	switch (key->state)
	{
		case KEY_STATE_IDLE:
					/* 空闲态：检测到按下则进入去抖态 */
					if (press)
					{
						key->debounce_cnt = 0;
						key->state = KEY_STATE_DEBOUNCE;
					}
					break;

		case KEY_STATE_DEBOUNCE:
					/* 去抖态：只有连续检测到按下达到阈值才视为按下 */
					if (press)
					{
						key->debounce_cnt++;
						if (key->debounce_cnt >= KEY_DEBOUNCE_TIME)
						{
							/* 去抖通过，进入按下态，并产生 KEY_DOWN 事件 */
							key->state = KEY_STATE_PRESS;
							key->event = KEY_DOWN;
							key->long_cnt = 0;
						}
						/* 否则继续留在 DEBOUNCE 等待下次采样 */
					}
					else
					{
						/* 检测到释放，返回空闲态 */
						key->state = KEY_STATE_IDLE;
					}
					break;

		case KEY_STATE_PRESS:
					/* 按下态：检测释放或长按 */
					if (!press)
					{
						/* 释放：进入等待双击状态，除非已经识别为双击 */
						if (key->double_flag)
						{
							/* 已识别为双击（第二次按下），清标志并回空闲，不再发单击 */
							key->double_flag = 0;
							key->event = KEY_UP;
							key->double_cnt = 0;
							key->state = KEY_STATE_IDLE;
						}
						else
						{
							key->event = KEY_UP;
							key->double_cnt = 0;
							key->state = KEY_STATE_WAIT_DOUBLE;
						}
					}
					else
					{
						/* 持续按下：累加长按计时，超过阈值进入长按态 */
						key->long_cnt++;
						if (key->long_cnt >= KEY_LONG_TIME)
						{
							key->event = KEY_LONG;
							key->state = KEY_STATE_LONG;
						}
					}
					break;

		case KEY_STATE_LONG:
					/* 长按态：按下时持续产生 KEY_HOLD，释放回空闲 */
					if (!press)
					{
						key->state = KEY_STATE_IDLE;
					}
					else
					{
						key->event = KEY_HOLD;
					}
					break;

		case KEY_STATE_WAIT_DOUBLE:
					/* 等待双击：在一定间隔内如果再次按下则识别为双击 */
					key->double_cnt++;
					if (key->double_cnt > KEY_DOUBLE_GAP)
					{
						/* 超时：没有第二次按下，判定为单击 */
						key->event = KEY_CLICK;
						key->state = KEY_STATE_IDLE;
					}
					else
					{
						if (press)
						{
							/* 发现第二次按下：进入去抖以确认双击，设置双击标志 */
							key->debounce_cnt = 0;
							key->state = KEY_STATE_DEBOUNCE;
							key->event = KEY_DOUBLE;
							key->double_flag = 1;
						}
					}
					break;

		default:
					key->state = KEY_STATE_IDLE;
					break;
				}
}