# AirCube v1.3 底板原理图学习笔记

**2026-12-24 · 学到 `EINK-P1` 的 `DC`。** 下次从屏幕接口的 4 脚 `RST` 和 1 脚 `BUSY` 继续，先判断信号方向，再看 PCB 上的实际走线。

已在 Mac 的嘉立创 EDA 专业版打开 [v1.3 工程](../hardware/LCEDA/Base-v1.3/README.md)，查看了双层 PCB、3D 预览和原理图。回到「AirCube 底板 → 电路设计 → 原理图」即可继续，也可以对照[原版 PDF](../hardware/Base-v1.3/Schematic_AirCube-v1.3.pdf)。

下面的脚号都属于原版 **30 针 ESP32** 两排插座。后续为 [42 针 ESP32-S3 核心板](ESP32-S3%20核心板原理图学习笔记.md)重画底板时，要重新分配 GPIO 和核对供电。

## 一、从网络名追到引脚

读图时分清位号、排针脚号和 GPIO 编号。例如 `ESP-U2.14` 表示插座 `ESP-U2` 的第 14 脚，对应主控的 `GPIO22`。沿同名网络 `I2C_SCL` 查找，可以找到两个传感器接口。图上分开画的线，电气上仍然相连。

| 网络 | ESP32 插座 | BME280-P1 温湿度接口 | BH1750-H1 光照接口 |
| --- | --- | --- | --- |
| 供电 | `ESP-U2.1` 为 3V3，`ESP-U1.15` 为 VIN / V5 | 6 脚接 3V3 | 5 脚接 V5 |
| GND | `ESP-U2.2`、`ESP-U1.14` | 5 脚 | 4 脚 |
| I2C_SCL | `ESP-U2.14` → GPIO22 | 4 脚 | 3 脚 |
| I2C_SDA | `ESP-U2.11` → GPIO21 | 3 脚 | 2 脚 |

两个模块共地，接收端才能按共同的电压基准判断高低电平。**供电电压和信号电平要分开看。** 光照模块接 5 V，接入 ESP32 前仍要确认模块允许 5 V 供电，且 SDA、SCL 上拉到 3.3 V。见 [v1.3 硬件检查](hardware/v1.3.md)。

## 二、两块传感器怎么共用 I²C

- **开漏与上拉。** 设备可以拉低 SDA，也可以释放它。全部释放时，上拉电阻把线拉高。任一设备拉低时，大家都读到低电平，这叫线与。传输 0 和应答都会用到低电平。
- **上拉电阻。** 总线电容相同时，减小阻值能加快上升沿，也会增加拉低时的电流。选值要兼顾上升时间和器件的灌电流能力，多个模块自带的上拉电阻还会并联。见 [NXP I²C 规范](https://www.nxp.com/docs/en/user-guide/UM10204.pdf)。
- **设备地址。** 主控发出地址，匹配的设备应答。按[当前 BOM](assembly/BOM.csv) 和 [ESPHome 配置](../firmware/aircube.yaml)，`BME280-P1` 上计划装 SHT31（`0x44`），BH1750 用 `0x23`。接口名和实际选用的器件可以不同。

两颗 BH1750 若地址相同，可能同时应答。光照不同时，两颗芯片返回的值可能不同。同一位上只要有一颗拉低，主控就读到 0，无法分开得到两份读数。[BH1750 的 ADDR 引脚](https://atta.szlcsc.com/upload/public/pdf/source/20160723/1469258984787.pdf#page=10)为低、高时，7 位地址分别是 `0x23`、`0x5C`。接第三颗时，可用另一条 I²C 总线或 I²C 多路复用器分开访问。

## 三、从 EINK-P1 看 SPI

屏幕上也写着 `SCL` 和 `SDA`。沿线追到 `VSPI_CLK`、`VSPI_MOSI`，就能看出这里用的是 SPI。多个 SPI 外设可以共用时钟和主控发出的数据线，通常各用一根 CS 来独立选中。

| EINK-P1 脚号 | 原理图网络 | 原版 ESP32 插座 | 屏幕端含义 |
| --- | --- | --- | --- |
| 8、7 | GND、3V3 | `ESP-U2.2`、`ESP-U2.1` | 地、电源 |
| 6 | VSPI_CLK | `ESP-U2.9` → GPIO18 | SCL，时钟 |
| 5 | VSPI_MOSI | `ESP-U2.15` → GPIO23 | SDA，串行输入 |
| 4 | EINK_RST | `ESP-U2.6` → GPIO16 | RES，复位 |
| 3 | EINK_DC | `ESP-U2.7` → GPIO17 | DC，区分命令和数据 |
| 2 | EINK_CS | `ESP-U2.8` → GPIO5 | CS，片选 |
| 1 | EINK_BUSY | 未接到主控 | 墨水屏标 BUSY，套装 LCD 标 BLK |

读图时容易把两排插座看串。`VSPI_MOSI` 接 **GPIO23**，`IO12` 在另一排的 `ESP-U1.12`。可以对照 [PCB 接线表](hardware/v1.3.md)、[SPI 配置](../firmware/aircube.yaml)和[显示配置](../firmware/display.yaml)复查。

**DC 和 MOSI 如何配合？** 在 ST7789V 的四线 SPI 模式下，命令和数据都走 MOSI。写像素时先把 DC 拉低，通过 MOSI 发送写显存命令 `0x2C`，再把 DC 拉高，继续通过 MOSI 发送像素颜色。DC 的电平告诉屏幕如何解释收到的字节。见 [ST7789V 手册第 56 页](https://orientdisplay.com/pdf/ST7789V.pdf#page=56)和[第 202 页](https://orientdisplay.com/pdf/ST7789V.pdf#page=202)。

## 四、套装屏幕与下一步

[原作物料表](../source-materials/upstream/aircube/README.md)列了两种 1.54 英寸屏幕，黑白电子墨水屏为 200×200，彩色 IPS 液晶屏为 240×240。项目 BOM 选择后者，接口仍叫 `EINK-P1`。

ESP32-S3 N16R8 套装商品图标注 **1.54 英寸 IPS、240×240**，排针从左到右为 `GND VCC SCL SDA RES DC CS BLK`。标称尺寸、分辨率和引脚顺序与 BOM 对应。尚未实测，需核实驱动芯片是否为 ST7789V、3.3 V 供电要求、背光脚悬空能否点亮，以及安装孔距。

下次打开原理图，先试着回答两个问题。

1. 谁发出 `RST`，谁接收？墨水屏的 `BUSY` 信号方向与它相同吗？
2. 切到 PCB，追踪 `EINK-P1.1`。换成套装 LCD 后，这一脚的功能变成什么？如果要用软件调背光，现有接线够用吗？
