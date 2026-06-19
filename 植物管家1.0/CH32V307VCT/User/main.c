/* =========================================================
 *  CH32V307VCT6 智能鱼缸控制系统 - 主程序
 *  MCU: CH32V307VCT6 (RISC-V, 96MHz)
 *
 *   项目介绍：
 *   基于 CH32V307VCT6 的智能鱼缸水质监控系统
 * 
 *   一、传感器监测
 *   光照强度（BH1750），实时采集环境亮度（Lux）
 *   温湿度（DHT11），采集环境温度（℃）和相对湿度（%）
 *   CO₂浓度（JW01），采集空气中二氧化碳含量（ppm）
 *   雨量检测（雨量传感器），分四级判断：无雨 / 小雨 / 中雨 / 大雨
 *   水体浊度（ADC采集），实时评估水质是否需要换水（单位 NTU）
 *   水位检测（ADC采集），读取当前水箱液位原始值及百分比
 *   人体红外感应（PIR），检测是否有人靠近
 *   双路触摸感应（TTP223 × 2，PB3 / PB4），检测按压事件
 *
 *   二、手动模式
 *   串口屏按下换水键：进水泵（PD2）与排水泵（PD3）同时开启；再次按下同时关闭
 *   串口屏按下舵机键：控制挡板舵机开（180°）/ 关（0°）切换，切换遮雨板
 *   按屏幕 '9' 键进入手动模式，'6' 键切换至自动模式；模式切换时自动重置所有设备状态
 *   
 *   三、自动模式核心功能：
 *   1. 手动换水：用户按下后，进水泵/排水泵同时开/关 √
 *   2. 自动换水： √
 *   状态	条件	进水(PD2)	排水(PD3)	串口打印
 *   0	正常	关	关	All normal
 *   1	浊度>1000	开	开	error:NTU over!!!
 *   2	水位>2000	关	开	error:Water level over!
 *   3	两者都超	开	开	error:NTU over!!! & Level high!
 *
 *   3. 雨天自动关盖：检测下雨等级 >= 2 时自动关闭舵机挡雨盖 √
 *     雨停后释放舵机优先级，恢复开盖状态
 *   4. 温湿度报警：温度 >= 35℃ 或 湿度 >= 60% 时，点亮红色LED(PD4)报警 √
 *   5. 人体感应检测：检测到人体时，PD7输出高电平并上传HMI √
 *     连续50次未检测到人体后确认离开，PD7输出低电平，取消报警
 *   6. 触摸按键检测：两路触摸模块(PB3/PB4)按下触发标志 √
 *     主循环中通过串口屏上传触发状态
 *
 *   四、云平台onenet接入
 *   每约 5 秒向 OneNET 上传一次数据，包含：温度、湿度、光照、CO₂、雨量、浊度、天气标志、水泵状态、挡板状态
 *     
 *   五、AI网站实时监控
 *   1.实时监测：温湿度、光照、CO₂、雨量等环境数据，带 24 小时趋势图
 *   2.视频监控：支持摄像头流接入，可截图、下载，适配多代理加载
 *   3.AI 分析：自动生成每日 / 每周植物状态报告，可导出存档
 *   4.生长记录：记录生长信息，支持上传照片、查看历史
 *   5.AI 助手：植物养护问答，结合监测数据给出专业建议
 *   6.植物管理：添加植物信息，AI 生成百科介绍，本地存储
 * ========================================================= */

#include "debug.h"
#include "bh1750.h"
#include "dht11.h"
#include "OLED.h"
#include "duoji.h"
#include "usart.h"
#include "esp8266.h"
#include "onenet.h"
#include "JW01.h"
#include "rain.h"
#include "adcx.h"
#include "zhuodu.h"
#include "body_hw.h"  // 人体红外感应模块 头文件
#include "touch.h"    // 触摸按键模块 头文件
#include "waterhigh.h"  // 水位检测模块 头文件

/* =========================================================
 *  宏定义配置
 * ========================================================= */
// 舵机角度对应高电平时间
#define SERVO_0DEG    500
#define SERVO_90DEG   1500
#define SERVO_180DEG  2500

// 光照阈值配置
#define LIGHT_HIGH    500
#define LIGHT_LOW     200

// 雨水检测阈值等级
#define RAIN_THRESHOLD_NONE    50
#define RAIN_THRESHOLD_LIGHT   200//小雨原1000
#define RAIN_THRESHOLD_HEAVY   3000

// 浊度换水阈值 单位NTU
#define TS_CHANGE_THRESHOLD    500

// 温湿度报警阈值
#define TEMP_THRESHOLD    35    // 温度报警阈值（℃）
#define HUMI_THRESHOLD    60    // 湿度报警阈值（%）

// 雨天自动关盖等级阈值
#define RAIN_AUTO_CLOSE_LEVEL  2

// 模式切换指令定义
#define CMD_AUTO_MODE    '6'    // 自动模式指令
#define CMD_MANUAL_MODE  '9'    // 手动模式指令

/* ---- 水位自动补水/防溢出阈值 ---- */
#define WATER_AUTO_FILL_LOW_PCT   20
#define WATER_AUTO_FILL_HIGH_PCT  85
/* 换水保护：水位原始ADC值 <= 该值时停止排水 */
#define WATER_STOP_DRAIN_RAW      300

/* ---- 舵机优先级配置 ---- */
#define SERVO_PRIO_NORMAL  0
#define SERVO_PRIO_RAIN    1

/* ---- 人体感应消抖：连续N次未检测到确认离开 ---- */
#define BODY_NO_DETECT_LIMIT  50

/* =========================================================
 *  全局变量定义
 * ========================================================= */
// 环境传感器采集数据
int temp = 0, humi = 0;
u16 light = 0;
uint16_t CO2 = 0;
uint16_t value = 0;
float ts_data = 0;
uint8_t body_detected = 0;  // 人体检测状态标志
uint16_t water_level = 0;   // 水位ADC原始值
uint8_t  water_level_pct = 0; // 水位百分比（0-100）

// 执行设备标志位
int ledflag = 0, fanflag = 0;
int weather_flag = 0;      // 天气标志 1=下雨，0=晴天
int pump_flag = 0;         // 水泵标志 1=启动 0=停止
int close_flag = 0;        // 盖子状态 1=关闭(0度) 0=打开(180度)
uint8_t rainFlag = 0;      // 下雨标志
uint8_t rainLevel = 0;     // 下雨等级

// 系统模式标志 0=手动模式 1=自动模式
uint8_t system_mode = 1;

// 自动模式换水状态标志 0=未换水 1=正在换水
uint8_t auto_water_change_flag = 0;

uint8_t auto_water_fill_flag  = 0;   // 自动补水标志
uint8_t servo_current_prio    = SERVO_PRIO_NORMAL;
uint8_t body_hmi_state        = 0;   // 0=无人  1=有人
uint8_t body_no_detect_count  = 0;   // 连续未检测到人体次数
uint8_t touch1_hmi_flag       = 0;
uint8_t touch2_hmi_flag       = 0;

// OneNET数据上传定时器
unsigned short timeCount = 0;
unsigned char *dataPtr = NULL;

/* =========================================================
 *  触摸按键模块处理函数
 * ========================================================= */
/**
 * @brief  触摸模块处理逻辑（支持双路触摸）
 * @param  无
 * @retval 无
 * @note   触摸模块1 PB3 按下时设置HMI上传标志
 *         触摸模块2 PB4 按下时设置HMI上传标志
 */
static void Touch_Sensor_Process(void)
{
    static uint8_t last_touch1_state = 0;
    static uint8_t last_touch2_state = 0;
    uint8_t current_touch1_state = Touch_IsPressed(TOUCH_MODULE_1);
    uint8_t current_touch2_state;

    if(current_touch1_state == 1 && last_touch1_state == 0)
    {
        touch1_hmi_flag = 1;
        printf("[Touch1] PRESSED -> HMI flag set\r\n");
    }
    else { touch1_hmi_flag = 0; }
    last_touch1_state = current_touch1_state;

    current_touch2_state = Touch_IsPressed(TOUCH_MODULE_2);
    if(current_touch2_state == 1 && last_touch2_state == 0)
    {
        touch2_hmi_flag = 1;
        printf("[Touch2] PRESSED -> HMI flag set\r\n");
    }
    else { touch2_hmi_flag = 0; }
    last_touch2_state = current_touch2_state;
}

/* =========================================================
 *  雨水检测逻辑
 * ========================================================= */
// 根据雨水检测值更新下雨标志和等级
static void Rain_UpdateFlag(uint16_t rainValue)
{
#if MODE
    if(rainValue < RAIN_THRESHOLD_NONE)
    {
        rainFlag  = 0;
        rainLevel = 0;
    }
    else if(rainValue < RAIN_THRESHOLD_LIGHT)
    {
        rainFlag  = 1;
        rainLevel = 1;
    }
    else if(rainValue < RAIN_THRESHOLD_HEAVY)
    {
        rainFlag  = 1;
        rainLevel = 2;
    }
    else
    {
        rainFlag  = 1;
        rainLevel = 3;
    }
#else
    rainFlag  = (uint8_t)rainValue;
    rainLevel = (uint8_t)rainValue;
#endif
}

// 获取下雨等级字符串描述
static const char* Rain_GetLevelStr(void)
{
#if MODE
    switch(rainLevel)
    {
        case 0:  return "No Rain ";
        case 1:  return "Light   ";
        case 2:  return "Moderate";
        case 3:  return "Heavy   ";
        default: return "Unknown ";
    }
#else
    return rainFlag ? "Raining " : "No Rain ";
#endif
}

/* =========================================================
 *  舵机控制函数
 * ========================================================= */
// 设置舵机角度（输入高电平微秒数）
void Servo_SetAngle(u16 high_us)
{
    u8 i;
    for(i = 0; i < 20; i++)
    {
        GPIO_SetBits(GPIOC, GPIO_Pin_2);
        Delay_Us(high_us);
        GPIO_ResetBits(GPIOC, GPIO_Pin_2);
        Delay_Us(20000 - high_us);
    }
}

static uint8_t Servo_SetWithPriority(u16 angle_us, uint8_t prio)
{
    if(prio >= servo_current_prio)
    {
        servo_current_prio = prio;
        Servo_SetAngle(angle_us);
        return 1;
    }
    printf("[Servo] BLOCKED: prio=%d < current=%d, angle=%dus rejected\r\n",
           prio, servo_current_prio, angle_us);
    return 0;
}

static void Servo_ReleasePriority(uint8_t prio)
{
    if(prio >= servo_current_prio)
    {
        printf("[Servo] Priority=%d released -> reset to NORMAL\r\n", prio);
        servo_current_prio = SERVO_PRIO_NORMAL;
    }
}

/* =========================================================
 *  串口屏通讯函数
 * ========================================================= */
// 串口屏发送字符串数据
void HMI_send_string(char* name, char* showdata)
{
    UsartPrintf(UART8, "%s=\"%s\"\xff\xff\xff", name, showdata);
}

// 串口屏发送数字数据
void HMI_send_number(char* name, int num)
{
    UsartPrintf(UART8, "%s=%d\xff\xff\xff", name, num);
}

// 串口屏发送浮点数（放大100倍传输）
void HMI_send_float(char* name, float num)
{
    UsartPrintf(UART8, "%s=%d\xff\xff\xff", name, (int)(num * 100));
}

/* =========================================================
 *  串口屏指令处理
 * ========================================================= */
static void HMI_Process(void)
{
    if(UART8_RX_FLAG == 0) return;

    printf("HMI recv: 0x%02X\r\n", UART8_RX_BUF[0]);

    // 模式切换指令
    if(UART8_RX_BUF[0] == CMD_AUTO_MODE)  // 指令'6' 切换自动模式
    {
        system_mode = 1;  // 切换自动模式
        printf(">>> Switch to AUTO mode <<<\r\n");
        OLED_ShowString(4, 1, "Mode:AUTO       ");
    }
    else if(UART8_RX_BUF[0] == CMD_MANUAL_MODE)  // 指令'9' 切换手动模式
    {
        system_mode = 0;  // 切换手动模式
        printf(">>> Switch to MANUAL mode <<<\r\n");
        OLED_ShowString(4, 1, "Mode:MANUAL     ");

        // 切换手动模式时 停止自动换水
        auto_water_change_flag = 0;
        GPIO_SetBits(GPIOD, GPIO_Pin_2);   // 关闭注水阀
        GPIO_SetBits(GPIOD, GPIO_Pin_3);   // 关闭排水阀
    }
    // 指令'1' 水泵控制 - 进水阀+排水阀同时切换
    else if(UART8_RX_BUF[0] == '1')
    {
        if(pump_flag == 0)
        {
            pump_flag = 1;
            GPIO_ResetBits(GPIOD, GPIO_Pin_2);  // 进水开
            GPIO_ResetBits(GPIOD, GPIO_Pin_3);  // 排水开
            printf("Manual: Both pumps ON\r\n");
        }
        else
        {
            pump_flag = 0;
            GPIO_SetBits(GPIOD, GPIO_Pin_2);    // 进水关
            GPIO_SetBits(GPIOD, GPIO_Pin_3);    // 排水关
            printf("Manual: Both pumps OFF\r\n");
        }
    }
    // 指令'2' 盖子状态控制
    else if(UART8_RX_BUF[0] == '2')
    {
        if(GPIO_ReadOutputDataBit(GPIOD, GPIO_Pin_11))
        {
            GPIO_ResetBits(GPIOD, GPIO_Pin_11);
            printf("PD11 LOW\r\n");
            close_flag = 0;
        }
        else
        {
            GPIO_SetBits(GPIOD, GPIO_Pin_11);
            printf("PD11 HIGH\r\n");
            close_flag = 1;
        }
    }

    // 清空接收缓冲区
    UART8_RX_CNT  = 0;
    UART8_RX_FLAG = 0;
}

/* =========================================================
 *  人体红外感应处理函数
 * ========================================================= */
static void Body_Sensor_Process(void)
{
    body_detected = BODY_HW_GetData();
    if(body_detected == 1)
    {
        body_no_detect_count = 0;
        if(body_hmi_state == 0)
        {
            body_hmi_state = 1;
            GPIO_SetBits(GPIOD, GPIO_Pin_7);
            printf("[Body] Human DETECTED! PD7 HIGH\r\n");
            printf("[Body] HMI state -> 1 (person present)\r\n");
        }
    }
    else
    {
        if(body_hmi_state == 1)
        {
            body_no_detect_count++;
            if(body_no_detect_count >= BODY_NO_DETECT_LIMIT)
            {
                body_no_detect_count = 0;
                body_hmi_state = 0;
                GPIO_ResetBits(GPIOD, GPIO_Pin_7);
                printf("[Body] Human GONE (confirmed after %d no-detect cycles). PD7 LOW\r\n",
                       BODY_NO_DETECT_LIMIT);
                printf("[Body] HMI state -> 0 (no person)\r\n");
            }
            else if(body_no_detect_count % 10 == 0)
            {
                printf("[Body] No-detect count: %d/%d (debouncing)\r\n",
                       body_no_detect_count, BODY_NO_DETECT_LIMIT);
            }
        }
    }
}

/* =========================================================
 *  手动模式逻辑
 * ========================================================= */
static void Manual_Mode_Control(void)
{
    // 手动模式根据PD11状态控制盖子
    if(GPIO_ReadOutputDataBit(GPIOD, GPIO_Pin_11))
    {
        Servo_SetAngle(SERVO_0DEG);   // 关闭位置
    }
    else
    {
        Servo_SetAngle(SERVO_180DEG); // 打开位置
    }

    // 手动模式水泵控制，由HMI_Process()实现
}

/* =========================================================
 *  自动模式逻辑
 * ========================================================= */
static void Auto_Mode_Control(void)
{
    int ts_int = (int)ts_data;

    /* ---- 任务1：自动换水（带低水位保护）----
     * 规则：浊度>1000双泵开；水位>2000只排水；同时双泵开->浊度恢复关进水->水位恢复全关 */
    {
        static uint8_t last_pump_state = 0xFF;
        uint8_t turbidity_high = (ts_int > 1000);
        uint8_t level_high     = (water_level > 2000);
        uint8_t pump_state;

        if     (turbidity_high && level_high)  pump_state = 3;
        else if(turbidity_high)                pump_state = 1;
        else if(level_high)                    pump_state = 2;
        else                                   pump_state = 0;

        if(pump_state != last_pump_state)
        {
            switch(pump_state)
            {
                case 0:
                    GPIO_SetBits(GPIOD, GPIO_Pin_2);
                    GPIO_SetBits(GPIOD, GPIO_Pin_3);
                    pump_flag = 0;
                    printf("[AUTO] All normal - Both pumps OFF\r\n");
                    break;
                case 1:
                    GPIO_ResetBits(GPIOD, GPIO_Pin_2);
                    GPIO_ResetBits(GPIOD, GPIO_Pin_3);
                    pump_flag = 1;
                    printf("[AUTO] error:NTU over!!!\r\n");
                    break;
                case 2:
                    GPIO_SetBits(GPIOD, GPIO_Pin_2);    // 进水关
                    GPIO_ResetBits(GPIOD, GPIO_Pin_3);  // 排水开
                    pump_flag = 1;
                    printf("[AUTO] error:Water level over!\r\n");
                    break;
                case 3:
                    GPIO_ResetBits(GPIOD, GPIO_Pin_2);
                    GPIO_ResetBits(GPIOD, GPIO_Pin_3);
                    pump_flag = 1;
                    printf("[AUTO] error:NTU over!!! & Level high!\r\n");
                    break;
            }
            last_pump_state = pump_state;
        }
        // 需求3：state3->浊度恢复->state2(只排水)->水位恢复->state0，自动满足
    }

    /* ---- 任务3：雨天自动关盖（带优先级控制）----
     * 下雨优先级 > 普通优先级
     * 达到下雨等级时抢占最高优先级，关闭舵机(0度)
     * 雨停后释放优先级，舵机恢复打开(180度) */
    if(rainLevel >= RAIN_AUTO_CLOSE_LEVEL)
    {
        if(close_flag == 0)
        {
            close_flag = 1;
            printf("[AUTO] Servo: Rain level=%d -> CLOSE (prio=%d)\r\n",
                   rainLevel, SERVO_PRIO_RAIN);
        }
        Servo_SetWithPriority(SERVO_0DEG, SERVO_PRIO_RAIN);
    }
    else
    {
        if(close_flag == 1)
        {
            close_flag = 0;
            printf("[AUTO] Rain stopped -> releasing servo priority\r\n");
            Servo_ReleasePriority(SERVO_PRIO_RAIN);
        }
        Servo_SetWithPriority(SERVO_180DEG, SERVO_PRIO_NORMAL);
    }

    /* ---- 任务4：温湿度报警（红色LED PD4）---- */
    if(temp >= TEMP_THRESHOLD || humi >= HUMI_THRESHOLD)
    {
        GPIO_SetBits(GPIOD, GPIO_Pin_4);
        if(ledflag == 0)
        {
            ledflag = 1;
            printf("[AUTO] RED LED ON - Temp=%dC Humi=%d%% (T>=%d or H>=%d)\r\n",
                   temp, humi, TEMP_THRESHOLD, HUMI_THRESHOLD);
        }
    }
    else
    {
        GPIO_ResetBits(GPIOD, GPIO_Pin_4);
        if(ledflag == 1)
        {
            ledflag = 0;
            printf("[AUTO] RED LED OFF - Temp=%dC Humi=%d%% (Normal)\r\n", temp, humi);
        }
    }
}

/* =========================================================
 *  传感器读取与显示
 * ========================================================= */
static void Sensor_Read_And_Display(void)
{
    DHT11_DataTypedef dht11_data;
    char oled_buf[32];

    // ---- 读取各类传感器数据 ----
    light = bh_data_read();

    if(DHT11_ReadData(&dht11_data) == 0)
    {
        temp = dht11_data.temperature_int;
        humi = dht11_data.humidity_int;
    }

    CO2GetData(&CO2);

    value = RAIN_GetData();
    Rain_UpdateFlag(value);

    ts_data = TS_GetData();
    if(ts_data < 0) ts_data = 0;

    // ---- 水位读取 ----
    water_level = WATER_GetData();
    water_level_pct = WATER_GetLevel(water_level);

    // 数据转换 用于串口打印
    int ts_int = (int)ts_data;               // 浊度整数部分
    int ts_dec = (int)(ts_data * 10) % 10;   // 一位小数

    // ---- 串口打印数据 ----
    printf("Lux:%d  Temp:%d C  Humi:%d%%  CO2:%d ppm  Body:%d\r\n",
           light, temp, humi, CO2, body_detected);
#if MODE
    printf("Rain raw:%d  Flag:%d(1=rain)  Level:%d(0=none,1=light,2=mid,3=heavy)\r\n",
           value, rainFlag, rainLevel);
#else
    printf("Rain Flag:%d(1=rain 0=no rain)\r\n", rainFlag);
#endif

    // 浊度状态打印
    if(ts_int >= TS_CHANGE_THRESHOLD)
        printf("Turbidity:%d.%d NTU  [!!! NeedChange !!!]\r\n", ts_int, ts_dec);
    else
        printf("Turbidity:%d.%d NTU  [OK]\r\n", ts_int, ts_dec);

    // 水位状态打印
    printf("Water Level raw:%d  pct:%d%%", water_level, water_level_pct);
    if(water_level >= WATER_OVER_THRESHOLD)
        printf("  [!!! water over !!!]\r\n");
    else
        printf("  [OK]\r\n");

    // ---- OLED屏幕显示数据 ----
    sprintf(oled_buf, "T:%dC H:%d%%     ", temp, humi);
    OLED_ShowString(1, 1, oled_buf);

    sprintf(oled_buf, "Lux:%d         ", light);
    OLED_ShowString(2, 1, oled_buf);

    sprintf(oled_buf, "CO2:%dppm      ", CO2);
    OLED_ShowString(3, 1, oled_buf);

    // 更新天气状态标志
    if(rainFlag)
        weather_flag = 1;  // 下雨
    else
        weather_flag = 0;  // 晴天

    // 水位溢出提示显示
    if(water_level >= WATER_OVER_THRESHOLD)
    {
        OLED_ShowString(4, 1, "water over      ");
    }
    // OLED显示模式与浊度状态
    else if(system_mode == 1)
    {
        OLED_ShowString(4, 1, "Mode:AUTO       ");
    }
    else
    {
        if(ts_int >= TS_CHANGE_THRESHOLD)
            OLED_ShowString(4, 1, "NeedChange!     ");
        else
        {
            sprintf(oled_buf, "TS:%dNTU        ", ts_int);
            OLED_ShowString(4, 1, oled_buf);
        }
    }

    // ---- 串口屏数据上传 ----
    HMI_send_number("page1.n0.val", light);
    HMI_send_number("page1.n1.val", temp);
    HMI_send_number("page1.n2.val", humi);
    HMI_send_number("page11.n0.val", CO2);
    HMI_send_float("page11.x0.val", ts_data);
    HMI_send_number("page11.n2.val", value);

    // ---- 人体感应状态上传 ----
    if(body_hmi_state == 1)
    {
        HMI_send_number("page1.body.val", 1);
        printf("[HMI] Body state=1 (person) -> sent to HMI\r\n");
    }
    else
    {
        HMI_send_number("page1.body.val", 0);
        printf("[HMI] Body state=0 (no person) -> sent to HMI\r\n");
    }

    // ---- 触摸按键状态上传 ----
    if(touch1_hmi_flag)
    {
        HMI_send_number("page1.touch1.val", 1);
        printf("[HMI] Touch1 triggered -> sent to HMI\r\n");
    }
    if(touch2_hmi_flag)
    {
        HMI_send_number("page1.touch2.val", 1);
        printf("[HMI] Touch2 triggered -> sent to HMI\r\n");
    }
}

/* =========================================================
 *  主函数
 * ========================================================= */
int main(void)
{
    // ---- 系统初始化 ----
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    SystemCoreClockUpdate();
    Delay_Init();

    // 串口初始化
    USART_Printf_Init(115200);
    Uart8_Init(115200);
    printf("System Start\r\n");

    // OLED初始化
    OLED_Init();
    OLED_ShowString(1, 1, "OLED OK");
    printf("OLED OK\r\n");
    Delay_Ms(500);

    // ---- GPIO初始化 ----
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    // 舵机控制端口 PC2
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    // PD10 PD11 PD2 PD3 PD4 PD7 输出初始化
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    GPIO_ResetBits(GPIOD, GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_4 | GPIO_Pin_7);  // 初始低电平
    GPIO_SetBits(GPIOD, GPIO_Pin_2 | GPIO_Pin_3);  // 初始高电平 阀门关闭

    // ---- 外设初始化 ----
    TIM2_PWM_Init();
    GPIO_Init_PWM();
    printf("duoji OK\r\n");

    BH1750_Init();
    Delay_Ms(200);
    printf("BH1750 OK\r\n");

    DHT11_Init();
    printf("DHT11 OK\r\n");

    Uart4_Init(9600);
    printf("JW01 OK\r\n");

    RAIN_Init();
    printf("Rain Sensor OK\r\n");

    TS_Init();
    printf("Turbidity Sensor OK\r\n");

    WATER_Init();
    printf("Water Level Sensor OK\r\n");

    // 人体感应模块初始化
    BODY_HW_Init();
    printf("Body Sensor OK\r\n");

    // 触摸按键模块初始化
    Touch_Init();
    Delay_Ms(500);  // TTP223模块上电延时0.5s
    printf("Touch Sensor OK\r\n");

    // ---- ESP8266与OneNET初始化 ----
    OLED_ShowString(2, 1, "8266 Init...");
    ESP8266_Init();
    OLED_ShowString(2, 1, "8266 OK     ");
    printf("ESP8266 OK\r\n");
    Delay_Ms(500);

    OLED_ShowString(3, 1, "OneNET ing..");
    printf("Connecting to OneNET...\r\n");

    while(OneNet_DevLink())
    {
        OLED_ShowString(3, 1, "OneNET FAIL ");
        printf("OneNET connecting...\r\n");
        Delay_Ms(500);
        OLED_ShowString(3, 1, "OneNET ing..");
        Delay_Ms(500);
    }

    OLED_ShowString(3, 1, "OneNET OK   ");
    printf("OneNET OK\r\n");
    Delay_Ms(1000);

    OneNET_Subscribe();
    printf("Subscribe Done\r\n");

    OLED_Clear();

    // 系统启动提示
    printf(">>> System start in MANUAL mode <<<\r\n");
    OLED_ShowString(4, 1, "Mode:MANUAL     ");

    // 初始舵机设置180度，开盖状态
    Servo_SetAngle(SERVO_180DEG);
    printf("Servo initialized to 180 deg (Open)\r\n");

    /* =========================================================
     *  主循环
     * ========================================================= */
    while(1)
    {
        // 1. 串口屏指令处理（模式切换、手动控制）
        HMI_Process();

        // 2. 传感器数据读取与显示
        Sensor_Read_And_Display();

        // 3. 人体感应检测，有人/无人判断
        Body_Sensor_Process();

        // 4. 触摸按键检测，不受模式影响
        Touch_Sensor_Process();

        // 5. 根据当前模式执行对应控制逻辑
        if(system_mode == 0)
        {
            // 手动模式
            Manual_Mode_Control();
        }
        else
        {
            // 自动模式
            Auto_Mode_Control();
        }

        // 6. 定时上传数据到OneNET 每5秒上传一次
        timeCount++;
        if(timeCount >= 10)
        {
            timeCount = 0;
            OneNet_SendData();
            printf("Data uploaded\r\n");
        }

        // 7. 接收OneNET平台下发指令
        dataPtr = ESP8266_GetIPD(0);
        if(dataPtr != NULL)
            OneNet_RevPro(dataPtr);

        // 8. 延时500ms 控制循环频率
        Delay_Ms(500);
    }
}