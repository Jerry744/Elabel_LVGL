# Elabel LVGL UI

Elabel 固件界面和 SquareLine 设计素材统一在 `main` 维护。固件仓库用 Git 子模块 `components/elabel_ui` 锁定一个提交，中英文构建使用同一份提交。

| 内容 | 位置 |
| --- | --- |
| 共用页面、组件和公开接口 | `firmware/` |
| 两种固件都需要的图片、字体 | `firmware/images/`、`firmware/fonts/` |
| 英文文案、布局参数和图片 | `i18n/en/firmware/` |
| 中文文案、布局参数和图片 | `i18n/zh/firmware/` |
| 对应语言的 SquareLine 工程和原始素材 | `i18n/en/squareline/`、`i18n/zh/squareline/` |

固件根据版本头中的 `LANGUAGE` 选择 `en` 或 `zh`，编译共用页面、图片和字体，再加入对应语言的图片。`unused-images/` 保留迁移时已有、当前页面未引用的导出图片。

Todo 右上角的 Wi-Fi 和月亮图标共用 `firmware/components/ui_todo_status.c`，在那里维护位图及位置。组件接收固件传入的同步中和睡眠状态，SquareLine 导出时保留该组件。

页面行为在 `firmware/screens/` 修改。文案、图片关联、字体选择和语言相关布局集中在各语言的 `ui_locale.h`。英文固件也需要共用中文字体，用于显示任务名等动态内容。

用对应目录的 `.sll` 打开 SquareLine 工程。导出到临时目录，再将选定的图片或设计变更同步到固件的共用或语言目录，避免整目录覆盖固件源码。两个设计工程保留各自的素材和历史备份，固件 CMake 只读取上表中的固件目录。

首次迁移以 Elabel M6 集成提交 `aec01d3c` 已使用的 UI 为准。SquareLine 工程分别来自旧英文分支 `652c70e` 和旧中文分支 `6280974`。

## 等宽数字

固件构建把 LVGL 自带的 Montserrat 8–48 px（偶数尺寸）替换为同名字库。生成器换入原字体 OpenType `tnum` 的十个字形，清除数字两侧的 kerning。共用前进宽度以旧比例数字的中位宽度为目标，保留足够空间容纳最宽的字形。非数字位图、字号、行高及非数字间字距沿用 LVGL。方正黑体 `ui_font_Chinese24` / `ui_font_Chinese32` 的数字原本等宽，两种语言继续直接用共用导出。

`tools/montserrat_tnum.json` 保存从 LVGL 附带 `Montserrat-Medium.ttf` 导出的 4-bpp 数字。安装 FontTools 4.61.1 和 lv_font_conv 1.5.3 后，在本仓库运行以下命令刷新该资源。普通固件构建只需要 ESP-IDF 自带的 Python 环境。

```sh
python3 tools/tabular_digits.py export /path/to/lvgl/scripts/built_in_font/Montserrat-Medium.ttf
```

生成器在固件构建目录重组完整字体。升级 LVGL 时重新检查 ASCII cmap、数字宽度和混排回归。SquareLine 导出后继续保留这条构建路径。更新方正黑体资源时重新检查两种字号的数字度量。
