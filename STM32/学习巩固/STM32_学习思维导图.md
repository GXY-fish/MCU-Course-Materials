# STM32 F103 学习思维导图

> 覆盖全部实验：基准工程、串口电子钟、GPIO流水灯、独立按键、串口通信、定时器、OLED、DAC、ADC、大作业（串口计算器）
> 生成日期：2026-08-31

---

## 第0章：F103基准工程实验（一切的基础）

- **工程结构**：Product / 硬件层HW / 应用层App
  - Product（工程根目录，含Keil工程文件）
  - HW（硬件驱动：GPIO、UART、Timer、DAC、ADC等模块）
  - App（应用逻辑：Main、各任务函数）
  - FWLib（标准外设库：stm32f10x_xxx.c/h）
  - CMSIS（内核文件：startup、system_stm32f10x）
- **关键文件**：
  - Main.c：InitHardware（硬件初始化）+ InitSoftware（软件初始化）+ 主循环
  - DataType.h：类型重定义（u8/u16/u32、i8/i16/i32）
  - stm32f10x_conf.h：外设头文件集合
- **时钟树**：
  - HSE 8MHz → PLL ×9 → SYSCLK 72MHz
  - AHB 72MHz → APB1 36MHz（TIM2/3/4/5、DAC、UART2-5）→ APB2 72MHz（TIM1、ADC、GPIO、UART1）
- **程序框架**：InitHardware → InitSoftware → while(1) 主循环
  - 任务调度：Proc2msTask（2ms标志）/ Proc10msTask（10ms）/ Proc1SecTask（1s）
  - 软计数器：中断里置标志，主循环轮询处理

## 第1章：串口电子钟实验（UART1 + 定时器 + 显示）

- **串口基础**：
  - USART1：PA9(TX) / PA10(RX)，APB2总线
  - 波特率9600（本实验）/ 115200常用
  - 数据格式：起始位1 + 数据8 + 停止位1（无校验）
- **串口接收**：
  - 中断接收：USART1_IRQHandler 逐字节入缓冲队列
  - 环形接收队列（类似U16Queue）：ReadUART1读取
  - 收到'\n'回车判定一帧结束
- **时钟功能**：
  - 定时器1s中断 → 时/分/秒计数（软时钟）
  - 数据格式：hh:mm:ss
- **上位机交互**：
  - 上位机下发时间 → 串口解析 → 更新时间
  - 上位机查询 → STM32上报当前时间
- **知识点**：波特率计算、中断接收、状态机解析、printf重定向

## 第2章：GPIO与流水灯实验（GPIO输出）

- **GPIO基础**：
  - 端口：GPIOA/B/C，每组16个引脚
  - 模式：GPIO_Mode_Out_PP（推挽输出）/ Open_Drain（开漏）/ In_Floating（浮空输入）等
  - 速度：GPIO_Speed_50MHz / 2MHz
- **流水灯配置**：
  - 开时钟：RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOx)
  - GPIO_Init：Pin + Mode + Speed
  - 点亮：GPIO_WriteBit / GPIO_SetBits / GPIO_ResetBits
- **流水灯逻辑**：
  - 方式1：GPIO_Write(port, value) 直接赋值
  - 方式2：移位 + 循环：value = (value << 1) | (value >> 7)
  - 方式3：查表法（LED状态数组）
- **延时**：Delay_ms / 定时器定时
- **知识点**：推挽vs开漏、位操作、掩码、寄存器映射

## 第3章：GPIO与独立按键输入实验（GPIO输入）

- **按键电路**：
  - 独立按键：一端接GPIO，一端接GND（内部上拉）或VCC（下拉）
  - 常用：GPIO_Mode_IPU（上拉输入），按下=低电平
- **按键检测**：
  - 轮询：主循环扫描 GPIO_ReadInputDataBit
  - 消抖：软件延时消抖（按下延时10~20ms再确认）
  - 边沿检测：记录上次状态，检测按下沿（1→0）
- **状态机**：
  - 状态：空闲 → 按下抖动 → 稳定按下 → 释放抖动 → 空闲
- **典型应用**：
  - 单击/长按/双击（计时区分）
  - 组合键（多键同时按下）
- **知识点**：上拉/下拉、消抖原理、边沿vs电平、状态机

## 第4章：串口通信实验（USART全双工）

- **USART原理**：
  - 全双工：TX/RX同时工作
  - 帧格式：起始位 + 8/9数据位 + 校验位(可选) + 停止位
  - 波特率：USART_BaudRate = 72MHz/(16×USARTDIV)
- **配置步骤**：
  - RCC_APB2PeriphClockCmd(USART1 + GPIOA)
  - GPIO：PA9=AF_PP（复用推挽TX）、PA10=IN_FLOATING（RX）
  - USART_Init：波特率/字长/停止位/校验/流控
  - USART_Cmd(ENABLE)
  - 中断：USART_ITConfig(RXNE) → NVIC
- **收发实现**：
  - 发送：USART_SendData + 等TC标志
  - 接收中断：USART_ReceiveData + 清RXNE
  - 协议帧：[帧头][模块ID][命令ID][数据...][校验和]
- **上位机通信协议**（大作业基础）：
  - 模块ID：MODULE_SYS=0x01 / MODULE_WAVE=0x71
  - 打包PackData / 解包UnPackData / 校验和
- **知识点**：波特率误差、奇偶校验、中断优先级、帧协议设计

## 第5章：定时器实验（TIM2/TIM5双定时器）

- **定时器家族**：
  - 高级定时器：TIM1/TIM8（含互补输出、死区）
  - 通用定时器：TIM2/TIM3/TIM4/TIM5（本实验核心）
  - 基本定时器：TIM6/TIM7（仅定时）
  - SysTick：内核滴答定时器（24位）
- **通用定时器内部结构**：
  - 时钟源 → PSC预分频 → CNT计数器 → ARR自动重装 → UEV更新事件 → 中断
- **定时计算公式**（核心！）：
  - 定时时间 = (PSC+1) × (ARR+1) / 时钟频率
  - 72MHz / (71+1) / (999+1) = 1ms
- **实验配置**：
  - TIM2：PSC=71, ARR=999 → 1ms中断（软计数器 → 2ms标志）
  - TIM5：教材(35999,999)实际=500ms存疑；真1s应PSC=7199,ARR=9999
- **8个核心寄存器**：
  - CR1（控制）/ DIER（中断使能）/ SR（状态）/ EGR（事件产生）
  - CNT（计数）/ PSC（预分频）/ ARR（自动重装）/ CCR（捕获比较）
- **固件库流程**：TIM_TimeBaseInit → TIM_ITConfig → NVIC → TIM_Cmd
- **中断处理**：
  - TIM2_IRQHandler：软计数器s_iCnt2ms计到2 → 置2ms标志
  - TIM5_IRQHandler：直接置1s标志
  - 必须清UIF：TIM_ClearITPendingBit
- **任务调度**：
  - Proc2msTask：LEDFlicker(250) → 500ms翻转
  - Proc1SecTask：串口打印
- **课后作业**：TIM4配10ms → PSC=71, ARR=9999
- **5个易错点**：忘开RCC / 忘配NVIC / 忘清UIF / PSC·ARR算错 / ISR函数名拼错
- **知识点**：时基单元、预分频、自动重装、更新事件、软计数器任务调度

## 第6章：OLED实验（SPI模拟 + 双缓冲显存）

- **OLED硬件**：SSD1306驱动、128×64像素、I2C或SPI（本实验SPI模拟）
- **OLED.h 8个API**：
  - InitOLED / OLEDDisplayOn / OLEDDisplayOff
  - OLEDClear / OLEDRefreshGRAM
  - OLEDShowChar / OLEDShowNum / OLEDShowString
- **驱动内核**：
  - OLEDWriteByte：模拟SPI写字节（CLK/DIN时序）
  - ConfigOLEDReg：SSD1306寄存器配置
    - ★ 电荷泵0x8D/0x14（必须在0xAF开显示前！）
    - 对比度、寻址模式、扫描方向
  - 双缓冲GRAM：s_arrOLEDGRAM[128][8]（RAM 1KB ≈ F103内存5%）
- **坐标映射**（坑2）：
  - 页地址模式：y/8 = 页号，pos = 7 - y/8（屏幕顶行 = 显存底页）
  - 绘制点：OLEDDrawPoint(x,y) 按公式映射
- **5大踩坑点**：
  1. 电荷泵没开 → 屏全黑
  2. 坐标映射错 → 显示错位/颠倒
  3. 只写不读（SPI无MISO）→ 必须双缓冲维护GRAM
  4. 改写后不刷新 → ShowString只改RAM，必须OLEDRefreshGRAM才上屏
  5. 显示残影 → 漏清屏 / 清屏未刷 / 中断里直接写显存（应用标志）
- **字符显示**：
  - 8×16字库，x+=8横移，y+=16换行
  - MAX_CHAR_POSX / MAX_CHAR_POSY 边界
- **接入Main**：InitHardware末尾加InitOLED → main写4行字符串 → Proc1SecTask每秒OLEDRefreshGRAM
- **知识点**：SPI时序、寄存器配置、双缓冲、字库取模、页寻址

## 第7章：DAC实验（数字→模拟）

- **DAC硬件**：
  - DAC1通道1：PA4输出（APB1总线）
  - 12位分辨率：0~4095 → 0~3.3V
  - 电压公式：Vout = (val/4095) × 3.3
- **波形表**（Wave.c，100点12位）：
  - 正弦波：MATLAB生成 y=sin(t)+1 → y/2×4095（2048起→4095峰→0谷）
  - 方波：前50点0 + 后50点4095
  - 三角波：0→4095递增50点再递减（每步约82）
- **DAC初始化**（DAC.c补全）：
  - 开GPIOA + RCC_APB1Periph_DAC时钟
  - PA4配GPIO_Mode_AIN（模拟模式！）
  - DAC_Trigger_None / DAC_WaveGeneration_None / DAC_OutputBuffer_Enable
  - DAC_Cmd使能
- **输出函数**：DAC_SetChannel1Data(DAC_Align_12b_R, val)
- **5大踩坑点**：
  1. PA4没配AIN → DAC无输出（GPIO默认数字模式堵住模拟信号）
  2. 忘开DAC时钟 → DAC在APB1（易混：DAC→APB1、ADC→APB2、GPIO→APB2、TIM2→APB1、TIM1→APB2）
  3. 输出缓冲没开 → 幅度偏小带不动负载（DAC_OutputBuffer_Enable）
  4. 12位对齐错 → 电压不对（统一DAC_Align_12b_R，左对齐会左移4位溢出）
  5. DAC和ADC没共地 → 采集到噪声毛刺（PA4与PA1之间必须接GND）
- **进阶（16章DAC完整版）**：TIM4定时触发 + DMA2通道3循环搬运 → 100点波形自动循环输出

## 第8章：ADC实验（模拟→数字）

- **ADC硬件**：
  - ADC1：PA1输入（APB2总线），12位0~4095
  - 电压公式：Vin = (val/4095) × 3.3
- **时钟**：APB2 72MHz → Div6 → ADCCLK 12MHz（最大14MHz）
- **SAR原理**：12位逐次逼近 = 12次二分比较
- **采样保持**：采样电容充电，采样时间越长精度越高
  - 1.5~239.5周期可选，本实验用239.5（21μs，精度最高）
- **工作模式**：单次/连续/扫描/间断（本实验：TIM3触发+非连续+扫描）
- **触发链路**（核心）：
  - TIM3更新事件 → TRGO → ADC外部触发 → 转换 → DMA搬运 → 队列
  - TIM_SelectOutputTrigger(TIM3, TIM_TRGOSource_Update)
  - ADC_ExternalTrigConv_T3_TRGO
- **DMA**：DMA1_Channel1（ADC1专属），外设→内存，循环模式，BufferSize=1
- **循环队列U16Queue**：环形缓冲，生产(中断)/消费(主循环)解耦
- **校准（必做）**：ADC_ResetCalibration + ADC_StartCalibration（上电一次）
- **主循环消费**：2ms×4=8ms取1点 → 12位转7位(×127/4095) → 攒5点 → SendWaveToHost上传
- **踩坑点**：没校准读数偏 / 没开DMA数据不更新 / TIM3没配TRGO不转换 / GPIO没配AIN读固定值 / 时钟超14MHz
- **进阶**：多通道扫描（MemoryInc=Enable）、注入通道（插队）、模拟看门狗、内部温度传感器CH16、内部参考电压CH17、过采样提精度、软件滤波（均值/中值/IIR/限幅）、抗混叠（采样定理 fs≥2fmax）

## 第9章：大作业——串口计算器（综合应用）

- **功能设计**：
  - 上位机串口发送算式 → STM32解析计算 → 结果回传显示
  - 支持：加减乘除 + 括号 + 多位整数/小数
- **协议设计**（复用第4章帧协议）：
  - 请求帧：[帧头][模块ID=计算器][命令ID=计算][算式数据][校验和]
  - 响应帧：[帧头][模块ID][命令ID=结果][结果数据][校验和]
- **模块划分**：
  - 串口模块：USART1收发（复用串口实验代码）
  - 解析模块：字符串 → 表达式token
  - 计算模块：中缀转后缀（逆波兰）→ 栈计算
  - 显示模块：OLED显示算式与结果 / 串口回传
- **表达式解析算法**：
  - 中缀转后缀（调度场算法）：数字直接输出，运算符按优先级压栈
  - 后缀计算：数字压栈，遇运算符弹两个数计算再压回
  - 括号处理：左括号压栈，右括号弹出直到左括号
- **计算器状态机**：
  - 等待数字 → 读数字（含小数点）→ 读运算符 → 等下一数字 → 遇'='计算
- **错误处理**：
  - 除零错误 / 括号不匹配 / 非法字符 → 返回错误码+提示
- **任务调度**：
  - Proc2msTask：串口接收 → 解析
  - Proc1SecTask：OLED刷新
- **测试用例**：
  - 12+34=46 / 5×6=30 / 100/4=25 / (2+3)×4=20
  - 3.5+2.5=6.0 / 1/0=错误

---

## 学习路径总览

```
第0章 基准工程（工程结构+时钟+框架）
   ↓
第1章 串口电子钟（串口基础+定时器1s）
   ↓
第2章 GPIO流水灯（输出）──→ 第3章 独立按键（输入）
   ↓
第4章 串口通信（全双工+协议） ←─ 大作业依赖
   ↓
第5章 定时器（时基+中断+任务调度）
   ↓
第6章 OLED（显示输出）─→ 第7章 DAC（模拟输出）─→ 第8章 ADC（模拟输入）
   ↓
第9章 大作业：串口计算器（串口+解析+算法+显示 综合）
```

## 核心公式速查

| 公式 | 内容 |
|:---|:---|
| 定时时间 | (PSC+1)×(ARR+1)/时钟频率 |
| ADC电压 | Vin = 值/4095 × 3.3V |
| DAC电压 | Vout = 值/4095 × 3.3V |
| 波特率 | 72MHz/(16×USARTDIV) |
| ADCCLK | 72MHz/6 = 12MHz |
| 采样定理 | fs ≥ 2×fmax |
| 12位→7位 | 值×127/4095 |

## 易混淆点速查

| 外设 | 总线 | DMA | 定时器 |
|:---|:---|:---|:---|
| USART1 | APB2 | — | — |
| GPIO | APB2 | — | — |
| ADC1 | APB2 | DMA1_CH1 | TIM3触发 |
| TIM1 | APB2 | — | — |
| DAC | APB1 | DMA2_CH3 | TIM4触发 |
| TIM2/3/4/5 | APB1 | — | — |
