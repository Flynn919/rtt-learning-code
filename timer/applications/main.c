/*
 * Copyright (c) 2006-2026, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-04-01     RT-Thread    first version
 */

#include <rtthread.h>
#define DBG_TAG "main"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>
rt_timer_t tm1;
struct rt_timer tm2;
void tm1_callback(void *parameter)
{
    rt_kprintf("tm1_callback is running..\n");
}
int flag=0;
void tm2_callback(void *parameter)
{
    flag +=1;
    if(flag==5)
    {
        rt_timer_control(&tm2, RT_TIMER_CTRL_SET_ONESHOT,NULL);
        flag=0;
    }
    rt_tick_t timeout=1000;
    rt_timer_control(&tm2, RT_TIMER_CTRL_SET_TIME, (void *)&timeout);
    rt_kprintf("[%u]tm2_callback is running..\n",rt_tick_get());
}

int main(void)
{


//    rt_tick_t tick=0;
//    for(int i=0;i<20;i++)
//    {
//        tick=rt_tick_get();
//        rt_kprintf("tick:%u\n",tick);
//        rt_thread_mdelay(500);
//    }
//动态创建定时器
//    tm1=rt_timer_create("tm1_demo", tm1_callback, NULL, 1000, RT_TIMER_FLAG_PERIODIC
//            |RT_TIMER_FLAG_SOFT_TIMER);
//    if(tm1==RT_NULL)
//    {
//     LOG_E("rt_timer1_create failed..\n");
//     return -ENOMEM;
//    }
//    LOG_D("rt_timer1_create successful..\n");
//    rt_timer_start(tm1);
//    return RT_EOK;
//静态创建定时器

    rt_timer_init(&tm2,"tm2_demo",tm2_callback,NULL,3000, RT_TIMER_FLAG_PERIODIC
                |RT_TIMER_FLAG_SOFT_TIMER);
    rt_timer_start(&tm2);

}
