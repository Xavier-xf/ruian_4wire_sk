```markdown
# ruian_4wire_sk

睿安 4 线可视门铃 SK 版本固件项目  
基于 Anyka AK37E 平台，包含内核、文件系统、应用层程序。


## 编译环境要求

- **交叉编译工具链**：arm-anykav500-linux-uclibcgnueabi-（位于 `/opt/arm-anykav500-linux-uclibcgnueabi/bin/`）
- **系统**：Ubuntu 18.04 / 20.04 推荐
- **必要工具**：make、gcc、bash、mkfs.jffs2、mksquashfs、tar 等

## 内核 / 系统编译步骤

使用 `auto_build.sh` 一键完成内核、uboot、文件系统制作及升级包生成。

```bash
# 进入项目根目录
cd ~/workspace/ruian_4wire/sk

# 一键编译 uboot + kernel + 分区表 + 文件系统 + 打包升级包
./auto_build.sh
```

**生成结果**：升级包位于 `upgrade/MO_SKOS`（或 `upgrade/SRA_KEYOS.tar.gz` 等，根据脚本最终输出命名）

### 设备树调整（7寸 / 8寸 / 10寸）

- 根据实际硬件选择打开或注释对应的 LCD 节点
- 主要修改文件：`os/kernel/arch/arm/boot/dts/EVB_CBDM_AK3760E_V1.0.1_SRA_SK.dts` 或相关 dtsi
- 7寸：sat070at30_leo
- 8寸：ryan8cp40
- 10寸：ryan101cp40
- 同时注意修改 `anycloud_ak37d_lcd.dtsi` 中的相关节点，避免设备树超出分区大小

## 应用层编译与打包

应用层代码位于 `app_SRA_704MAHT_fenqu_men`

```bash
cd app_SRA_704MAHT_fenqu_men

# 全量编译（推荐）
./build.sh -all
```

**主要选项说明**

```bash
./build.sh -all      # 完整编译（字库、图标、铃声、程序）
./build.sh -kernel   # 编译并生成 SD 卡升级包
./build.sh -clean    # 清理编译中间文件
./build.sh -bk       # 备份当前版本代码
./build.sh -CAR      # 将编译好的应用拷贝到 SDK 的 rootfs 路径并触发 SDK 打包
```

### 屏幕尺寸与功能宏配置

在 `layout/version.h` 中修改以下宏：

- `#define SCREEN_INCH`：选择 7寸 或 10寸 TP（影响触摸屏适配）
- `#define _PLATFORM_800_1280`（在 temp/CMakeLists.txt 中）：
  - 0 = 7寸
  - 1 = 10寸
- 其他可选宏：
  - `HAIWEI_PHOTO`：切换通用 UI / 海威定制 UI
  - `WS73_WIFI`：切换新旧 WiFi 模块（ws73v100 / hi3881）

## 升级方式

1. 将生成的升级包（通常为 `MO_SKOS` 或 `SRA_KEYOS.tar.gz`）拷贝到 SD 卡根目录
2. 设备进入 U-Boot 命令行（串口中断）
3. 执行升级命令（根据实际脚本命名）：
   ```
   sd_upgrade
   ```
4. 等待 LCD 进度条完成，设备自动重启

## 注意事项

- 交叉编译工具链路径必须正确，否则编译失败
- 升级包文件名敏感，请严格按照脚本输出文件名使用
- 7寸/10寸屏切换需同时调整设备树和应用层宏，否则会出现显示或触摸异常
- 建议每次重要修改后使用 `./build.sh -bk` 进行版本备份
- 如需定制 VM 版本，请参考《VM定制版本说明》文档

---

如遇编译环境、路径、工具链等问题，请在 issue 中提供详细报错信息。
