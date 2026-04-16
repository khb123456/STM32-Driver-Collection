#ifndef MENU_H
#define MENU_H

#include "main.h"
#include "OLED.h"

typedef void (*MenuAction)(void);

/* 初始化菜单系统（在 OLED 与 GPIO 初始化后调用） */
void Menu_Init(void);

/* 将按键事件传入菜单处理器 */
void Menu_HandleEvent(uint8_t key_event);

/* 刷新并绘制当前菜单到 OLED */
void Menu_Redraw(void);

/* 简单的 LED 切换动作暴露给菜单 */
void Menu_ToggleLED(void);



#endif
