#!/bin/sh



mount_sdcard()
{   
    if [ -d /mnt/.upgrade ]; then
        echo "/mnt/.upgrade exit"
        umount /mnt/.upgrade
    else
        echo "mkdir /mnt/.upgrade"
        mkdir /mnt/.upgrade
    fi
    
    echo "mount /dev/mmcblk0 /mnt/.upgrade"
    mount /dev/mmcblk0 /mnt/.upgrade
}

decompress_firmware()
{
    echo "decopress $1"
    echo "rm -rf /mnt/.upgrade/tmp"
    rm -rf /mnt/.upgrade/tmp

    echo "mkdir /mnt/.upgrade/tmp"
    mkdir /mnt/.upgrade/tmp

    cd /mnt/.upgrade
    echo "tar -xvf $1 -C /mnt/.upgrade/tmp"
    tar -xvf $1 -C /mnt/.upgrade/tmp
    cd /
}

run_sd_bin()
{
    echo "/mnt/.upgrade/tmp/SRA_KEY.BIN &"
    # /mnt/.upgrade/tmp/SRA_KEY.BIN &
}

run_flash_bin()
{
    if [ -f /etc/config/run/SRA_KEY.BIN ]; then 

        echo "/etc/config/run/SRA_KEY.BIN &"
        # /etc/config/run/SRA_KEY.BIN &
        
    else
        log -e "/etc/config/run/SRA_KEY.BIN not found"
    fi
}

run_bin_app()
{

    if [ -f /mnt/.upgrade/tmp/SRA_KEY.BIN ];then
        run_sd_bin;
    else
        run_flash_bin;
    fi
}

tar_sdk_to_app()
{
    rm -rf -v /mnt/.upgrade/*SDK.OS

    cd /mnt/.upgrade/tmp
    echo  "tar -cvf SRA_KEY.OS SRA_KEY.BIN rom.bin sat_leo.ttf rings wallpaper"
    tar -cvf SRA_KEY.OS SRA_KEY.BIN rom.bin sat_leo.ttf rings wallpaper
    
    mv -v SRA_KEY.OS ../
}

detection_firmware()
{
    appFileName=$(ls /mnt/.upgrade | grep '^SRA_KEY' | grep '.OS$')
    sdkFileName=$(ls /mnt/.upgrade | grep '^SRA_KEY' | grep 'SDK.OS$')

    if [ -f /mnt/.upgrade/${sdkFileName} ]; then
        echo  "sdk os file exists" 
        decompress_firmware ${sdkFileName} 
        # tar_sdk_to_app
        run_bin_app
   
    elif [ -f /mnt/.upgrade/${appFileName} ]; then
        echo   "app os file exists"
        decompress_firmware ${appFileName}
        run_bin_app
    else
        echo  "The OS upgrade file does not exist and run flash BIN"
        echo "rm -rf -v /mnt/.upgrade/tmp/*"
        rm -rf -v /mnt/.upgrade/tmp/*
        
        run_bin_app
    fi
}

main()
{
    echo "run.sh start"
    echo "Find upgrade firmware......."

    if [ -b /dev/mmcblk0 ]; then
        mount_sdcard
        detection_firmware
    else
        run_bin_app
    fi

    echo  "run.sh done"
}

main


