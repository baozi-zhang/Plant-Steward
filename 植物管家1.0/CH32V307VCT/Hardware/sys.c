/*
 * sys.c - 系统底层硬件控制函数实现
 *
 * 本文件封装了四个直接操作 RISC-V CPU 核心的汇编函数：
 * 1. WFI_SET      : 让 CPU 进入低功耗等待状态，直到有中断唤醒它
 * 2. INTX_DISABLE : 通过清除 mstatus 寄存器的 MIE 位，屏蔽所有机器模式中断
 * 3. INTX_ENABLE  : 通过置位 mstatus 寄存器的 MIE 位，重新开启所有机器模式中断
 * 4. MSR_MSP      : 直接修改栈指针寄存器 sp，用于系统启动或任务切换时初始化栈顶地址
 *
 * 这些函数原本来自 ARM Cortex-M 平台的 Keil MDK 库，
 * 此处已适配为 CH32V307（RISC-V 架构）+ GCC 工具链的等效实现。
 * 不能使用标准 C 语法完成，必须用内联汇编直接操作硬件寄存器。
 */

#include "sys.h"

void WFI_SET(void)
{
    __asm volatile("wfi");
}

void INTX_DISABLE(void)
{
    __asm volatile("csrci mstatus, 0x8");
}

void INTX_ENABLE(void)
{
    __asm volatile("csrsi mstatus, 0x8");
}

void MSR_MSP(u32 addr)
{
    __asm volatile("mv sp, %0" : : "r"(addr) : "memory");
}
