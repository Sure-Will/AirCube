# AirCube 上游资料

[`aircube/`](aircube/) 保存 [ohdarling/AirCube](https://github.com/ohdarling/AirCube) 的完整 Git 文件快照。2026-12-14 从 `master` 导入，含英文和中文说明、图片、原版脚本与固件、原理图、Gerber、5 个 STL 和 [MIT 许可原文](aircube/LICENSE)。

| 核对项 | Git 对象 |
| --- | --- |
| 上游提交 | [`1422ef642f55e2200da29081c7ca84752b2e8b00`](https://github.com/ohdarling/AirCube/tree/1422ef642f55e2200da29081c7ca84752b2e8b00) |
| 原版目录树，61 个文件 | `55293e05584f291faf94966206c46545f7c86e97` |

在仓库根目录运行 `git rev-parse HEAD:source-materials/upstream/aircube` 可对照目录树哈希，覆盖路径、文件内容和执行位。原版脚本会生成配置，日常编译请使用 [工作版固件](../../firmware/)。

[嘉立创开源广场的项目页](https://oshwhub.com/wandaeda/aircube) 另标注 CERN Open Hardware License，提供「打开设计图」入口。上游快照只包含 GitHub 提交内的文件。由标准版工程转换的[嘉立创 EDA 专业版工程](../../hardware/LCEDA/Base-v1.3/README.md)单独随仓库同步。[底板工作目录](../../hardware/Base-v1.3/) 保存原理图 PDF、制造包和本项目整理的 AD 工程引用。嘉立创导出的 AD 原理图和 PCB 仅供本机使用，文件名及核对记录见[底板说明](../../docs/hardware/v1.3.md#altium-designer-底板工程)。
