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
rt_uint8_t th2_stack[512]={0};

void th1_entry(void *parameter)
{
    for(int i=0;i<4;i++)
    {
        rt_kprintf("th1 running...\n");
        rt_thread_mdelay(1000);
    }
}
void th2_entry(void *parameter)
{
    for(int i=0;i<4;i++)
    {
        rt_kprintf("th2 running...\n");
        rt_thread_mdelay(1000);
    }
}
void scheduler_hook(struct rt_thread *from, struct rt_thread *to)
{
    rt_kprintf("from:%s-->to:%s\n",from->name,to->name);
}
int main(void)
{
    int ret=0;
   // rt_scheduler_sethook(scheduler_hook);

    th1_ptr=rt_thread_create("th1_demo",th1_entry,NULL,1024,20,5);
    if(th1_ptr==RT_NULL)
    {
      LOG_E("rt_thread_create failed...\n");
      return RT_ENOMEM;
    }
    LOG_E("rt_thread_create successful...\n");
    rt_thread_startup(th1_ptr);

    ret=rt_thread_init(&th2,"th2_demo",th2_entry,NULL,th2_stack,
            sizeof(th2_stack),19,5);
    if(ret<0)
    {
        LOG_E("rt_thread——init failed...\n");
        return ret;
    }
    LOG_E("rt_thread——init successful...\n");
    rt_thread_startup(&th2);

}
