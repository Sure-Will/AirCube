# AirCube v1.3 底板 · 嘉立创 EDA

这里对应原作者的 30 针 ESP32 底板。用 AD 对照时打开 [AirCube-Base-v1.3.PrjPcb](../../Base-v1.3/AirCube-Base-v1.3.PrjPcb)。两套工程独立编辑，修改不会自动同步。

## 首次导入专业版

1. 在本目录下准备 `Standard/` 和 `Pro/` 两个本机目录。已有 `Standard/AirCube-Base-v1.3-LCEDA.zip` 时，直接从第 3 步开始。
2. 从[开源广场](https://oshwhub.com/wandaeda/aircube)克隆工程。在标准版编辑器中右键自己的工程，选择「工程管理 → 下载」。将下载包命名为 `AirCube-Base-v1.3-LCEDA.zip`，放入 `Standard/`。
3. 打开嘉立创 EDA 专业版客户端。要将工作工程保存在本机，可在右上角设置中选择「半离线模式」。在开始页选择「导入嘉立创EDA（标准版）」，选中上面的 ZIP，一次导入原理图和 PCB。
4. 工程名填 `AirCube-Base-v1.3-LCEDA`，工程存放路径选本目录下的 `Pro/`。如果路径列表中没有该目录，先在「设置 → 客户端 → 工程路径」中添加。
5. 打开左侧图页树，确认同一块板下有原理图和 PCB，PCB 丝印为 `AirCube v1.3`。

以后从客户端工程列表打开已保存的专业版工程。保留标准版 ZIP 用于重新导入。Git 不同步 `Standard/` 和 `Pro/`，在另一台电脑重新导入原包只能得到原版设计。

参见嘉立创官方的[标准版导入说明](https://prodocs.lceda.cn/cn/import-export/import-easyeda/)和[客户端运行模式](https://prodocs.lceda.cn/cn/faq/client/)。
