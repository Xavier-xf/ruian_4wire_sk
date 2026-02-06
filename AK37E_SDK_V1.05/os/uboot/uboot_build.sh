# CROSS_COMPILE="/home/wxj/LiuJun/meiou_AK37D/tools/arm-anykav500-linux-uclibcgnueabi/bin/arm-anykav500-linux-uclibcgnueabi-"
CROSS_COMPILE="/opt/arm-anykav500-linux-uclibcgnueabi/usr/bin/arm-anykav500-linux-uclibcgnueabi-"

mkdir ../ubd
make O=../ubd/ anycloud_ak37e_config CROSS_COMPILE=$CROSS_COMPILE
make  O=../ubd/ all -j8 CROSS_COMPILE=$CROSS_COMPILE
