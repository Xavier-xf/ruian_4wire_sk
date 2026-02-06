#!/bin/bash


# 工程路径
projPath=$(cd $(dirname $0);pwd -P)

# 工程文件夹名
projName="${projPath##*/}"


nfs_path="/home/xiaole/nfs"
usb_path="/mnt/hgfs/usb*"               # 可移动磁盘的位置，需要开启共享文件， 然后以usb_*命名
sdk_path="/home/hlf/睿安项目/应用层/app_SRA_704MAHT_fenqu_men"
#sdk_path="/home/hlf/smb/the_new/RUan/sdk_SRA_704MAHT"


# 软件版本号     
ver=$(cat   layout/version.h | grep "#define VERSION_NUMBER" | awk -F"\"" '{print $2}')
Dpcb=$(cat  layout/version.h | grep "#define PCB_DATE"       | awk        '{print $3}')
stage=$(cat layout/version.h | grep "#define VERSION_STAGE"  | awk -F"\"" '{print $2}')
inch=$(cat  layout/version.h | grep "#define SCREEN_INCH"    | awk -F"\"" '{print $2}')
wifi=$(cat  layout/version.h | grep "#define NET_WORK"       | awk -F"\"" '{print $2}')


# # 项目名称
# app_name=$(cat src/CMakeLists.txt | grep "SET(leo_proj" | awk '{print $2}' |  awk -F")" '{print $1}' | awk -F"." '{print $1}')

buildDir="temp"
start="SRA_KEY"
end=".OS"


# 打包的名字
pack=${start}_${ver}_${stage}${wifi}${inch}D${Dpcb}${end}


# 备份的包名
backup_name="${start}-${ver}-${stage}-$(date +%m%d%H%M)$2.tar.gz"
backup_path="./BACKUP"

# 资源所在路径
lan="res/language.xls"
font="res/sat_leo.ttf"
rings="res/rings"
rom_bin="res/rom.bin"
wallpaper="res/wallpaper"
platfoem="upgrade/platform"

app_bin="${buildDir}/SRA_KEY.BIN"

tar_dir="tar_temp"





#COLORS
CDEF=" \033[0m"                               # default color
CCIN=" \033[0;36m"                            # info color
CGSC=" \033[0;32m"                            # success color
CRER=" \033[0;31m"                            # error color
CWAR=" \033[0;33m"                            # waring color
b_CDEF=" \033[1;37m"                          # bold default color
b_CCIN=" \033[1;36m"                          # bold info color
b_CGSC=" \033[1;32m"                          # bold success color
b_CRER=" \033[1;31m"                          # bold error color
b_CWAR=" \033[1;33m"                          # bold warning color

# echo like ...  with  flag type  and display message  colors
log () {
  case ${1} in
    "-s")
      echo -e "${b_CGSC}${@/-s/}${CDEF}";;    # print success message
    "-e")
      echo -e "${b_CRER}${@/-e/}${CDEF}";;    # print error message
    "-w")
      echo -e "${b_CWAR}${@/-w/}${CDEF}";;    # print warning message
    "-i")
      echo -e "${CCIN}${@/-i/}${CDEF}";;    # print info message
    *)
    echo -e "$@"
    ;;
  esac
}

############################################
# 检查 $1 路径/文件夹 是否存在
############################################
is_dir_exists() {
    if [ ! -d $1 ];then 
        log -e "[$FUNCNAME $BASH_LINENO] $1 not exists"
        exit
    fi
}

# 检查文件是否存在
is_file_exists() {
    if [ ! -f $1 ];then 
        log -e  "[$FUNCNAME $BASH_LINENO] $1 not exists" 
        exit
    fi
}

# 检查对象是否存在
is_exists() {
    if [ ! -e $1 ];then 
        log -e "[$FUNCNAME $BASH_LINENO] $1 not exists"
        exit
    fi
}

############################################
# 复制文件/资源到upgrade文件夹 
############################################
copy_res(){
    log -i "copy file to upgrade_res"

    # 检测相关资源是否存在
    # is_file_exists  $app_bin
    # is_file_exists  $rom_bin
    # is_file_exists  $font 
    # is_file_exists  $lan
    # is_dir_exists   $rings
    # is_dir_exists   $wallpaper

    
    if [ ! -d $tar_dir ];then 
        rm -rf $tar_dir
        mkdir $tar_dir
    fi
    mkdir -p $tar_dir/app
    cp  $app_bin            $tar_dir/app   -f
    cp  $rom_bin            $tar_dir/app   -f
    cp  $font               $tar_dir/app   -f
    cp  $lan                $tar_dir/app   -f

    cp  $rings              $tar_dir/app   -rf 
    cp  $wallpaper          $tar_dir/app   -rf 

    cd $tar_dir;./make_image.sh
	rm -rf $tar_dir/app

    # rm -rf ${nfs_path}${lan}
    # sudo cp  $lan           $nfs_path       -v
}


############################################
# 复制文件/资源到upgrade文件夹 
############################################
copy_platform_res(){
    log -i "copy file——1 to upgrade_res"

    # 检测相关资源是否存在
    # is_file_exists  $app_bin
    # is_file_exists  $rom_bin
    # is_file_exists  $font 
    # is_file_exists  $lan
    # is_dir_exists   $rings
    # is_dir_exists   $wallpaper

    
    if [ ! -d $tar_dir ];then 
        rm -rf $tar_dir
        mkdir $tar_dir
    fi

    cp  $app_bin            $tar_dir   -v -p
    cp  $rom_bin            $tar_dir   -v -p
    cp  $font               $tar_dir   -v -p
    cp  $lan                $tar_dir   -v -p

    cp  $platfoem           $tar_dir   -rf -p  -v
    cp  $rings              $tar_dir   -rf -p
    cp  $wallpaper          $tar_dir   -rf -p  
    



    # rm -rf ${nfs_path}${lan}
    # sudo cp  $lan           $nfs_path       -v
}

############################################
# 编译前删除旧文件
############################################
del_res(){
    log -i "delete"
    rm -rf *${end} -v
    rm -rf upgrade_res/* -v
    
    # 删除main.c.o 以达到重编译
    find . -name "*main.c.o" | xargs rm -rf -v
    
}

############################################
# 清除
############################################
make_clean(){

    # 清除编译产生的中间文件
    find $buildDir/* | grep -v "CMakeLists.txt" | xargs rm -rf
    
    # 删除所有相关文件/文件夹
    find . -name "*.dir"                | xargs rm -rf
    find . -name "Makefile"             | xargs rm -rf
    find . -name "CMakeFiles"           | xargs rm -rf
    find . -name "CMakeCache.txt"       | xargs rm -rf
    find . -name "cmake_install.cmake"  | xargs rm -rf      

}

############################################
# 全部编译 字库&图标&铃声
############################################
make_all(){

    if [ ! -d temp ]; then
        mkdir temp
    fi

    cd $buildDir
    cmake .
    make -j12
    
    cd ..
}


make_kernel(){

    if [ ! -d temp ]; then
        mkdir temp
    fi

    cd $buildDir
    cmake .
    make -j12
    
    cd ..

}


############################################
# 打包
############################################
tar_upgrade_to_zip() {
    
    cd $tar_dir
    
    log -i "tar -zcf $pack *"
    tar -zvcf $pack *

    mv  $pack .. 

    cd -

    
}


cp_to_nfs()
{
    sudo cp -v $app_bin $nfs_path
}

cp_to_usb()
{
    if [ -d $usb_path ]; then

        rm -rf -v $usb_path/*$end
        cp -v $pack $usb_path

    fi
}

backup(){
    cd ..
    pwd
    tar --exclude="${projName}/.git" -zcvf $backup_name ${projName}
    log -i $backup_name

    mv $backup_name $backup_path -v
    cd -
}

check_cmakelist(){
    enable=$(cat temp/CMakeLists.txt | grep "调音所需库" | awk '{print $1}')

    if [ $enable = 'if(1)' ]; then
        log -w "编译时已将音频调节的相关依赖写入"
    fi
}


copy_app_to_rootfs(){

    app_run_path="${sdk_path}/rootfs/utils/etc/config/run"

    if [ ! -d ${sdk_path} ]; then
        log -e "err: ${sdk_path} not exists"
        exit 0
    fi
    

    if [ ! -d ${app_run_path} ];then
        log -e "err: ${app_run_path} not exists"
        exit 0
    fi
    

    log -i "rm -rf ${app_run_path}/*"
    rm -rf ${app_run_path}/*

    # 解压到文件系统运行路径
    log -i "tar -zxf ${pack} -C ${app_run_path}"
    tar -zxf ${pack} -C ${app_run_path}

    tree -L 1 ${app_run_path}
    du -s -h ${app_run_path}


    # 编译文件系统
    cd ${sdk_path}
    log i "./make_image.sh"
    ./build.sh -i
    ./build.sh -cp
    cd -




    
}



main () {
    case ${1} in
        "-all")
            log -i "make all"

            rm -rf -v ./*$end

            del_res
            
            make_all
            
            copy_res
            # tar_upgrade_to_zip

            # cp_to_nfs
            # cp_to_usb

            

            ;;

        "-CAR")
            log -i "Copy App to Rootfs"
            copy_app_to_rootfs
            
            ;;

        "-clean")
            log -i "make clean"
            make_clean
            ;;
        "-copy")
            log -i "copy files"
            cp_to_nfs
            cp_to_usb
            ;;
        "-bk")
            log -i "backup files"
            
            backup
            ;;

        "-kernel")
            log -i "make all"

            rm -rf -v ./*$end

            del_res
            
            make_kernel
            
            copy_platform_res
            tar_upgrade_to_zip

            cp_to_nfs
            cp_to_usb

            

            ;;
        
        *)
            log -i "####################### MENU #######################"
            log -i "$0          MENU"
            log -i "$0 -all     编译全部"
            log -i "$0 -kernel     编译SD卡升级"
            log -i "$0 -CAR     Copy App to Rootfs"
            log -i "$0 -clean   删除编译生成的文件"
            log -i "$0 -copy    拷贝BIN -> nfs, pack -> usb"
            log -i "$0 -bk      打包备份"
            log -i "$0 -kernel      SD卡升级内核"
            log -i ""
            log -i "###################################################"

            log -i "pwd          $PWD       "
            log -i "proj name    $projName  "
            log -i "app bin      $app_bin   "
            log -i "version      $ver       "
            log -i "pcb data     $Dpcb       "
            log -i "pack         $pack      "
            log -i "backup name  $backup_name   "
            ;;
    esac

}

main $1 $2
# check_cmakelist









