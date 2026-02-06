#!/bin/sh
# 一键自动编译打包


# 编译uboot
cd os/uboot/
# 定义AK_FB文件路径
# AK_FB="/home/xiaoxiao/workspace/ruian_4wire/sk/AK37E_SDK_V1.05/os/uboot/drivers/video/ak_fb.c"

# # 交互式选择LCD尺寸
# echo "Please select lcd inch?"
# select LCD in "7INCH" "10INCH"; do
#     echo "You have selected $LCD"
#     break
# done

# # 根据选择修改配置文件
# if [ "$LCD" = "7INCH" ]; then
#     sed -i 's/^#define RESET_7INCH_LCD.*/#define RESET_7INCH_LCD 1/' $AK_FB
# else
#     sed -i 's/^#define RESET_7INCH_LCD.*/#define RESET_7INCH_LCD 0/' $AK_FB
# fi
./uboot_build.sh
cd -
# 编译内核
cd os/kernel/
./kernel_build.sh
cd -
# 制作分区表
cd tools/envtool/
./build.sh
cd -
# 编译文件系统 并 打包成升级包：upgrade/MO_SKOS
cd upgrade
./make_image.sh
cd -
# 删除旧的usb烧录文件
echo "rm -rf tools/burntool/platform"
rm -rf tools/burntool/platform
# 把新的usb烧录文件拷贝到tools/burntool
echo "cp -rf upgrade/platform tools/burntool/"
cp -rf upgrade/platform tools/burntool/