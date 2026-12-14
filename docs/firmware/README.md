# 固件编译与装配验收

工作版针对 v1.3 的 LCD、SHT31、BH1750、标准 PMS5003、MH-Z19 串口和两块 TTP223。ESP32 使用 ESP-IDF，CPU 频率沿用上游的 80 MHz。两个入口共用 [硬件定义](../../firmware/aircube.yaml) 和 [屏幕配置](../../firmware/display.yaml)。

| 入口 | 使用场景 | 功能 |
| --- | --- | --- |
| `firmware/aircube.yaml` | 首次装配、台架排查 | USB 串口日志、传感器、LCD 与触摸键。无需 Wi-Fi 或密钥 |
| `private/bedroom.yaml` | 卧室联网 | 在本地功能上增加 Wi-Fi、SNTP、MQTT TLS、Home Assistant MQTT 发现和密码保护的 OTA |

## 在 Mac 上复现

以下命令从仓库根目录运行。本机已有 `private/venv` 时跳过前两条。首次编译需联网获取 ESP-IDF 和工具链。

```sh
uv venv --python 3.12 private/venv
uv pip install --python private/venv/bin/python esphome==2026.11.3
source private/venv/bin/activate
export ESPHOME_ESP_IDF_PREFIX="$PWD/private/idf"
export ESPHOME_DATA_DIR="$PWD/private/.esphome"
esphome config firmware/aircube.yaml
esphome compile firmware/aircube.yaml
```

联网版只在本机创建配置。下面两条复制命令保留已有文件。模板中的 `mqtt.example.invalid` 仅供编译检查。实际烧录前在 `private/secrets.yaml` 填写自己的 Wi-Fi、单独的 OTA 密码、Broker 域名和设备账号密码，换机后在该机单独配置。

```sh
cp -n firmware/bedroom.example.yaml private/bedroom.yaml
cp -n firmware/secrets.example.yaml private/secrets.yaml
esphome config private/bedroom.yaml
esphome compile private/bedroom.yaml
```

在上述环境下，离线版产物位于 `private/.esphome/build/aircube/build/`，联网版位于 `private/.esphome/build/aircube-bedroom/build/`。首次串口写入用 `firmware.factory.bin`。也可以接好开发板后运行 `esphome run firmware/aircube.yaml`，选择实际 USB 串口，编译、写入并查看日志。离线版没有 OTA，首次切到联网版仍需 USB。联网版的 `firmware.ota.bin` 用于后续 OTA。含凭据的固件留在本机。

## 与原版的差异

- 原版默认选 BME280。用 ESPHome 2026.11.3 校验其配置会拒绝标准 PMSX003 的甲醛通道。工作版只启用 [PMS5003 支持的三路环境颗粒物读数](https://esphome.io/components/sensor/pmsx003/)，每 30 秒更新。SHT31、BH1750 和 CO₂ 每 10 秒更新。温湿度保留原始值，未套用原作者的修正量。
- 屏幕使用 [MIPI SPI 的 ST7789V 驱动](https://esphome.io/components/display/mipi_spi/)，240×240，8 位色缓冲，每 5 秒刷新。左右短触翻页，长按不触发零点校准或重启。原版其他屏幕、传感器变体、批量脚本及 Domoticz 逻辑保留在 [上游快照](../../source-materials/upstream/aircube/Firmware/)。
- [ESPHome 2026.1 移除了原生 API 的密码认证](https://esphome.io/changelog/2026.1.0/)。工作版只通过 MQTT 对接 Home Assistant，未启用原生 API、Web 服务或固定口令热点。
- 联网版等待 SNTP 校时后才启动 [MQTT TLS](https://esphome.io/components/mqtt/)，使用 8883、公共 CA 证书包、主机名及[证书有效期校验](https://docs.espressif.com/projects/esp-idf/en/v5.5.6/esp32/api-reference/kconfig-reference.html#config-mbedtls-have-time-date)。Broker 使用与证书匹配的域名。未校时会保持本地显示，检查网络、DNS 和 SNTP。Wi-Fi 与 MQTT 断线重启计时均为 0。
- 节点状态主题为 `aircube-bedroom/status`，上线值 `online`，遗嘱和正常关闭值 `offline`，发现前缀为 `homeassistant`。这些消息可供以后配置告警。当前没有云端历史库、推送自动化或断网数据补传。

## 验证记录与实物检查

2026-12-14，macOS arm64，Python 3.12.12、ESPHome 2026.11.3、ESP-IDF 5.5.6。两版均通过 `esphome config` 和完整编译，联网版使用示例值。表中静态占用来自构建日志，未测运行时峰值。

| 目标 | RAM | Flash | 启动绑带警告 |
| --- | ---: | ---: | --- |
| aircube | 25,020 B / 13.8% | 278,367 B / 15.2% | GPIO5 为 LCD CS |
| aircube-bedroom | 50,636 B / 28.0% | 917,103 B / 50.0% | 同上 |

以下项目仍需实物验证。

1. 按 [硬件核对表](../hardware/v1.3.md) 确认电压和接线。带屏反复断电冷启动，检查无启动异常、背光点亮、方向和边缘正确。I²C 扫描应见 0x44 和 0x23。
2. 概览页检查温度、湿度、CO₂、PM2.5 和 PM10。CO₂ 预热窗口取 180 秒，固件请求关闭自动基线校正。没有读数时显示 `--`。在台架上中断传感器数据，确认温湿度、CO₂ 30 秒无更新或颗粒物 90 秒无更新后清除旧值，联网版将缺失值发布为 `None`。
3. 短触查看温度、湿度、CO₂、PM2.5、PM10、光照六张 12 小时趋势图。信息页显示 PM1、运行时间，联网版另有 IP 或断网状态。趋势按 190 个横向点记录，约 3 分 47 秒一个点，刚启动会留白，断电清空。
4. 配好真实 Broker 后，检查 Home Assistant 自动发现、传感器单位与状态主题。断开网络超过 15 分钟，核对本地显示、运行时间和曲线连续性，再恢复网络检查当前值。分别验证断电遗嘱、证书不匹配时拒绝连接以及 OTA。
