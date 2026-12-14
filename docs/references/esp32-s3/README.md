# ESP32-S3 参考资料

画 [S3 A0 主控板](../../hardware/s3-a0.md#参考资料)原理图时对照的乐鑫官方资料。2026-12-14 从乐鑫官网下载，手册和指南取中文版，阅读重点见 S3 A0 硬件说明。文件版权归乐鑫所有，不适用本仓库的 MIT 许可。

| 文件 | 内容 | 版本 | 在线来源 |
| --- | --- | --- | --- |
| [esp-hardware-design-guidelines-zh_CN-master-esp32s3.pdf](esp-hardware-design-guidelines-zh_CN-master-esp32s3.pdf) | ESP32-S3 硬件设计指南，39 页 | v1.9，修订于 2026-11-27 | [中文网页版](https://docs.espressif.com/projects/esp-hardware-design-guidelines/zh_CN/latest/esp32s3/index.html)、[英文网页版](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/index.html) |
| [esp32-s3-wroom-1_wroom-1u_datasheet_cn.pdf](esp32-s3-wroom-1_wroom-1u_datasheet_cn.pdf) | ESP32-S3-WROOM-1/1U 技术规格书，51 页 | 1.8 | [中文 PDF](https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_cn.pdf)、[英文 PDF](https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf) |
| [SCH_ESP32-S3-DevKitC-1_V1.1_20221130.pdf](SCH_ESP32-S3-DevKitC-1_V1.1_20221130.pdf) | ESP32-S3-DevKitC-1 v1.1 原理图，2 页 | 文件名日期 2022-11-30 | [用户指南](https://docs.espressif.com/projects/esp-dev-kits/zh_CN/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html) |
| [PCB_ESP32-S3-DevKitC-1_V1.1_20220429.pdf](PCB_ESP32-S3-DevKitC-1_V1.1_20220429.pdf) | ESP32-S3-DevKitC-1 v1.1 PCB 布局图，5 页 | 文件名日期 2022-04-29 | 同上 |
| [ESP-VoCat_SCH_V1_2.pdf](ESP-VoCat_SCH_V1_2.pdf) | ESP-VoCat v1.2 原理图，6 页 | v1.2 | [用户指南](https://docs.espressif.com/projects/esp-dev-kits/zh_CN/latest/esp32s3/esp-vocat/user_guide_v1.2.html) |

DevKitC-1 用户指南的引脚表链接的是 20220413 版原理图，「相关文档」一节链接的是较新的 20221130 版，这里保存的是后者。硬件设计指南的在线 PDF 文件名中带 `master`，内容会随乐鑫更新而变化。定稿前以在线版为准，这里的副本用于离线查阅，并记录设计当时依据的版本。

在本目录运行 `sha256sum -c`，粘贴下列内容后按 Ctrl+D，可核对文件是否完整：

```text
5675f21d153ad06dadd11a2ed5447bb0a8bb0c53ba8f538101ccff109a9359d8  esp-hardware-design-guidelines-zh_CN-master-esp32s3.pdf
9f6fa1d2776611a7e83f983c02e2c538a67a5ec38a1b151b98ea8b46ee44dd39  esp32-s3-wroom-1_wroom-1u_datasheet_cn.pdf
f116b5d9f1fdce126e9a63d8450388eb11295d8322d831502fbc9729442b72e4  SCH_ESP32-S3-DevKitC-1_V1.1_20221130.pdf
3f67160841a5a730297b754befab33344c8fce5318950d688717dfc999dca562  PCB_ESP32-S3-DevKitC-1_V1.1_20220429.pdf
2899d14123a3be2ee7a28110370e629a7e1173e9629c6d67f87a379e044951be  ESP-VoCat_SCH_V1_2.pdf
```
