#ifndef __KEY_H
#define __KEY_H

#include "main.h"
/*
 * Key module
 * - 提供按键状态机的数据类型与接口
 * - 期望外部以固定周期（例如每 ~10ms）调用 `Key_Scan()` 进行采样
 * - 时间相关常量（去抖/长按/双击间隔）以采样周期为单位计数
 */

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
	GPIO_TypeDef* GPIOx;   /* 按键对应的 GPIO 端口 */
	uint16_t GPIO_Pin;     /* 按键对应的引脚 */
	uint16_t ActiveLevel;  /* 有效电平：按下时的电平 (0 或 1) */
	KeyState state;        /* 状态机当前状态 */
	uint8_t is_press;      /* （保留）按下标志，当前实现未使用 */
	uint16_t debounce_cnt; /* 去抖计数器（按采样周期累加） */
	uint16_t long_cnt;     /* 长按计数器（按采样周期累加） */
	uint16_t double_cnt;   /* 双击间隔计数器（按采样周期累加） */
	uint8_t double_flag;   /* 内部标志：已识别双击，避免随后触发单击 */
	KeyEvent event;        /* 本次扫描产生的事件（只在本次扫描有效） */
}Key_t;

void Key_Init(Key_t *key,GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin,uint8_t ActiveLevel);
void Key_Scan(Key_t *key);

#endif
