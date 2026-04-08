# STM32F407 FreeRTOS 天气时钟

基于 `STM32F407VE` + `FreeRTOS` 的嵌入式天气时钟项目。  
项目通过 `ESP-AT` 模块联网，完成 WiFi 连接、SNTP 校时、天气 HTTP 获取，并在 `ILI9341 240x320` 屏幕上显示时间、日期、室内外温湿度/天气信息，同时提供串口 shell 诊断命令。

## 1. 主要功能

- 启动页、WiFi 连接页、主页面三段式 UI 流程
- ESP-AT 模块初始化与联网（STA 模式）
- SNTP 网络校时，自动写入 RTC
- 定时刷新时钟/日期
- 定时获取天气并解析心知天气 JSON
- 定时采集室内温湿度（AHT20）
- FreeRTOS 任务运行状态诊断（栈余量、CPU 使用率）
- EasyLogger 日志输出 + LetterShell 交互

### 设计亮点

- `UI 任务 + workqueue + 软件定时器` 的分层调度：界面刷新、网络通信、周期业务互不阻塞
- 串口双通道架构：`USART1` 专注日志与 shell，`USART2` 专注 ESP-AT，调试与联网互不干扰
- 轻量联网方案：不引入重型协议栈，通过 AT 命令完成 WiFi、SNTP、HTTP，资源占用可控
- 面向展示的页面设计：启动页、连接页、主页面分阶段反馈，设备状态直观可见
- 可观测性内建：`show_mem`、`show_cpu` 直接查看任务栈余量和 CPU 占比，便于现场定位问题

## 2. 项目结构

```text
.
├─app/                      # 业务层：页面、UI、WiFi、天气、任务编排
│  ├─main.c                 # 入口，创建 init 任务并启动调度器
│  ├─app.c                  # 周期任务逻辑（定时器+workqueue）
│  ├─board.c                # 板级初始化
│  ├─board_cfg.c            # 板级资源实例（串口、LED、按键、I2C）
│  ├─ui/                    # UI 任务封装
│  ├─page/                  # 页面绘制与局部刷新
│  ├─wifi/                  # WiFi 启动与连接流程
│  ├─weather/               # 天气 JSON 解析
│  ├─componete/             # logger/shell/ringbuf 组件初始化
│  ├─workqueue/             # 串行工作队列
│  └─myshellcmd/            # 自定义 shell 命令
├─driver/
│  ├─bsp/                   # 板级驱动（GPIO/USART/LCD/FSMC/RTC/I2C）
│  ├─port/                  # 对上层友好的接口封装（console/rtc/led/key）
│  └─third_party/           # 第三方外设驱动（esp_at/aht20/lcd9341）
├─firmware/                 # CMSIS + STM32F4 标准外设库
├─third_lib/                # FreeRTOS、EasyLogger、LetterShell、TLSF 等
├─resources/images/         # 原始图片资源（jpg/png）
├─tools/                    # 辅助脚本（字体转换）
└─mdk/stm32f407.uvprojx     # Keil 工程文件
```

## 3. 启动流程

主流程在 [`app/main.c`](/c:/Users/zzy1/Desktop/stm32f4_wt_FreeRTOS/app/main.c)：

1. `board_lowlevel_init()`：时钟/中断优先级组/FSMC 等基础时钟开关
2. `workqueue_init()`：创建工作队列任务
3. 创建 `init` 任务（优先级 9）
4. 在 `init` 任务中依次执行：
   - `board_init()`：console、delay、LED、KEY、RTC
   - `component_init()`：logger + shell + ringbuf
   - `ui_init()`：创建 UI 任务并初始化 LCD
   - 显示欢迎页
   - `wifi_init(&usartx_2)` 初始化 ESP-AT
   - 显示 WiFi 连接页并阻塞等待连接成功
   - 显示主页面
   - `app_init()` 启动周期任务

## 4. FreeRTOS 任务与执行模型

当前主要任务：

- `init`：一次性初始化任务（结束后自删）
- `ui`：串行处理界面消息（绘制颜色、字符串、图像）
- `workqueue`：串行执行耗时工作（AT 命令、HTTP、天气解析等）
- `shell`：串口命令行处理
- `timer service task`：FreeRTOS 软件定时器服务任务

[`app/app.c`](/c:/Users/zzy1/Desktop/stm32f4_wt_FreeRTOS/app/app.c) 中通过软件定时器触发周期工作：

- `TIME_SYNC_INTERVAL = 1h`：SNTP 校时
- `WIFI_UPDATE_INTERVAL = 5s`：WiFi 连接状态刷新
- `TIME_UPDATE_INTERVAL = 1s`：界面时间刷新
- `INNER_UPDATE_INTERVAL = 3s`：室内温湿度刷新
- `OUTDOOR_UPDATE_INTERVAL = 1min`：天气刷新

其中 AT 相关与 HTTP 相关工作通过 `workqueue_run()` 进入工作队列，避免阻塞定时器回调上下文。

## 5. 硬件资源与引脚映射

板级配置在 [`app/board_cfg.c`](/c:/Users/zzy1/Desktop/stm32f4_wt_FreeRTOS/app/board_cfg.c)。

### 5.1 串口

- `USART1 (PA9/PA10, 115200)`：调试日志 + shell 控制台
- `USART2 (PA2/PA3, 115200)`：ESP-AT 模块通信

### 5.2 指示灯与按键

- `LED1: PB2`（低电平点亮）
- `KEY3: PA4`（上拉输入，低电平按下）

### 5.3 I2C

- `I2C2: PB10(SCL) / PB11(SDA)`，用于 AHT20

### 5.4 LCD

- 驱动芯片：`ILI9341`
- 分辨率：`240x320`
- 接口：`FSMC 16bit`
- 背光：`PA15`
- 内存映射地址：`0x6001FFFE`

## 6. 页面与显示内容

页面逻辑在 `app/page/`：

- `welcome_page_display()`：启动欢迎页
- `wifi_page_display()`：WiFi 连接中页面
- `main_page_display()`：主页面框架（时间区 + 室内区 + 室外区）
- `error_page_display(msg)`：初始化/连接失败错误页

主页面支持局部刷新：

- WiFi SSID、时间、日期
- 室内温湿度
- 室外温度与天气图标（按天气 code 映射图标）

## 7. 网络与天气

### 7.1 WiFi 与 SNTP

WiFi 连接配置在 [`app/wifi/wifi.h`](/c:/Users/zzy1/Desktop/stm32f4_wt_FreeRTOS/app/wifi/wifi.h)：

```c
#define WIFI_SSID   "zhangzeyuan"
#define WIFI_PASSWD "12345678"
```

默认流程：

1. `AT+RESTORE`
2. `AT+CWMODE=1`
3. `AT+CWJAP="ssid","pwd"`
4. `AT+CIPSNTPCFG=1,8`
5. `AT+CIPSNTPTIME?`

### 7.2 天气接口

天气请求 URL 当前写死在 [`app/app.c`](/c:/Users/zzy1/Desktop/stm32f4_wt_FreeRTOS/app/app.c)：

```text
https://api.seniverse.com/v3/weather/now.json?key=...&location=dalian&language=en&unit=c
```

解析器 [`app/weather/weather.c`](/c:/Users/zzy1/Desktop/stm32f4_wt_FreeRTOS/app/weather/weather.c) 为轻量字符串扫描方案（`strstr + sscanf`），无完整 JSON 库依赖。

## 8. 串口交互与诊断

LetterShell 运行在 `USART1`，可用命令包括：

- `help`：查看命令帮助
- `show_mem`：显示各任务栈高水位（words/bytes）
- `show_cpu`：1 秒窗口任务 CPU 占比 + 总 CPU 占用

自定义命令实现在 [`app/myshellcmd/myshellcmd.c`](/c:/Users/zzy1/Desktop/stm32f4_wt_FreeRTOS/app/myshellcmd/myshellcmd.c)。

默认用户在 `third_lib/lettershell/shell_cfg.h`：

- 用户名：`letter`
- 密码：空字符串（默认无需密码）

## 9. 构建与烧录

工程入口：[`mdk/stm32f407.uvprojx`](/c:/Users/zzy1/Desktop/stm32f4_wt_FreeRTOS/mdk/stm32f407.uvprojx)

- 目标器件：`STM32F407VE`
- 工具链：`ARMCC5`
- 输出目录：`mdk/Objects/`
- 生成：`axf + hex`（并在 After Make 调用 `fromelf` 生成 `bin`）

推荐流程：

1. 使用 Keil uVision 打开 `mdk/stm32f407.uvprojx`
2. 选择 `stm32f407` target
3. 编译工程，确认无报错
4. 连接下载器（ST-Link/J-Link）
5. 下载并复位运行
6. 打开串口工具连接 `USART1@115200`，观察日志与 shell

## 10. 配置与二次开发

### 10.1 改 WiFi 账号

编辑 [`app/wifi/wifi.h`](/c:/Users/zzy1/Desktop/stm32f4_wt_FreeRTOS/app/wifi/wifi.h) 的 `WIFI_SSID` 和 `WIFI_PASSWD`。

### 10.2 改天气城市/API Key

编辑 [`app/app.c`](/c:/Users/zzy1/Desktop/stm32f4_wt_FreeRTOS/app/app.c) 的 `weather_url`。

### 10.3 调整刷新周期

同样在 `app/app.c` 修改以下宏：

- `TIME_SYNC_INTERVAL`
- `WIFI_UPDATE_INTERVAL`
- `TIME_UPDATE_INTERVAL`
- `INNER_UPDATE_INTERVAL`
- `OUTDOOR_UPDATE_INTERVAL`

