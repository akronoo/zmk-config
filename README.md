# \`\`\`\`\`\`\`\`\`\`11Ky89 ZMK 键盘配置

本仓库是 **Ky89（左手 `kawvin split89L BLE v1` / 右手 `kawvin split89B BLE v1`）** 分体无线机械键盘的 [ZMK](https://zmk.dev/) 用户配置，基于 [`kawvin/zmk-ky89`](https://github.com/kawvin/zmk-ky89) 迁移并做了键位与构建修正。通过 GitHub Actions 自动编译，产出可直接拖拽刷入的 `.uf2` 固件。

---

## 目录

- [硬件规格](#硬件规格)
- [仓库结构](#仓库结构)
- [固件构建](#固件构建)
- [刷固件指南](#刷固件指南)
- [键位配置说明](#键位配置说明)
- [系统配置说明](#系统配置说明)
- [键位图](#键位图)
- [常见问题与已知状况](#常见问题与已知状况)

---

## 硬件规格

| 项目     | 规格                                                                                                                                                                 |
| ------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| 键盘型号   | Ky89，左手主板 `kawvin split89L BLE v1`，右手主板 `kawvin split89B BLE v1`                                                                                                   |
| 结构     | 左右分体，无线 BLE 直连（无 dongle）                                                                                                                                           |
| 主控     | 左右各一块 `nice_nano_v2`（nRF52840，蓝牙 5.0）                                                                                                                              |
| 角色     | 左手 = BLE Central（主控，带屏幕），右手 = BLE Peripheral                                                                                                                       |
| 键数     | 89 键，6 行，每行键数 `[15, 15, 16, 15, 15, 13]`                                                                                                                           |
| 矩阵     | 17 列 × 6 行逻辑矩阵，`zmk,matrix-transform`（`boards/shields/ky89/ky89.dtsi`），非 physical layout，因此**不支持 ZMK Studio**                                                      |
| 旋钮     | 无（PCB 预留 EC11 焊盘，但本设备未装配旋钮，固件已关闭 EC11 与 sensor-bindings）                                                                                                          |
| 屏幕     | 左手左上角 0.91 寸 SSD1306 OLED，`128×32`，I2C 地址 `0x3c`，SDA=`P0.17` / SCL=`P0.20`，4 针 `GND / VCC / SCK / SDA`（无硬件 RST 脚）                                                  |
| USB 识别 | `VID_1D50&PID_615E`，USB 产品字符串 `Ky89`，枚举为 HID 键盘 / 消费控制 / 鼠标三个集合（ZMK 默认 VID/PID，Windows 设备管理器通常显示为「USB 输入设备」，需查 `DEVPKEY_Device_BusReportedDeviceDesc` 才能看到 `Ky89`） |
| 供电     | 电池 + USB，`CONFIG_ZMK_EXT_POWER=y`                                                                                                                                  |

> 屏幕物理方向为横向长条，`build.yaml` 中方案 13 注释里的「竖向」是作者命名习惯；当前固件按横向 `128×32` 输出，未启用 `lv_disp_set_rotation`。

---

## 仓库结构

```text
.
├── build.yaml                      # GitHub Actions 构建矩阵（选择硬件组合）
├── config/
│   ├── ky89.keymap                 # 键位映射（3 层）
│   ├── ky89.conf                   # 全局 Kconfig 功能开关
│   ├── ky89.json                   # keymap-drawer 物理布局定义
│   └── west.yml                    # ZMK 源码分支与依赖
├── boards/shields/
│   ├── ky89/                       # 键盘 shield：设备树、矩阵、Kconfig
│   │   ├── ky89.dtsi               # 17×6 矩阵映射
│   │   ├── ky89_left.overlay       # 左手：I2C/OLED、6×8 GPIO 矩阵
│   │   ├── ky89_right.overlay      # 右手：GPIO 矩阵
│   │   ├── ky89_left.conf          # 左手专用 Kconfig（默认全注释）
│   │   ├── ky89_right.conf         # 右手专用 Kconfig（默认全注释）
│   │   └── Kconfig.defconfig       # 左手 central 角色与设备名 "Ky89"
│   ├── display-091-drum/           # 敲鼓主题状态屏（当前方案 13 默认）
│   └── display-091-cat/            # 猫咪主题状态屏（备选）
├── .github/workflows/
│   ├── build.yml                   # 固件构建（固定 @v0.3）
│   └── draw-keymaps.yml            # 键位图自动生成
├── keymap-drawer/                  # 自动生成的 ky89.svg / ky89.yaml
└── zephyr/module.yml               # Zephyr 模块声明
```

---

## 固件构建

### 构建来源

`config/west.yml` 沿用上游的 ZMK 鼠标键分支（当前配置已移除鼠标键层，保留该分支以维持与既有构建工作流兼容）：

```yaml
remotes:
  - name: zmkfirmware
    url-base: https://github.com/petejohanson
projects:
  - name: zmk
    remote: zmkfirmware
    revision: feat/pointers-move-scroll
    import: app/west.yml
```

`.github/workflows/build.yml` 使用 `zmkfirmware/zmk/.github/workflows/build-user-config.yml@v0.3`。**不要改成 `@main`**：该分支缺少 `CONFIG_ZMK_BOARD_COMPAT=y`，`@main` 工作流的兼容检查会失败。

### 构建方案

编辑 `build.yaml` 的 `include` 列表选择方案，推送到 `main` 即自动构建：

| 方案           | shield                                      | 说明              |
| ------------ | ------------------------------------------- | --------------- |
| 11（已注释）      | `ky89_left`                                 | 系统自带状态屏 / 不启用屏幕 |
| 12（已注释）      | `ky89_left display_091_cat`                 | 猫咪主题，横向 128×32  |
| **13（当前启用）** | `ky89_left display_091_drum` / `ky89_right` | 敲鼓主题，手感与显示兼顾，推荐 |
| 13 调试版（已关闭） | `ky89_left display_091_drum` + `snippet: zmk-usb-logging` | 需要抓日志时取消 `build.yaml` 中注释重新启用 |
| 重置固件         | `settings_reset`                            | 仅清除 BLE 配对与设置   |

每次成功构建在 Actions run 的 `firmware` artifact 中产出三个文件：

- `ky89_13_LeftWithDrum.uf2` —— 刷**左手**（带 OLED 的半边），日常正式版
- `ky89_13_Right.uf2` —— 刷**右手**
- `ky89_重置固件.uf2` —— 重置用，不是日常固件

（调试版 `ky89_13_LeftWithDrum_Debug.uf2` 的构建目标当前已注释关闭，按需启用。）

---

## 刷固件指南

使用 UF2 拖拽方式，无需额外软件。建议**先刷右手，再刷左手**。

1. 用支持数据传输的 USB 线连接要刷的半边到电脑。
2. **进入 bootloader**：快速**双击主控板上的 RST（复位）键**，Windows 会出现可移动磁盘 **`NICENANO`**。
   - 备选方式（无需找物理按键）：按住 Qwerty 底行第 5 键 `DEL`（`&lt 2 DEL`）进入 Control 层，再按最左上角键（绑定 `&bootloader`），同样会进入 `NICENANO`。
   - 若双击无反应：换数据线/USB 口，或用镊子快速双击短接 `RST` 与 `GND` 焊盘。
3. 将对应 `.uf2` 拖入 `NICENANO` 盘：
   - 右手 → `ky89_13_Right.uf2`
   - 左手 → `ky89_13_LeftWithDrum.uf2`
4. 复制完成后板子自动重启、盘符消失即刷写成功。**Windows 常弹出「0x800701B1：指定不存在的设备」或「文件复制错误」，这是 UF2 边收边写、写完立即重启卸载盘符导致的正常现象，点「取消」即可**；判断成功以盘符消失后键盘可正常输入、左手 OLED 点亮为准。
5. 两边都刷完后拔掉 USB，同时给两边上电（或同时按一下两边复位键），ZMK 自动完成 BLE 配对，左手为主控直连右手。

### 调试固件（USB CDC ACM 日志，条件编译）

**当前 debug 构建目标已关闭**（`build.yaml` 中已注释），默认只构建正式版。正式版**不编译** USB CDC ACM 与日志代码，以免增加静态功耗、阻碍深度睡眠（ZMK 官方明确警告 USB logging 会明显缩短电池续航）。需要抓启动日志时，取消 `build.yaml` 中 debug 目标的注释，按条件编译单独产出调试版：

- `build.yaml` 的 `ky89_13_LeftWithDrum_Debug` 目标使用 `snippet: zmk-usb-logging` + `cmake-args: -DCONFIG_KY89_DEBUG=y`。
- `boards/shields/ky89/Kconfig.shield` 定义 `config KY89_DEBUG`（默认 `n`）。
- `boards/shields/display-091-drum/custom_status_screen.c` 中 `LOG_MODULE_REGISTER` 与启动标记日志由 `#if IS_ENABLED(CONFIG_KY89_DEBUG)` 包裹，正式版编译期直接剔除。

使用步骤：

1. 只把 `ky89_13_LeftWithDrum_Debug.uf2` 刷入**左手**（右手固件不变）。
2. USB 线连接左手，在 Windows 设备管理器「端口 (COM 和 LPT)」中找到 `USB Serial Device (COMx)`。
3. 用 PuTTY / Tera Term 打开该串口，波特率 115200，然后按一下 RST 即可看到启动日志；出现 `Ky89 debug build: USB CDC ACM logging active (128x32 status screen)` 表示调试版已生效。
4. 抓完日志**务必刷回正式版** `ky89_13_LeftWithDrum.uf2`，恢复续航。

### 遇到配对问题

- 连左手 USB → 按住 `DEL` 进 Control 层 → 按第二行第 1 键 `&bt BT_CLR` 清除配对 → 两边同时重启重新配对。
- 必要时才刷 `ky89_重置固件.uf2` 清除全部蓝牙绑定与设置，**刷完重置固件后必须再刷回正常固件**。

### 如何确认板上装的是哪个版本

进入 `NICENANO` 后盘内三个固定文件不能用来判断固件新旧：

| 文件             | 说明                                                          |
| -------------- | ----------------------------------------------------------- |
| `INDEX.HTM`    | 跳转到 nice!nano 文档页，永远不变                                      |
| `INFO_UF2.TXT` | Bootloader 版本 / 板型 / SoftDevice 版本，与键盘固件无关                  |
| `CURRENT.UF2`  | Bootloader 导出的**当前板上闪存完整备份**（含 SoftDevice + 应用），可用来对比板上现装固件 |

判断是否为最新版本：比对 GitHub Actions 最新成功 run 中 `firmware` artifact 的 `.uf2` 大小 / MD5，或与 `CURRENT.UF2` 逐块比对应用区数据。

---

## 键位配置说明

`config/ky89.keymap` 精简为 3 层，每层 89 个绑定，与 `ky89.dtsi` 矩阵严格对应。

| 层 | 名称       | 用途                                                                                                                                                                                           | 入口                         |
| - | -------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------- |
| 0 | Qwerty   | 主输入层，顶行已含 `1–0` 与 `F1–F12`                                                                                                                                                                   | 默认                         |
| 1 | Function | 笔记本式 Fn 行：顶行 F1–F6 对应位置映射为多媒体键（`FN+F1` 静音、`FN+F2` 音量−、`FN+F3` 音量+、`FN+F4` 亮度−、`FN+F5` 亮度+、`FN+F6` 播放/暂停）；`FN+~`（GRAVE）为 `ENTER`；`FN+1/2/3/4` 为 `7` / `8` / `9` / `0`；`FN+W/A/S/D` 为上/左/下/右方向键；`FN+R/T/F/G` 为 `HOME` / `PG_UP` / `END` / `PG_DN`；其余按键全部透传 | 左手 FN（`&mo 1`）或右手 PAUSE 长按（`&lt 1 PAUSE_BREAK`） |
| 2 | Control  | 系统控制：蓝牙清配对/选通道、开关电源、切换 USB/BLE 输出、返回 Qwerty、进入 bootloader                                                                                                                                    | 按住 DEL（`&lt 2 DEL`）或右手 PRTSC 长按（`&lt 2 PRINTSCREEN`） |

### 相对上游的定制

1. **修复 FN 错位**：原版 FN 绑定 `&to 1` 会锁定进入 Number 层（重映射字母区 30 键），造成「按 FN 后键位基本错位」。现改为按住临时进 Function 层，松开即回 Qwerty，消除了卡层。
2. **移除全部 14 个 combo**：原版「同时按相邻两键出括号/问号」的 combo 已全部删除，键位图中不再有蓝色小方框。
3. **F / V 改为普通键**：原 `&lt 2 F`、`&lt 3 V` 的目标层对应位置为 `&trans`，形成 hold-tap 自引用导致按下/释放事件异常，现改为 `&kp F`、`&kp V`。
4. **精简为 3 层**：删除无入口的 mouse 层（及 `CONFIG_ZMK_MOUSE` 与鼠标键 include）、冗余的 Number 小键盘层与仅 5 键的 Symbol 层；原两颗空格键改为普通 `&kp SPACE`，底行原 `&lt 1 INS` 改为普通 `&kp INS`（不再兼作层切换）；底行 `&lt 2 DEL` 与顶行右侧两个 layer-tap 构成当前的层入口。
5. **Function 层清空重排**：移除原 F7–F12、`END_ENTER` / `END_SEMI_ENTER` 宏及 `^ & * ( )` 符号，改为笔记本式 Fn 行——顶行 F1–F6 对应位置分别绑定 `C_MUTE` / `C_VOL_DN` / `C_VOL_UP` / `C_BRI_DN` / `C_BRI_UP` / `C_PLAY_PAUSE`，数字行 `` ` ``（GRAVE）对应位置绑定 `ENTER`，1/2/3/4 对应位置绑定 `N7` / `N8` / `N9` / `N0`，W/A/S/D 对应位置绑定 `UP_ARROW` / `LEFT_ARROW` / `DOWN_ARROW` / `RIGHT_ARROW`，R/T/F/G 对应位置绑定 `HOME` / `PG_UP` / `END` / `PG_DN`，其余全部 `&trans`；直接按仍输出原键，按住 FN 再按则输出多媒体键、数字 7–0、方向键或翻页导航键；随之删除不再使用的自定义宏与行为定义。
6. **无旋钮**：移除各层 `sensor-bindings`、全局 `CONFIG_EC11` 以及左右 overlay 中的 EC11 节点，避免未装配旋钮的悬空引脚误触发。
7. **右手 FN / MUTE 改为 layer-tap**：顶行右侧原 FN 改为 `&lt 2 PRINTSCREEN`（轻按 PrtSc，长按进 Control 层）；顶行最右原 `C_MUTE` 改为 `&lt 1 PAUSE_BREAK`（轻按 Pause，长按进 Function 层）。第三行最左（左手区）仍为 `&mo 1`（按住进 Function 层）；静音改由 `FN+F1` 触发。
8. **Control 层快捷操作**：左上角与第一行第 13 键为 `&bootloader`；第二行第 1 键 `&bt BT_CLR`，第 2–6 键 `&bt BT_SEL 0..4`；第三行第 2 键 `&ext_power EP_TOG`；第五行第 2 键 `&out OUT_TOG`；第一行第 14 键 `&to 0` 返回主层。

---

## 系统配置说明

`config/ky89.conf` 主要参数：

```kconfig
CONFIG_BT_MAX_CONN=5
CONFIG_BT_MAX_PAIRED=5
CONFIG_ZMK_SPLIT_BLE_CENTRAL_PERIPHERALS=1   # 左手 BLE 直连右手
CONFIG_ZMK_HID_REPORT_TYPE_NKRO=y            # 全键无冲（BLE 首次启用须清配对刷新描述符）
CONFIG_BT_CTLR_TX_PWR_PLUS_8=y               # 提高发射功率，改善左右通讯
CONFIG_ZMK_DISPLAY=y                         # OLED
CONFIG_ZMK_EXT_POWER=y                       # 外部电源控制
CONFIG_ZMK_KSCAN_DEBOUNCE_PRESS_MS=5
CONFIG_ZMK_KSCAN_DEBOUNCE_RELEASE_MS=5
CONFIG_ZMK_BATTERY_REPORT_INTERVAL=30
CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING=y

# 屏幕与电源管理（idle 息屏）
CONFIG_ZMK_IDLE_TIMEOUT=15000                # 15 秒无操作进入 idle 并息屏
CONFIG_ZMK_DISPLAY_BLANK_ON_IDLE=y
CONFIG_ZMK_SLEEP=y                           # 深度睡眠
CONFIG_ZMK_IDLE_SLEEP_TIMEOUT=3600000        # 全局 60 分钟（drum 主题另设为 30 分钟）
```

`boards/shields/display-091-drum/display_091_drum.conf` 另含 `CONFIG_ZMK_DISPLAY=y`、`CONFIG_BT_CTLR_TX_PWR_PLUS_8=y`、`CONFIG_BT_BAS=n`、`CONFIG_ZMK_IDLE_SLEEP_TIMEOUT=1800000` 等。

如需屏幕常亮，可将 `CONFIG_ZMK_DISPLAY_BLANK_ON_IDLE=n`、`CONFIG_ZMK_SLEEP=n`（代价是电池续航明显下降）。

---

## 键位图

![Ky89 三层级位图](keymap-drawer/ky89.svg)

`.github/workflows/draw-keymaps.yml` 在 `config/*.keymap` 变更时自动运行 [keymap-drawer](https://github.com/caksoylar/keymap-drawer)，结合 `config/ky89.json` 的物理布局定义，生成并提交：

- `keymap-drawer/ky89.svg` —— 可视化键位图（Qwerty / Function / Control 三层）
- `keymap-drawer/ky89.yaml` —— 键位数据（YAML）

图中的 `▽` 表示 `&trans`（透传至下层）；若日后重新启用 combo，组合键会以蓝色小方框标在参与组合的两键中间。

---

## 常见问题与已知状况

- **设备管理器找不到「Ky89」**：ZMK 默认使用 `VID_1D50&PID_615E`，Windows 显示为通用「USB 输入设备」；名称存在 USB 产品字符串（`DEVPKEY_Device_BusReportedDeviceDesc`）中。
- **不支持 ZMK Studio**：`ky89.dtsi` 使用 `zmk,matrix-transform` 而非 physical layout，且未启用 Studio RPC，改键位需通过源码编译。
- **全键无冲（NKRO，已实机验证可用）**：已启用 `CONFIG_ZMK_HID_REPORT_TYPE_NKRO=y`（取代默认 6 键 HKRO 报告），系统内可同时按下任意多键。注意 NKRO 会改变 HID 报告描述符，Windows 蓝牙 HID 驱动在配对时缓存旧描述符且不会自动刷新，因此**从 HKRO 切到 NKRO（或反之）后，BLE 下可能出现「显示已连接但按键无反应」**。解决办法是刷新描述符：按住 `DEL` 进 Control 层按 `&bt BT_CLR`，同时在 Windows「设置 → 蓝牙和设备 → 设备」中删除 `Ky89`，两边重启后重新配对即可恢复正常（已实机验证）。另外 NKRO 非 Boot Keyboard 协议，部分 BIOS/UEFI 设置界面可能无法输入，此时可临时改用 USB 或移除该配置回退 6 键 HKRO。
- **深度睡眠屏幕可能无法唤醒**：ZMK 已知问题；如出现可按 RST 或重新插拔 USB，或关闭 `CONFIG_ZMK_SLEEP`。
- **竖屏显示**：当前固件按横向 `128×32` 输出，`display-091-drum/custom_status_screen.c` 中 `lv_disp_set_rotation(NULL, LV_DISP_ROT_90)` 被注释；若屏幕物理竖装，需启用旋转并重新排布控件坐标。
- **本仓库实例的硬件排查记录**：该键盘左手 OLED 在启动日志中报 `i2c_nrfx_twi: Error on I2C line occurred for message 0` + `ssd1306: Failed to write command`，已通过息屏/控件/SDA-SCL 对调/I2C 地址 `0x3d` 等固件测试排除软件原因，指向屏幕焊接、供电或模组本身故障；另 CAPS 键（`RC(3,0)`）按下无反应，配置合法，同样指向硬件。
- **提交历史**：本仓库全部提交作者与提交者统一为匿名 `anonymous <anonymous@users.noreply.github.com>`；GitHub Actions 自动提交的键位图记录可能带 `github-actions[bot]`。

---

## 致谢

硬件与原始配置来自 [kawvin/zmk-ky89](https://github.com/kawvin/zmk-ky89)，固件基于 [ZMK Firmware](https://github.com/zmkfirmware/zmk) 及 [petejohanson 的鼠标键分支](https://github.com/petejohanson/zmk/tree/feat/pointers-move-scroll)。
