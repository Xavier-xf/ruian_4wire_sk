
# SRA_704MAHT

[UI设计参考 www.figma.com](https://www.figma.com/file/09J1eKfmiDxQ3qQpJKYk4d/%E7%91%9E%E5%AE%89%E6%A8%A1%E6%8B%9F?node-id=93%3A258)

## 0 版本说明
用这条命令来判断版本号
```c
if (strcmp(VERSION_STAGE, "dev") == 0)
```

### 0.1 DEV开发版
方便开发者在开发时使用的指定功能,如**增加 / 删除 / 禁用**某些正式版的功能  
当前 **DEV版** 有以下功能  
1. 在SD卡升级软件完成后,自动删除升级包并重启;
2. 开启分机使用*wifi*的功能;

### 0.2 ALPHA内部测试版
### 0.3 BETA外部测试版

## 1 调试简易命令

1 时间 +1 分钟, 可快速进入待机状态, 在调试移动侦测的时候使用
```r
# 时间 +20 秒
date -s $(date +%H:%M:$(expr $(date "+%S") + 20))
```

## 2 设置本地用户
```r
# 查看
git config user.name
git config user.email

# 设置
git config --global user.name "xiaole"
git config --global user.email "wasZup@163.com"
```

## 3 修改升级包命名方式
由于 **OS升级文件** 更新比较频繁,会**导致开发人员与测试/使用人所保存的文件不一致,但升级包文件名却一样的**问题,除了修改日期不同之外,就没有办法辨别两个文件的差异,对此我修改了以下内容

1.修改升级检测文件,原来的**升级检测程序** ,只检测单个文件,导致升级包只能固定命名.  
  而现在修改的升级程序是通过**文件名匹配法**来查找升级文件,提供了开头`SRA_704MAHT`和结尾`.OS`,中间可随意添加字符  
  SRA_704MAHT_v1.0.0_220921_DEV.OS


编译指令请查看 `Makefile`;  
执行`make`命令后将生成一个`SRA_704MAHT_xxxx.OS`文件  
`_xxxx`可以随意命名,可以是版本号或者标识  
将`OS`文件放到SD卡,随后开机会执行板子里的`run.sh` (升级)脚本 在`upgrade`目录下也有;  

```sh
osFileName=$(ls /mnt/.upgrade | grep '^SRA_KEY' | grep 'OS$')

# 在此查找OS文件
if [ -f /mnt/.upgrade/${osFileName} ]; then
```




