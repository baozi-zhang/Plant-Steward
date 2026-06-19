#define PWM_PERIOD 20000 //PWM周期为20ms
#define PWM_MIN 500    // 最大脉宽为2.5ms (2500us)
#define PWM_MAX 2500    // 最大脉宽为2.5ms (2500us)

// 初始化TIM2以生成PWM信号
void TIM2_PWM_Init(void);

// 初始化GPIO以输出PWM信号
void GPIO_Init_PWM(void);

//GPIOC, GPIO_Pin_2是舵机