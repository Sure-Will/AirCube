# AirCube 原生固件

打开仓库根目录的 [AirCube.code-workspace](../../AirCube.code-workspace)。工作区直接进入本目录，Mac 和 Windows 共用源码、CMake 和 [sdkconfig.defaults](sdkconfig.defaults)。使用经典 ESP32、4 MB Flash、DIO 40 MHz，CPU 80 MHz。SDK 固定选用 ESP-IDF v5.5.6，方便与 [ESPHome 验证版](../../docs/firmware/README.md) 对照。

## 日常开发

1. 在 VS Code 状态栏确认显示 `ESP-IDF v5.5.6` 和 `esp32`。首次使用或出现 `InvalidSetup` 时，打开命令面板，运行 **ESP-IDF: Select Current ESP-IDF Version**，选择 v5.5.6。
2. 运行 **ESP-IDF: Build Your Project**。也可先运行 **ESP-IDF: Open ESP-IDF Terminal**，再执行下面的命令。单独编译无需连接开发板。

```sh
idf.py --version
idf.py build
idf.py size
```

在普通终端里也可以从仓库根目录执行以下命令。

```sh
cd firmware/esp-idf
eim run "idf.py build" v5.5.6
```

编译产物包括 `build/aircube.bin`、`build/bootloader/bootloader.bin`、`build/partition_table/partition-table.bin`。C/C++ 补全读取 `build/compile_commands.json`。工作区关闭了通用 CMake 的自动配置和 STM32Cube 的自动识别与 clangd，其他工程沿用各自设置。

## 新电脑首次配置

先安装 VS Code、Git 和 [乐鑫安装管理器 EIM](https://docs.espressif.com/projects/idf-im-ui/en/latest/cli_installation.html)。Mac 已有 EIM 时可以跳过安装。两端分别安装本机工具链。

| 系统 | 安装 EIM |
| --- | --- |
| macOS，使用 Homebrew | 先运行 `brew tap espressif/eim`，再运行 `brew install espressif/eim/eim` |
| [Windows](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/windows-setup.html) | `winget install Espressif.EIM-CLI`，安装后重开终端 |

在仓库根目录执行以下命令。已有 v5.5.6 的电脑先用 `eim list` 核对，存在且状态正常时跳过 `eim install`。Windows 若缺少前置依赖，可按 EIM 提示安装。

```sh
code --install-extension espressif.esp-idf-extension
code --install-extension ms-vscode.cpptools
eim install -i v5.5.6 -t esp32 --idf-features ide
code AirCube.code-workspace
```

按[扩展安装说明](https://docs.espressif.com/projects/vscode-esp-idf-extension/en/latest/installation.html)在每台电脑上选择一次 SDK。真实路径和串口只在本机设置。扩展生成的 `.vscode/`、`sdkconfig` 和 `build/` 均被 Git 忽略。共享配置修改写入 `sdkconfig.defaults`。已有 `sdkconfig` 的值优先，需重新应用默认值时，先备份本地自定义配置，再执行 `idf.py set-target esp32` 和 `idf.py build`。

## 上板检查

接线前按 [v1.3 硬件核对表](../../docs/hardware/v1.3.md) 确认 SDA、SCL 上拉到 3.3 V，尤其注意原板上由 5 V 供电的 BH1750 模块。连接 USB 数据线，按实际端口执行 `idf.py -p PORT flash monitor`。将 `PORT` 替换成 Mac 的 `/dev/cu.*` 或 Windows 的 `COMx` 端口名。串口为 115200，按 `Ctrl+]` 退出监视器。

[main.cpp](main/main.cpp) 在 FreeRTOS 主任务中初始化 I²C，SDA 为 GPIO21，SCL 为 GPIO22。启动时只探测下表两个地址，之后每 10 秒采样一次。

| 传感器 | 地址 | 串口验收 |
| --- | --- | --- |
| [SHT31](https://admin.sensirion.com/media/documents/213E6A3B/63A5A569/Datasheet_SHT3x_DIS.pdf) | `0x44` | 温度与相对湿度均通过 CRC 后输出，不预置补偿 |
| [BH1750](https://www.mouser.com/datasheet/2/348/bh1750fvi-e-186247.pdf) | `0x23` | 单次高分辨率采样，遮挡后照度应下降 |

缺一颗时另一颗仍可采样。两颗都未找到时记录原因并结束采集，断电检查接线后重新启动。采样失败会记录错误，跳过本次读数。LCD、触摸、颗粒物、CO₂、联网和 OTA 仍由 ESPHome 版本验证。两套固件烧录到同一块板会相互替换，切换时通过 USB 写入完整固件。

## 不接硬件测试

[measurements.c](main/measurements.c) 只依赖标准 C。用带有本机 C 编译器和 CMake 的普通终端，从仓库根目录运行以下命令。测试覆盖温湿度和光照换算、CRC 损坏以及失败时不改写结果。

```sh
cmake -S firmware/esp-idf/tests -B private/native-tests
cmake --build private/native-tests --config Release
ctest --test-dir private/native-tests -C Release --output-on-failure
```

2026-12-14 已在 macOS arm64 和 Windows 11 上通过主机测试、ESP-IDF 命令行构建及 VS Code 扩展构建。实物验收仍待完成。
