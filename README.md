# AirCube 卧室环境监测站

基于 [ohdarling/AirCube](https://github.com/ohdarling/AirCube) v1.3 复刻。ESP32 本地显示温湿度、颗粒物、CO₂ 和光照。联网版通过 Wi-Fi 和 MQTT TLS 上报，计划由自有服务器上的 Home Assistant 提供手机查看、长期历史和告警。

**当前建议先确认模块，再用原版 PCB 小批打样。** 两版固件已在 Mac 上编译通过。尚未采购、打板、上电或部署云服务。

## 开始复刻

1. 打开 [单台采购 BOM](docs/assembly/BOM.csv)。首批先核对 30 针 ESP32、8 针 SPI 屏及 CO₂ 插针版。SHT31 选 4 针转接板，PMS5003 要配线，触摸翻页需要两块 TTP223。
2. 打印 [1:1 正反面孔位图](docs/assembly/AirCube-v1.3-fit.pdf)，核对主控排距、屏幕背光脚、CO₂ 供电和 I²C 电平。具体测试见 [v1.3 硬件检查](docs/hardware/v1.3.md)。
3. 按 [编译与装配验收](docs/firmware/README.md) 先验证离线版。确认模块工作后再配置联网版，联调 Home Assistant。

| 目录 | 内容 |
| --- | --- |
| [hardware/](hardware/) | [v1.3 原理图](hardware/Schematic_AirCube-v1.3.pdf) 和 [Gerber 制造包](hardware/Gerber_AirCube-v1.3.zip)。可编辑设计入口见 [嘉立创开源广场](https://oshwhub.com/wandaeda/aircube) |
| [firmware/](firmware/) | ESPHome 工作版，离线入口为 [aircube.yaml](firmware/aircube.yaml)，联网入口为 [bedroom.example.yaml](firmware/bedroom.example.yaml) |
| [mechanical/](mechanical/) | 结构工作副本。LCD 版打印主壳、后盖各 1 件和 LCD 支柱 2 件 |
| [source-materials/upstream/](source-materials/upstream/) | 只作对照的 61 个原版文件、来源与许可。当前工作版使用其中的 Arial 字体副本 |
| [docs/](docs/) | 采购、硬件核对及固件验证说明 |
| `private/` | 本机配置、凭据、开发环境、编译产物及日志，Git 忽略 |

## 采购依据

- [原版物料表](source-materials/upstream/aircube/README.md) 中六个主模块按历史价格合计 258 元，未含触摸键、连接器、PCB、外壳、电源和运费。更换 CO₂ 型号后需要重新询价。BOM 中的数量为单台装配或备料量，料号和链接用于比对规格，不代表库存或成交价。
- [MH-Z19B 已停产](https://www.winsen-sensor.com/product/mh-z19b.html)。BOM 将 [MH-Z19C 插针版](https://www.winsen-sensor.com/product/mh-z19c.html) 列为有条件的替代件，需确认模块端供电在 4.9–5.1 V 内。如果有可靠的 B 库存，只需选其中一种。
- [立创 PMS5003 的 C91431 页面](https://item.szlcsc.com/92620.html) 在核对时显示停售。可按「攀藤 G5 PMS5003 标准版 8 芯线」询价，参考 [含线套件](https://shop.pimoroni.com/en-us/products/pms5003-particulate-matter-sensor-with-cable)。[国内零售聚合页](https://tao.hooos.com/goods_9APVbQmiBtOD8VZzqpH23kTQt6-9OgVVDu7VKzj43qhQ.html) 在 2026-12-14 显示 108 元，未核实是否含线及实际可购性。
