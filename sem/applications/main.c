/*
 * Copyright (c) 2006-2026, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-04-02     RT-Thread    first version
 */

#include <rtthread.h>

#define DBG_TAG "main"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>
rt_sem_t sem1 ;
struct rt_semaphore sem2;
int flags=0;
rt_thread_t th1,th2;
void th1_entry(void *parameter)
{
    while(1)
    {
        rt_thread_mdelay(5000);
        rt_sem_take(sem1, RT_WAITING_FOREVER);
        flags++;
        if(flags==100)
            flags=0;
        rt_kprintf("th1_entry [%d]..\n",flags);
        rt_sem_release(&sem2);
    }
}
void th2_entry(void *parameter)
{
    while(1)
    {
        rt_sem_take(&sem2, RT_WAITING_FOREVER);
        if(flags>0)
            flags--;
        rt_kprintf("th2_entry [%d]..\n",flags);
        rt_sem_release(sem1);
        rt_thread_mdelay(1000);
     }
}
int main(void)
{
    int ret=0;
    //name参数<=8字符
    //创建信号量1
    sem1=rt_sem_create("sem1", 1, RT_IPC_FLAG_FIFO);
    if(sem1==RT_NULL)
    {
        LOG_E("rt_sem1_create failed....\n");
        return -ENOMEM;

    }
    LOG_D("rt_sem1_create succeed..\n");

    //创建信号量2
    ret=rt_sem_init(&sem2,"sem2",0,RT_IPC_FLAG_FIFO);
    if(ret<0)
    {
        LOG_E("rt_sem2_create failed...\n");
        return ret;
    }
    LOG_D("rt_sem2_create succeed..\n");

    //创建th1线程
    th1=rt_thread_create("th1", th1_entry,NULL, 512, 20, 5);
    if(th1==NULL)
    {
        LOG_E("th1_rt_thread_create failed...\n");
        return -ENOMEM;
    }
    LOG_D("th1_rt_thread_create successful..\n");


    //创建th2线程
    th2=rt_thread_create("th2", th2_entry,NULL, 512, 20, 5);
    if(th1==NULL)
    {
        LOG_E("th2_rt_thread_create failed...\n");
        return -ENOMEM;
    }
    LOG_D("th2_rt_thread_create successful..\n");


    rt_thread_startup(th1);
    rt_thread_startup(th2);


    return RT_EOK;
}
