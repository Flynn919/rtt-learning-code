# RT-Thread 实时操作系统学习代码仓库

[![RT-Thread](https://img.shields.io/badge/RTOS-RT--Thread-00A8E8.svg)](https://www.rt-thread.org/)
[![MCU](https://img.shields.io/badge/MCU-STM32F103C8-03234B.svg)](https://www.st.com/)
[![Arch](https://img.shields.io/badge/Arch-ARM%20Cortex--M3-0091BD.svg)](https://developer.arm.com/)
[![IDE](https://img.shields.io/badge/IDE-RT--Thread%20Studio-2563EB.svg)](https://www.rt-thread.io/studio.html)

本仓库记录学习 **RT-Thread 实时操作系统（RTOS）** 内核机制的实验代码与配套笔记，基于 **STM32F103C8（ARM Cortex-M3）** 与 **RT-Thread Studio** 构建，涵盖线程调度、软件定时器、信号量同步与互斥量等核心 IPC 实验。

## 仓库目录结构

| 目录 / 文件 | 实验主题 | 核心内容与 API 说明 |
| --- | --- | --- |
| `creatthread/` | 线程创建与调度 | 演示动态线程创建（`rt_thread_create` / `rt_thread_startup`）、静态线程初始化（`rt_thread_init`）以及调度器钩子函数（`rt_scheduler_sethook`）的使用 |
| `timer/` | 软件定时器 | 演示周期/单次软件定时器的动态创建（`rt_timer_create`）与静态初始化（`rt_timer_init`），以及在回调中通过 `rt_timer_control` 动态调整周期（`RT_TIMER_CTRL_SET_TIME`）与切换为单次触发（`RT_TIMER_CTRL_SET_ONESHOT`） |
| `sem/` | 信号量线程同步 | 结合动态信号量（`rt_sem_create`）与静态信号量（`rt_sem_init`），通过 `rt_sem_take` / `rt_sem_release` 实现双线程交替运行与共享计数器同步 |
| `mutex/` | 互斥量实验框架 | 基于 RT-Thread Studio 生成的互斥量实验工程模板，便于后续扩展互斥锁与优先级继承实验 |
| `RT-Thread OS.docx` | 学习笔记 | RT-Thread 内核概念、API 机制与实验要点整理文档 |

## 硬件与开发环境

- **主控芯片**：`STM32F103C8`（ARM Cortex-M3）
- **开发工具**：RT-Thread Studio（支持 ARM GCC 工具链 + SCons 构建系统）
- **核心入口文件**：各实验的主要业务代码均位于 `<实验目录>/applications/main.c`

## 使用方法

1. 克隆本仓库到本地：
   ```bash
   git clone https://github.com/Flynn919/rtt-learning-code.git
   ```
2. 打开 **RT-Thread Studio**，选择 `文件 -> 导入 -> RT-Thread Studio 项目到工作空间中`，选中对应实验子目录（如 `creatthread`、`timer`、`sem`、`mutex`）。
3. 连接 STM32F103C8 开发板与调试器（ST-Link / DAP-Link），点击构建并下载程序。
4. 打开串口终端（如 FinSH 控制台）即可观察线程调度、定时回调及信号量同步的日志输出。