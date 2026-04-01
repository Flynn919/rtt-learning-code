/*
 * Copyright (c) 2006-2026, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-01-14     RT-Thread    first version
 */

#include <rtthread.h>

#define DBG_TAG "main"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>
rt_thread_t th1_ptr=NULL;
struct rt_thread th2;
void th1_entry(void *parameter)
{
    while(1)
    {
        rt_kprintf("th1_entry running...\n");
        rt_thread_mdelay(1000);
    }
}
void th2_entry(void *parameter)
{
    for(int i=0;i<20;i++)
    {
        rt_kprintf("th2_entry running...\n");
        rt_thread_mdelay(1000);
    }
}

int main(void)
{
    th1_ptr=rt_thread_create("th_demo",th1_entry,NULL,1024,20,5);
    if(th1_ptr==RT_NULL)
    {
      LOG_E("rt_thread_create failed...\n");
      return RT_ENOMEM;
    }
    else {
        LOG_E("rt_thread_create successful...\n");
        rt_thread_startup(th1_ptr);
    }
    //rt_thread_init(&th2,"th2_demo",NULL,stack_start,512,19,5);



}
