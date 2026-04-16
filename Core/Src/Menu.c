/*
 * Menu.c
 * 简单的多级菜单实现：
 * - 单击 (KEY_CLICK) 选择下一个项
 * - 长按 (KEY_LONG) 进入子菜单或执行动作
 * - 双击 (KEY_DOUBLE) 返回上一级
 */
#include "Menu.h"
#include "Key.h"
#include <stdio.h>
#include "string.h"

typedef struct MenuItem{
    const char *title;
    MenuAction action;
    struct MenuItem *children;
    uint8_t child_count;
}MenuItem;

/* 前向声明的动作 */
static void Menu_ShowInfo(void);

/* 子菜单项 */
static MenuItem submenu_items[] = {
    {"Sub 1", Menu_ShowInfo, NULL, 0},
    {"Sub 2", Menu_ShowInfo, NULL, 0}
};

/* 顶层菜单 */
static MenuItem main_items[] = {
    {"Info", Menu_ShowInfo, NULL, 0},
    {"LED Toggle", Menu_ToggleLED, NULL, 0},
    {"More", NULL, submenu_items, (uint8_t)(sizeof(submenu_items)/sizeof(MenuItem))}
};

/* 菜单栈（最多支持 4 级） */
static MenuItem *menu_stack[4];
static uint8_t menu_index[4];
static uint8_t menu_count[4];
static int menu_level = 0;

void Menu_Init(void)
{
    /* 初始化栈到顶层 */
    menu_stack[0] = main_items;
    menu_index[0] = 0;
    menu_level = 0;
    menu_count[0] = (uint8_t)(sizeof(main_items)/sizeof(MenuItem));
    Menu_Redraw();
}

void Menu_Redraw(void)
{
    MenuItem *cur = menu_stack[menu_level];
    uint8_t count = menu_count[menu_level];

    /* 更稳妥的方式：读取 child_count 字段 */
    /* 但对顶层我们手工填充 child_count 为 0，上面用 sizeof 获取 */

    OLED_Clear();
    /* 显示最多 4 行 */
    for (uint8_t i = 0; i < count && i < 4; i++)
    {
        uint8_t idx = i; /* 显示从 0 到 count-1，当前选中项用 '>' 标记 */
        const char *txt = cur[idx].title;
        char buf[20];
        if (idx == menu_index[menu_level])
            snprintf(buf, sizeof(buf), ">%s", txt);
        else
            snprintf(buf, sizeof(buf), " %s", txt);
        OLED_ShowString(0, i*2, buf, 16, 0);
    }
}

void Menu_ToggleLED(void)
{
    HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
    OLED_Clear();
    OLED_ShowString(0,0,"LED Toggled",16,0);
}

static void Menu_ShowInfo(void)
{
    OLED_Clear();
    OLED_ShowString(0,0,"STM32 Menu Demo",16,0);
}

void Menu_HandleEvent(uint8_t key_event)
{
    /* 简化处理：在顶层通过索引访问 main_items */
    uint8_t top_count = (uint8_t)(sizeof(main_items)/sizeof(MenuItem));

    switch (key_event)
    {
    case KEY_CLICK:
        /* 下一个选择（按当前层项数循环） */
        menu_index[menu_level] = (menu_index[menu_level] + 1) % menu_count[menu_level];
        Menu_Redraw();
        break;
    case KEY_LONG:
        /* 进入或执行 */
        if (menu_level == 0)
        {
            MenuItem *sel = &main_items[menu_index[0]];
            if (sel->child_count > 0 && sel->children != NULL)
            {
                /* 进入子菜单 */
                menu_level++;
                menu_stack[menu_level] = sel->children;
                menu_index[menu_level] = 0;
                menu_count[menu_level] = sel->child_count;
                Menu_Redraw();
            }
            else if (sel->action)
            {
                sel->action();
            }
        }
        else
        {
            /* 在子菜单中，执行当前索引动作（如果有） */
            MenuItem *children = menu_stack[menu_level];
            uint8_t idx = menu_index[menu_level];
            if (children && children[idx].action)
                children[idx].action();
        }
        break;
    case KEY_DOUBLE:
        /* 返回上一级 */
        if (menu_level > 0)
        {
            menu_level--;
            Menu_Redraw();
        }
        break;
    default:
        break;
    }
}
