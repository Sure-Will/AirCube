# AirCube 卧室环境监测站

AirCube 是一台基于 ESP32 的卧室环境监测站。目标是在 LCD 上显示温湿度、颗粒物、CO₂ 和光照，并通过 MQTT TLS 接入 Home Assistant，支持手机查看、历史曲线和告警。

**主线采用原生 ESP-IDF C/C++，ESPHome 保留作装配对照。** 原生固件已实现 SHT31 温湿度和 BH1750 光照采集及串口输出。两套固件已在 Mac 上编译通过，Windows 构建、实物验收和云端部署尚未完成。

## 致谢

感谢 [ohdarling](https://github.com/ohdarling) 开源 [AirCube 空气检测站](https://github.com/ohdarling/AirCube)，分享原理图、PCB 制造文件、3D 打印外壳、ESPHome 固件和装配说明。本项目沿用原作的 v1.3 硬件设计，在此基础上开发原生 ESP-IDF 固件，并整理了采购清单和装配核对图。

原作另见[嘉立创开源广场](https://oshwhub.com/wandaeda/aircube)。仓库保留了[上游快照与版本记录](source-materials/upstream/README.md)以及原作者的 [MIT 许可和版权声明](LICENSE)。随原作提供的 `Arial.ttf` 标有 The Monotype Corporation 的独立版权声明。

## 开发入口

Mac 和 Windows 共用 [AirCube.code-workspace](AirCube.code-workspace)。从仓库根目录运行 `code AirCube.code-workspace`。按 [原生固件开发说明](firmware/esp-idf/README.md) 选择 ESP-IDF v5.5.6，在 VS Code 的 ESP-IDF 终端运行 `idf.py build`。目标是 NodeMCU-32S 使用的经典 ESP32。

## 嘉立创 EDA 工程

用嘉立创 EDA 专业版打开 [AirCube-Base-v1.3-LCEDA.eprj3](hardware/LCEDA/Base-v1.3/Pro/AirCube-Base-v1.3-LCEDA/AirCube-Base-v1.3-LCEDA.eprj3)。该工程随 Git 同步，与下方 AD 工程对应同一块 30 针 ESP32 底板。标准版下载包只保存在本机，详见[工程说明](hardware/LCEDA/Base-v1.3/README.md)。

## Altium Designer 工程

用 [AirCube.DsnWrk](hardware/AirCube.DsnWrk) 打开底板和主控板。只查看某块板时，打开对应的 `.PrjPcb`。两个工程均使用相对路径。

- [Base-v1.3 底板](hardware/Base-v1.3/AirCube-Base-v1.3.PrjPcb) 关联原理图、PCB 和 [原版 PDF](hardware/Base-v1.3/Schematic_AirCube-v1.3.pdf)。嘉立创导出的两份可编辑文件仅保存在本机。首次从 Git 克隆后，按[底板说明](docs/hardware/v1.3.md#altium-designer-底板工程)补齐文件，或直接查看 PDF。
- [S3-A0 主控板](hardware/S3-A0/AirCube-S3-A0.PrjPcb) 的工程和孔位草图都随 Git 同步。

## S3 主控替换板

先看[语音版总体设计](docs/architecture.md)，了解单主控方案、腾讯云与 Home Assistant 分工、语音指令、断网行为、灯控扩展、开发顺序和单台预算。

语音版保留 v1.3 底板，单独设计兼容原插座的 ESP32-S3 主控板。对照 [1:1 试摆图与引脚表](docs/assembly/AirCube-S3-fit-A0.pdf) 核对空间。A0 只有两排焊盘和器件预留区，尚未布线，不能打样。设计依据见 [S3 A0 硬件说明](docs/hardware/s3-a0.md)。

## 复刻原版 v1.3

1. 打开 [单台采购 BOM](docs/assembly/BOM.csv)。首批先核对 30 针 ESP32、8 针 SPI 屏及 CO₂ 插针版。SHT31 选 4 针转接板，PMS5003 要配线，触摸翻页需要两块 TTP223。
2. 打印 [1:1 正反面孔位图](docs/assembly/AirCube-v1.3-fit.pdf)，核对主控排距、屏幕背光脚、CO₂ 供电和 I²C 电平。具体测试见 [v1.3 硬件检查](docs/hardware/v1.3.md)。
3. 按 [ESPHome 编译与装配验收](docs/firmware/README.md) 先验证全套外设，再用原生固件对照两颗 I²C 传感器的读数。两套固件分别烧录。

| 目录 | 内容 |
| --- | --- |
| [hardware/](hardware/) | v1.3 底板的 [PCB 正面](source-materials/upstream/aircube/Images/aircube-pcb-top.png)、[PCB 背面](source-materials/upstream/aircube/Images/aircube-pcb-bottom.png)、[原理图](hardware/Base-v1.3/Schematic_AirCube-v1.3.pdf)、[Gerber 制造包](hardware/Base-v1.3/Gerber_AirCube-v1.3.zip)和[嘉立创设计入口](https://oshwhub.com/wandaeda/aircube) |
| [firmware/esp-idf/](firmware/esp-idf/) | 原生 ESP-IDF 工程、C/C++ 源码和主机测试 |
| [firmware/](firmware/) 下的 YAML | ESPHome 验证版，离线入口为 [aircube.yaml](firmware/aircube.yaml)，联网入口为 [bedroom.example.yaml](firmware/bedroom.example.yaml) |
| [mechanical/](mechanical/) | 结构工作副本。LCD 版打印主壳、后盖各 1 件和 LCD 支柱 2 件 |
| [source-materials/upstream/](source-materials/upstream/) | 只作对照的 61 个原版文件、来源与许可。ESPHome 使用其中的 Arial 字体副本 |
| [docs/](docs/) | 采购、硬件核对及固件验证说明。[docs/references/esp32-s3/](docs/references/esp32-s3/) 存放画 S3 主控板时对照的乐鑫手册和参考原理图 |
| `private/` | 本机配置、凭据、开发环境、编译产物及日志，Git 忽略 |

## 采购依据

- [原版物料表](source-materials/upstream/aircube/README.md) 中六个主模块按历史价格合计 258 元，未含触摸键、连接器、PCB、外壳、电源和运费。更换 CO₂ 型号后需要重新询价。BOM 中的数量为单台装配或备料量，料号和链接用于比对规格，不代表库存或成交价。
- [MH-Z19B 已停产](https://www.winsen-sensor.com/product/mh-z19b.html)。BOM 将 [MH-Z19C 插针版](https://www.winsen-sensor.com/product/mh-z19c.html) 列为有条件的替代件，需确认模块端供电在 4.9–5.1 V 内。如果有可靠的 B 库存，只需选其中一种。
- [立创 PMS5003 的 C91431 页面](https://item.szlcsc.com/92620.html) 在核对时显示停售。可按「攀藤 G5 PMS5003 标准版 8 芯线」询价，参考 [含线套件](https://shop.pimoroni.com/en-us/products/pms5003-particulate-matter-sensor-with-cable)。[国内零售聚合页](https://tao.hooos.com/goods_9APVbQmiBtOD8VZzqpH23kTQt6-9OgVVDu7VKzj43qhQ.html) 在 2026-12-14 显示 108 元，未核实是否含线及实际可购性。
