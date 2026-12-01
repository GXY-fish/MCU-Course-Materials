# STM32 F103 全部实验重点整理（复习手册）

> 覆盖：基准工程 / 串口电子钟 / GPIO流水灯 / 独立按键 / 串口通信 / 定时器 / OLED / DAC / ADC / 大作业（串口计算器）
> 适用于：期末复习、实验考试、大作业开发
> 整理日期：2026-08-31

---

## 目录

1. [工程基础框架](#1-工程基础框架)
2. [串口通信（USART）](#2-串口通信usart)
3. [GPIO 输出：流水灯](#3-gpio-输出流水灯)
4. [GPIO 输入：独立按键](#4-gpio-输入独立按键)
5. [定时器（重点中的重点）](#5-定时器重点中的重点)
6. [OLED 显示实验](#6-oled-显示实验)
7. [DAC 实验（数字→模拟）](#7-dac-实验数字模拟)
8. [ADC 实验（模拟→数字）](#8-adc-实验模拟数字)
9. [大作业：串口计算器](#9-大作业串口计算器)
10. [速查表汇总](#10-速查表汇总)

---

## 1. 工程基础框架

### 1.1 工程目录结构

```
Product/                工程根目录（含 Keil 工程 .uvprojx）
├── App/                应用层
│   ├── Main/           Main.c（入口）
│   └── ...             各应用模块
├── HW/                 硬件驱动层
│   ├── GPIO/ UART/ Timer/ DAC/ ADC/ OLED/ ...
├── FWLib/              标准外设库（stm32f10x_xxx.c/h）
├── CMSIS/              内核支持（startup、system_stm32f10x）
└── 输出文件夹/         编译产物（.hex）
```

### 1.2 关键文件

| 文件 | 作用 |
|:---|:---|
| `Main.c` | InitHardware + InitSoftware + while(1) 主循环 |
| `DataType.h` | 类型重定义：u8/u16/u32、i8/i16/i32 |
| `stm32f10x_conf.h` | 外设头文件总集合（include 哪些外设库） |
| `stm32f10x_it.c` | 中断服务函数（也可放各模块内） |

### 1.3 时钟树（必背）

```
HSE 8MHz ──PLL×9──> SYSCLK 72MHz
                        ├──> AHB 72MHz
                        │      ├──> APB1 36MHz（低速外设）
                        │      │     TIM2/3/4/5、DAC、USART2~5、I2C、SPI2/3
                        │      └──> APB2 72MHz（高速外设）
                        │            TIM1、ADC、GPIO、USART1、SPI1
                        └──> SysTick 72MHz（内核滴答，24位）
```

**⚠️ 定时器时钟陷阱**：APB1 预分频=2 时，TIM2~5 的实际时钟 = 36MHz×2 = **72MHz**（定时器内部自动×2）。

### 1.4 程序框架

```c
int main(void)
{
    InitHardware();   // 硬件初始化：时钟、GPIO、串口、定时器、OLED...
    InitSoftware();   // 软件初始化：队列、标志、变量
    while(1)
    {
        // 任务调度：靠定时器中断置标志，主循环轮询
        if (Get2msFlag())  { Clr2msFlag();  Proc2msTask();  }
        if (Get10msFlag()) { Clr10msFlag(); Proc10msTask(); }
        if (Get1SecFlag()) { Clr1SecFlag(); Proc1SecTask(); }
    }
}
```

**软计数器模式**：中断里累加计数、置标志；主循环查标志、执行任务。中断只做最轻量的活。

---

## 2. 串口通信（USART）

### 2.1 基本配置（USART1）

| 项目 | 值 |
|:---|:---|
| 引脚 | PA9=TX（复用推挽 AF_PP）、PA10=RX（浮空输入 IN_FLOATING） |
| 总线 | APB2（72MHz） |
| 波特率 | 9600 或 115200 |
| 帧格式 | 起始位1 + 数据8 + 停止位1（无校验） |

### 2.2 配置步骤（顺序固定）

```c
// 1. 开时钟
RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);
// 2. 配 GPIO
GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_9;
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;      // TX
GPIO_Init(GPIOA, &GPIO_InitStructure);
GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_10;
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; // RX
GPIO_Init(GPIOA, &GPIO_InitStructure);
// 3. 配串口参数
USART_InitStructure.USART_BaudRate            = 9600;
USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
USART_InitStructure.USART_StopBits            = USART_StopBits_1;
USART_InitStructure.USART_Parity              = USART_Parity_No;
USART_InitStructure.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;
USART_Init(USART1, &USART_InitStructure);
// 4. 开接收中断 + NVIC
USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
NVIC_Init(&NVIC_InitStructure);
// 5. 使能串口
USART_Cmd(USART1, ENABLE);
```

### 2.3 收发实现

- **发送**：`USART_SendData(USART1, ch)` + 等待 `USART_GetFlagStatus(USART1, USART_FLAG_TC)`（发送完成标志）
- **接收中断**：

```c
void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        u8 ch = USART_ReceiveData(USART1);  // 读数据自动清 RXNE
        // 存入接收缓冲队列；收到 '\n' 判定一帧结束
    }
}
```

- **波特率公式**：`波特率 = 72MHz / (16 × USARTDIV)`

### 2.4 上位机通信协议（大作业基础）

```
帧格式：[帧头][模块ID][命令ID][数据...][校验和]
```

- `MODULE_SYS = 0x01`、`MODULE_WAVE = 0x71`
- `PackData()` 打包 / `UnPackData()` 解包 / 校验和（累加取低字节）
- 固定长度帧 + 帧头识别 + 长度字段是协议设计三要素

---

## 3. GPIO 输出：流水灯

### 3.1 GPIO 基础

- 端口 GPIOA/B/C，每组 16 个引脚（0~15）
- 输出模式：**推挽输出 Out_PP**（强拉强放，常用）/ 开漏输出 Open_Drain
- 输入模式：浮空 In_Floating / 上拉 IPU / 下拉 IPD / 模拟 AIN
- 速度：GPIO_Speed_50MHz / 2MHz

### 3.2 配置模板

```c
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOx, ENABLE);
GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_0 | GPIO_Pin_1;  // 可多引脚或
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
GPIO_Init(GPIOx, &GPIO_InitStructure);
```

### 3.3 点亮/熄灭操作

| 操作 | 函数 |
|:---|:---|
| 置高 | `GPIO_SetBits(GPIOx, GPIO_Pin_x)` |
| 置低 | `GPIO_ResetBits(GPIOx, GPIO_Pin_x)` |
| 写一位 | `GPIO_WriteBit(GPIOx, pin, Bit_SET/RESET)` |
| 整组赋值 | `GPIO_Write(GPIOx, value)` |

### 3.4 流水灯三种算法

```c
// 方式1：整组赋值 + 移位循环
u8 v = 0x01;
while(1) { GPIO_Write(GPIOx, v); v = (v<<1) | (v>>7); Delay_ms(200); }

// 方式2：位操作
for(i=0;i<8;i++){ GPIO_WriteBit(GPIOx, pin<<i, Bit_SET); Delay; GPIO_WriteBit(...Bit_RESET); }

// 方式3：查表法（状态数组 LED_State[]）
```

---

## 4. GPIO 输入：独立按键

### 4.1 按键电路

- 独立按键一端接 GPIO，一端接 GND → 配 **上拉输入 IPU**，按下=低电平（0），松开=高电平（1）

### 4.2 检测要点

- 读键：`GPIO_ReadInputDataBit(GPIOx, GPIO_Pin_x)`
- **软件消抖**：检测到变化后延时 10~20ms 再确认（机械抖动 ~5-10ms）
- **边沿检测**：记录上次状态，检测"1→0"为按下沿（只触发一次）

### 4.3 按键状态机

```
空闲 →(按下)→ 按下抖动 →(10ms后仍按下)→ 稳定按下 →(释放)→ 释放抖动 →(确认释放)→ 空闲
```

进阶：单击/长按/双击（用计时区分按下时长）、组合键（多键同时检测）

---

## 5. 定时器（重点中的重点）

### 5.1 定时器家族

| 类型 | 定时器 | 特点 |
|:---|:---|:---|
| 高级 | TIM1 / TIM8 | 互补输出、死区、刹车，APB2 |
| 通用 | **TIM2/3/4/5** | 时基 + 输入捕获 + 输出比较，APB1（×2=72MHz） |
| 基本 | TIM6 / TIM7 | 仅定时功能 |
| 内核 | SysTick | 24位滴答，用于延时 |

### 5.2 通用定时器内部结构

```
时钟源(72MHz) → PSC预分频器 → CNT计数器 → ARR自动重装
                                     ↓ 相等时
                               UEV更新事件 → DIER中断使能 → NVIC → ISR
```

### 5.3 核心公式（必背！）

```
定时时间 T = (PSC+1) × (ARR+1) / 时钟频率

例：72MHz，PSC=71，ARR=999
T = (71+1)×(999+1)/72,000,000 = 72×1000/72M = 1ms
```

### 5.4 本实验配置（双定时器）

| 定时器 | PSC | ARR | 周期 | 用途 |
|:---|:---|:---|:---|:---|
| TIM2 | 71 | 999 | 1ms | 软计数器 → 2ms 标志 |
| TIM5 | 35999 | 999 | **500ms**（教材写1s，存疑！） | 1s 标志 |
| TIM4（作业） | 71 | 9999 | 10ms | 10ms 任务 |

**TIM5 修正**：教材 (35999,999) 实际 = 36000×1000/72M = 500ms。若要真 1s：PSC=7199, ARR=9999（7200×10000/72M=1s）。

### 5.5 8 个核心寄存器

| 寄存器 | 作用 |
|:---|:---|
| CR1 | 控制：计数使能、方向 |
| DIER | 中断使能（UEI 更新中断） |
| SR | 状态标志（UIF 更新标志） |
| EGR | 事件产生（UG 软件触发更新） |
| CNT | 计数器当前值 |
| PSC | 预分频值 |
| ARR | 自动重装值 |
| CCR | 捕获/比较值（输入捕获/输出比较用） |

### 5.6 固件库配置五步

```c
// 1. 开时钟
RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
// 2. 时基初始化
TIM_TimeBaseStructure.TIM_Period        = 999;      // ARR
TIM_TimeBaseStructure.TIM_Prescaler     = 71;       // PSC
TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
TIM_TimeBaseStructure.TIM_CounterMode   = TIM_CounterMode_Up;
TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
// 3. 开更新中断
TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
// 4. NVIC（抢占优先级/子优先级）
NVIC_InitStructure.NVIC_IRQChannel                   = TIM2_IRQn;
NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 2;
NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
NVIC_Init(&NVIC_InitStructure);
// 5. 启动定时器
TIM_Cmd(TIM2, ENABLE);
```

### 5.7 中断处理（软计数器）

```c
void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)
    {
        TIM_ClearITPendingBit(TIM2, TIM_FLAG_Update);  // ★必须清标志！
        s_iCnt2ms++;
        if (s_iCnt2ms >= 2) { s_iCnt2ms = 0; s_b2msFlag = TRUE; }  // 1ms×2=2ms
    }
}

void TIM5_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM5, TIM_IT_Update) != RESET)
    {
        TIM_ClearITPendingBit(TIM5, TIM_FLAG_Update);
        s_b1SecFlag = TRUE;   // 直接置 1s 标志
    }
}
```

### 5.8 5 个易错点（考试常考）

1. **忘开 RCC 时钟** → 寄存器写不进，定时器不工作
2. **忘配 NVIC** → 中断不响应（中断使能了但 CPU 不处理）
3. **忘清 UIF 标志** → 一直进中断（死循环）
4. **PSC/ARR 算错** → 周期不对（先算公式再填数）
5. **ISR 函数名写错** → 必须精确匹配 `TIM2_IRQHandler`（启动文件里写死的名字）

### 5.9 课后作业：TIM4 配 10ms

```c
// Timer.h 加声明
void ConfigTimer4(u16 arr, u16 psc);
u8   Get10msFlag(void);
void Clr10msFlag(void);

// Timer.c
static u8 s_b10msFlag = FALSE;

void ConfigTimer4(u16 arr, u16 psc)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
    TIM_TimeBaseStructure.TIM_Period        = arr;
    TIM_TimeBaseStructure.TIM_Prescaler     = psc;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode   = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);
    TIM_ITConfig(TIM4, TIM_IT_Update, ENABLE);
    NVIC_InitStructure.NVIC_IRQChannel                   = TIM4_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 4;  // 与TIM2/5错开
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 4;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    TIM_Cmd(TIM4, ENABLE);
}

void TIM4_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM4, TIM_IT_Update) != RESET)
    {
        TIM_ClearITPendingBit(TIM4, TIM_FLAG_Update);
        s_b10msFlag = TRUE;
    }
}

u8 Get10msFlag(void){ return s_b10msFlag; }
void Clr10msFlag(void){ s_b10msFlag = FALSE; }

// Main.c 调用：ConfigTimer4(9999, 71);  // (71+1)×(9999+1)/72M = 10ms
// 主循环加 Proc10msTask
```

---

## 6. OLED 显示实验

### 6.1 硬件

- SSD1306 驱动，128×64 像素，模拟 SPI 接口（DIN 数据、CLK 时钟）
- SPI 只有写方向（DIN 无 MISO/MOSI 之分）→ 无法回读 → 必须软件维护显存

### 6.2 8 个 API

| 函数 | 功能 |
|:---|:---|
| `InitOLED()` | 初始化（GPIO + 寄存器配置） |
| `OLEDDisplayOn()/Off()` | 开/关显示 |
| `OLEDClear()` | 清显存（清数组） |
| `OLEDRefreshGRAM()` | 把显存数组刷到屏幕 ★ |
| `OLEDShowChar(x,y,ch)` | 显示字符 |
| `OLEDShowNum(...)` | 显示数字 |
| `OLEDShowString(x,y,str)` | 显示字符串 |

### 6.3 驱动内核要点

- **OLEDWriteByte**：模拟 SPI 时序逐位写字节（CLK 拉高拉低 + DIN 数据）
- **ConfigOLEDReg**：SSD1306 寄存器配置
  - ★ **电荷泵**：`0x8D` + `0x14`（开启内部升压，必须在 `0xAF` 开显示**之前**）
  - 对比度、寻址模式（页寻址）、扫描方向
- **双缓冲 GRAM**：`s_arrOLEDGRAM[128][8]`（128列×8页，1KB ≈ F103 RAM 的 5%）
- **坐标映射**：页寻址下 `pos = 7 - y/8`（屏幕顶行 = 显存底页，y 越大页号越小）

### 6.4 5 大踩坑点（必考）

| # | 现象 | 原因 | 解决 |
|:---|:---|:---|:---|
| 1 | 屏全黑 | 电荷泵没开 | 0x8D/0x14 在 0xAF 前 |
| 2 | 显示错位/颠倒 | 坐标映射错 | pos=7-y/8 页公式 |
| 3 | 改写无效果 | 只写不读，无回读通道 | 必须双缓冲维护 GRAM |
| 4 | 内容不更新 | ShowString 只改 RAM 副本 | 调 OLEDRefreshGRAM() 刷屏（推荐 1s 任务里统一刷，带刷新标志） |
| 5 | 显示残影 | 漏清屏 / 清屏未刷 / 中断里写显存 | 先清数组→写新内容→再刷屏；中断里改显存改用标志 |

### 6.5 接入 Main

```c
// InitHardware 末尾：
InitOLED();
OLEDClear();

// main 中写内容：
OLEDShowString(0, 0, "STM32F103Board");
OLEDShowString(0, 2, "2026-08-31");
OLEDShowString(0, 4, "00-06-00");
OLEDShowString(0, 6, "gxy66d!");

// Proc1SecTask 中：
OLEDRefreshGRAM();   // 每秒刷一次屏
```

字符 8×16：x+=8 横移，y+=16 换行；MAX_CHAR_POSX/MAX_CHAR_POSY 边界检查。

---

## 7. DAC 实验（数字→模拟）

### 7.1 硬件

- DAC 通道1：**PA4** 输出（APB1 总线）
- 12 位分辨率：0~4095 → 0~3.3V
- 电压公式：`Vout = (val / 4095) × 3.3V`

### 7.2 波形表（Wave.c，100 点 12 位）

| 波形 | 生成方式 | 特点 |
|:---|:---|:---|
| 正弦波 | MATLAB：`y=sin(t)+1; y=y/2*4095` | 2048 起 → 4095 峰 → 0 谷 |
| 方波 | 前 50 点 0，后 50 点 4095 | 高低电平各一半 |
| 三角波 | 0→4095 递增 50 点，再递减 50 点 | 每步约 82 |

API：`GetSineWave100PointAddr()` / `GetRectWave100PointAddr()` / `GetTriWave100PointAddr()` 返回数组首地址。

### 7.3 DAC 初始化（DAC.c 补全）

```c
// 1. 开时钟：GPIOA + DAC（★ DAC 在 APB1！）
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
RCC_APB1PeriphClockCmd(RCC_APB1Periph_DAC, ENABLE);
// 2. PA4 配模拟输入模式（★ 模拟外设引脚必须 AIN）
GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_4;
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
GPIO_Init(GPIOA, &GPIO_InitStructure);
// 3. DAC 参数
DAC_InitStructure.DAC_Trigger       = DAC_Trigger_None;          // 软件触发
DAC_InitStructure.DAC_WaveGeneration = DAC_WaveGeneration_None;  // 不用内部波形
DAC_InitStructure.DAC_OutputBuffer  = DAC_OutputBuffer_Enable;   // ★ 开输出缓冲
DAC_Init(DAC_Channel_1, &DAC_InitStructure);
// 4. 使能
DAC_Cmd(DAC_Channel_1, ENABLE);
```

### 7.4 输出函数

```c
DAC_SetChannel1Data(DAC_Align_12b_R, val);   // val: 0~4095
```

### 7.5 5 大踩坑点

| # | 现象 | 原因 | 解决 |
|:---|:---|:---|:---|
| 1 | DAC 无输出 | PA4 没配 AIN，GPIO 默认数字模式堵住模拟信号 | GPIO_Mode_AIN（STM32 无"模拟输出"模式，AIN 即断开数字部分直连模拟外设） |
| 2 | 完全不工作 | 忘开 DAC 时钟 | DAC→APB1（易混：ADC→APB2、GPIO→APB2、TIM2→APB1、TIM1→APB2） |
| 3 | 幅度偏小带不动负载 | 输出缓冲没开 | DAC_OutputBuffer_Enable（内部运放跟随器降输出阻抗） |
| 4 | 电压不对 | 12 位对齐错 | 统一 DAC_Align_12b_R；左对齐会左移 4 位溢出 |
| 5 | 采集到噪声毛刺 | DAC 和 ADC 没共地 | PA4 输出与 PA1 输入之间必须接 GND 形成回路 |

### 7.6 进阶（16 章完整版）：TIM4 + DMA 自动循环输出

```c
// TIM4 定时触发 + DMA2_Channel3 循环搬运，100 点波形自动循环输出
TIM_SelectOutputTrigger(TIM4, TIM_TRGOSource_Update);   // 更新事件→TRGO
DAC_Trigger = DAC_Trigger_T4_TRGO;                      // DAC 由 TIM4 触发
DMA2_Channel3: 外设=DAC_DHR12R1_ADDR(0x40007408), 内存=波形表地址,
               方向=内存→外设, 循环模式, BufferSize=100, HalfWord
DMA2_Channel3_IRQHandler: 清标志 + 重启 DMA 搬运
```

---

## 8. ADC 实验（模拟→数字）

### 8.1 硬件

- ADC1：**PA1** 输入（APB2 总线），12 位 0~4095
- 电压公式：`Vin = (val / 4095) × 3.3V`
- 时钟：APB2 72MHz → Div6 → **ADCCLK 12MHz**（上限 14MHz）

### 8.2 SAR 逐次逼近原理

12 位 ADC 用二分法猜电压，12 次比较：
第1步猜 2048 → 比较 → 高了/低了 → 第2步猜 1024 或 3072 → ... 共 12 次得出结果。

### 8.3 采样保持器

内部采样电容（几 pF）充电需要时间，采样时间太短读数不准：

| 采样时间 | 转换时间(12MHz) | 精度 |
|:---|:---|:---|
| 1.5 周期 | 1.17μs | 最差 |
| 7.5 周期 | 1.67μs | 一般 |
| 55.5 周期 | 5.67μs | 较好 |
| **239.5 周期** | **21μs** | **最好（本实验用）** |

### 8.4 工作模式

本实验：**定时器触发 + 非连续 + 扫描**（ScanConvMode=ENABLE，ContinuousConvMode=DISABLE，靠 TIM3 触发）

### 8.5 触发链路（核心架构）

```
TIM3 每8ms: CNT计数到ARR → UEV更新事件 → TRGO输出
    → ADC1外部触发 → 自动转换 → 结果写入DR
    → DMA1_CH1自动搬运到内存 s_arrADC1Data
    → TIM3中断里 WriteADCBuf 入循环队列
    → 主循环 ReadADCBuf 读取 → 处理 → 上传
```

关键配置：

```c
TIM_SelectOutputTrigger(TIM3, TIM_TRGOSource_Update);   // ★ TRGO
ADC_ExternalTrigConv = ADC_ExternalTrigConv_T3_TRGO;    // ADC 由 TIM3 触发
ADC_ExternalTrigConvCmd(ADC1, ENABLE);                  // ★ 外部触发使能
```

### 8.6 采样率计算

```c
TIM3: PSC=719, ARR=799
计数频率 = 72MHz / (719+1) = 100kHz
触发周期 = 10μs × (799+1) = 8ms
采样率 = 1 / 8ms = 125 SPS
```

### 8.7 DMA 配置要点（DMA1_Channel1 是 ADC1 专属）

| 项目 | 值 |
|:---|:---|
| 外设地址 | `&(ADC1->DR)` |
| 方向 | 外设→内存（PeripheralSRC） |
| 数据宽度 | HalfWord（16位） |
| 模式 | **循环模式**（搬完自动重来） |
| BufferSize | 1（每次搬 1 个） |
| MemoryInc | Disable（单通道） |

### 8.8 循环队列（U16Queue）

生产（TIM3 中断）与消费（主循环）速度不同步 → 环形队列缓冲：

```c
typedef struct {
    i16 front;     // 队头：下一个要读的位置
    i16 rear;      // 队尾：下一个要写的位置
    i16 bufLen;    // 缓冲区总大小
    i16 elemNum;   // 当前数据个数
    u16 *pBuffer;  // 缓冲区指针
} StructU16CirQue;
// 写入：pBuffer[rear]=d; rear++; 越界回绕；elemNum++
// 读取：d=pBuffer[front]; front++; 越界回绕；elemNum--
// 满/空判断：elemNum==bufLen 满；elemNum==0 空
```

### 8.9 校准（必做！）

```c
ADC_Cmd(ADC1, ENABLE);
ADC_ResetCalibration(ADC1);
while(ADC_GetResetCalibrationStatus(ADC1));   // 复位校准：测零点偏移
ADC_StartCalibration(ADC1);
while(ADC_GetCalibrationStatus(ADC1));        // 正常校准：测增益误差
// 校准前必须先使能 ADC；每次上电校准一次即可
```

### 8.10 主循环消费逻辑

```c
// Proc2msTask 中（2ms×4=8ms 取 1 点）：
if (ReadADCBuf(&adcData)) {
    waveData = (adcData * 127) / 4095;   // 12位 → 7位
    // 攒 5 个点 → SendWaveToHost 上报上位机
}
```

### 8.11 踩坑点汇总

| 坑 | 现象 | 解决 |
|:---|:---|:---|
| 没校准 | 读数不准/偏移 | ResetCalibration + StartCalibration |
| 没开 DMA | 数据不更新 | ADC_DMACmd(ADC1, ENABLE) |
| TIM3 没配 TRGO | ADC 不转换 | TIM_SelectOutputTrigger |
| GPIO 没配 AIN | 读到固定值 | GPIO_Mode_AIN |
| 时钟超 14MHz | 转换异常 | RCC_PCLK2_Div6 → 12MHz |
| 没清中断标志 | 死循环进中断 | TIM_ClearITPendingBit |
| 队列溢出 | 数据丢失 | 队列 512 够用 |

### 8.12 进阶知识

- **多通道扫描**：NbrOfChannel=N，DMA BufferSize=N、MemoryInc=Enable
- **注入通道**：4 个 JDR，可打断规则转换（VIP 插队）
- **模拟看门狗**：设阈值范围，超限触发中断（过压/欠压报警）
- **内部通道**：CH16 温度传感器（(1.43-Vsense)/0.0043+25）、CH17 内部参考电压 1.20V（反推 VDDA）
- **过采样**：每提高 1 位精度需 4 倍采样（12→16 位需 256 次）
- **采样定理**：fs ≥ 2×fmax（本实验 125Hz 只能采 ≤62.5Hz 信号），ADC 前加 RC 抗混叠滤波
- **软件滤波**：算术平均 / 滑动平均 / 中值 / 一阶 IIR y[n]=αx[n]+(1-α)y[n-1] / 限幅 / 组合滤波

---

## 9. 大作业：串口计算器

### 9.1 功能设计

上位机串口发送算式 → STM32 解析计算 → 结果回传（OLED 显示 + 串口上报）
支持：加减乘除 + 括号 + 多位整数/小数

### 9.2 协议（复用第 4 章帧协议）

```
请求帧：[帧头][模块ID=计算器][命令ID=计算][算式数据][校验和]
响应帧：[帧头][模块ID][命令ID=结果][结果数据][校验和]
```

### 9.3 模块划分

| 模块 | 复用来源 | 职责 |
|:---|:---|:---|
| 串口模块 | 串口通信实验 | USART1 收发、RXNE 中断、环形队列 |
| 解析模块 | 新增 | 字符串 → token（数字/运算符/括号） |
| 计算模块 | 新增 | 中缀转后缀 + 栈计算 |
| 显示模块 | OLED 实验 | 算式与结果显示 |

### 9.4 表达式解析算法（逆波兰）

**中缀转后缀（调度场算法）**：
1. 数字 → 直接输出到后缀队列
2. 运算符 → 与栈顶比较优先级，栈顶优先级 ≥ 当前则弹出，再压入当前
3. 左括号 → 压栈；右括号 → 弹出直到左括号
4. 优先级：`× ÷` > `+ -`

**后缀计算**：
- 数字压栈；遇运算符弹出两个数计算再压回；结束时栈顶即结果

**错误处理**：除零 / 括号不匹配 / 非法字符 → 返回错误码 + OLED 提示

### 9.5 计算器状态机

```
等待数字 →(读数字/小数点)→ 读数字 →(读运算符)→ 等下一数字 →(遇'=')→ 计算输出
```

### 9.6 测试用例

```
12+34=46      5×6=30       100/4=25
(2+3)×4=20    3.5+2.5=6.0   1/0=错误
```

---

## 10. 速查表汇总

### 10.1 核心公式

| 公式 | 内容 |
|:---|:---|
| 定时时间 | T = (PSC+1)×(ARR+1) / 时钟频率 |
| ADC 电压 | Vin = 值/4095 × 3.3V |
| DAC 电压 | Vout = 值/4095 × 3.3V |
| 波特率 | 72MHz / (16×USARTDIV) |
| ADCCLK | 72MHz / 6 = 12MHz |
| 采样定理 | fs ≥ 2×fmax |
| 12位→7位 | 值×127/4095 |

### 10.2 外设归属速查（易混淆）

| 外设 | 总线 | DMA 通道 | 触发源 |
|:---|:---|:---|:---|
| USART1 | APB2 | — | — |
| GPIO | APB2 | — | — |
| ADC1 | APB2 | DMA1_Channel1 | TIM3 TRGO |
| TIM1 | APB2 | — | — |
| DAC | APB1 | DMA2_Channel3 | TIM4 TRGO |
| TIM2/3/4/5 | APB1(×2=72MHz) | — | — |
| SysTick | 内核 | — | — |

### 10.3 实验参数速查

| 实验 | 关键配置 |
|:---|:---|
| 电子钟 | USART1 9600 + TIM 1s 软时钟 |
| 流水灯 | GPIOA Out_PP + 移位循环 |
| 按键 | GPIOA IPU + 10~20ms 消抖 |
| 定时器 | TIM2(71,999)=1ms；TIM5(35999,999)=500ms；TIM4(71,9999)=10ms |
| OLED | 电荷泵 0x8D/0x14 + 双缓冲 + RefreshGRAM |
| DAC | PA4 AIN + 12b_R + OutputBuffer + 100点波形表 |
| ADC | PA1 AIN + TIM3 触发 + DMA1_CH1 + 校准 + 239.5周期 |
| 计算器 | 帧协议 + 逆波兰 + 状态机 |

### 10.4 GPIO 模式速查

| 模式 | 用途 |
|:---|:---|
| GPIO_Mode_Out_PP | 推挽输出（LED、普通输出） |
| GPIO_Mode_AF_PP | 复用推挽（USART TX、TIM PWM） |
| GPIO_Mode_IN_FLOATING | 浮空输入（USART RX） |
| GPIO_Mode_IPU | 上拉输入（按键） |
| GPIO_Mode_AIN | 模拟输入（ADC/DAC 引脚） |

---

*祝考试顺利、大作业成功！*
