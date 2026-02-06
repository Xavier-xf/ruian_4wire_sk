#!/bin/sh

# 制作根文件系统，拷贝库、脚本、驱动等文件到根文件系统下
make_rootfs()
{
        cd ../rootfs/
        ./rootfs_build.sh
        cd -
}

# #创建一个用于保存升级文件的目录
create_platform()
{
	if [ -d "platform" ]; then
                echo "remove platform dir"
                rm -rf "platform"
                mkdir "platform"
        else
                echo "mkdir "rootfs""
                mkdir "platform"
        fi
}

# 制作config、tuya、data可读写分区的镜像文件
make_jffs2_images()
{
        ./mkfs.jffs2 -d ../rootfs/rootfs/etc/config -s 256 -e 4096 -m none -o platform/config.jffs2
        ./mkfs.jffs2 -d ../rootfs/rootfs/app/tuya -s 256 -e 4096 -m none -o platform/tuya.jffs2
        ./mkfs.jffs2 -d ../rootfs/rootfs/app/data -s 256 -e 4096 -m none -o platform/data.jffs2
}

# 制作usr、app、root只读分区的镜像文件
make_squashfs_images()
{
        mkdir -p tmpfs
        cp -af ../rootfs/rootfs/* tmpfs

        ./mksquashfs tmpfs/usr platform/usr.sqsh4 -noappend -comp xz
        ./mksquashfs tmpfs/app/app platform/app.sqsh4 -noappend -comp xz

        rm -rf tmpfs/usr/* tmpfs/etc/config/* tmpfs/app/tuya/* tmpfs/app/data/* tmpfs/app/app/*
        ./mksquashfs tmpfs/ platform/root.sqsh4 -noappend -comp xz

        rm -rf tmpfs
}

# 拷贝 uboot、设备树、uImage 到升级目录 platform/ 下
copy_uboot_kernel_images()
{
        cp  ../os/ubd/u-boot.bin                                                platform/
        cp  ../os/kbd/arch/arm/boot/dts/EVB_CBDM_AK3760E_V1.0.1_SRA_SK.dtb        platform/
        cp  ../os/kbd/arch/arm/boot/uImage                                      platform/
        chmod 744 platform/EVB_CBDM_AK3760E_V1.0.1_SRA_SK.dtb platform/uImage
}

# 拷贝 分区表、logo文件 到升级目录 platform/ 下
copy_env_logo_images()
{
        cp ../tools/envtool/env.img     platform/env_ak3760e_nor.img
        cp logo/LOGO.rgb           platform/
}

# 把 升级脚本 和 进度条显示程序 也放进去打包压缩
images_compress()
{
        cp ../rootfs/scripts/flash/update.nor.sh        platform/update.sh
        cp upgrade_progress/upgrade_progress            platform/
        rm -rf SRA_KEYOS 
        cd platform/
        tar -zcvf SRA_KEYOS *
        mv SRA_KEYOS ../
        cd ../
}

make_rootfs

create_platform

make_jffs2_images

make_squashfs_images

copy_uboot_kernel_images

copy_env_logo_images

images_compress


