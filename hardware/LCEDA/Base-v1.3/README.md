# AirCube v1.3 底板 · 嘉立创 EDA

本工程由 [Wandaeda 的 AirCube 空气检测站](https://oshwhub.com/wandaeda/aircube)标准版工程导入嘉立创 EDA 专业版，整理了板子、原理图、图页和 PCB 名称。原项目页标注 CERN Open Hardware License。用 AD 对照同一块 30 针 ESP32 底板时，打开 [AirCube-Base-v1.3.PrjPcb](../../Base-v1.3/AirCube-Base-v1.3.PrjPcb)。两套工程独立编辑，修改不会自动同步。

## 打开专业版工程

拉取仓库后，在专业版客户端的半离线模式下打开 [AirCube-Base-v1.3-LCEDA.eprj3](Pro/AirCube-Base-v1.3-LCEDA/AirCube-Base-v1.3-LCEDA.eprj3)。保留同目录的 `sch/` 和 `pcb/`，它们与工程索引一起随 Git 同步。

在「AirCube 底板」下，展开「电路设计」并双击「原理图」查看接线，双击「PCB」查看布局和走线。

## 从标准版原包重新导入

仅在需要一份原始设计副本时执行。将副本保存在独立目录，避免覆盖已同步的工程。

1. 在本目录下准备本机目录 `Standard/`。已有 `Standard/AirCube-Base-v1.3-LCEDA.zip` 时，直接从第 3 步开始。
2. 从[开源广场](https://oshwhub.com/wandaeda/aircube)克隆工程。在标准版编辑器中右键自己的工程，选择「工程管理 → 下载」。将下载包命名为 `AirCube-Base-v1.3-LCEDA.zip`，放入 `Standard/`。
3. 打开嘉立创 EDA 专业版客户端。要将工作工程保存在本机，可在右上角设置中选择「半离线模式」。在开始页选择「导入嘉立创EDA（标准版）」，选中上面的 ZIP，一次导入原理图和 PCB。
4. 给副本取一个新名称，工程存放路径选本目录下的 `Pro/`。如果路径列表中没有该目录，先在「设置 → 客户端 → 工程路径」中添加。
5. 打开左侧图页树，确认同一块板下有原理图和 PCB，PCB 丝印为 `AirCube v1.3`。

Git 忽略 `Standard/` 下的原包和 `Pro/` 下其他名称的工程副本。

参见嘉立创官方的[标准版导入说明](https://prodocs.lceda.cn/cn/import-export/import-easyeda/)和[客户端运行模式](https://prodocs.lceda.cn/cn/faq/client/)。
