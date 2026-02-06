# TUYA UUID 使用方法


## 1 手动烧录
1. 在SD卡根目录新建`tuya_key` 文件夹

   ```R
   /SD卡
   `-- tuya_key
       `-- 2022-10-06.xls
   ```
   
   ![image-20221009104556193](https://gitee.com/gexiaol/picgo/raw/master/img/image-20221009104556193.png)
   
2. 将含有`uuid` 的`.xls`文件拷贝至`tuya_key`文件夹内

3. 文件格式 `.xls`需文件需要是`excel`表格中的`Excel 97-2003工作簿(*.xls)`格式，请用Windows的office软件打开操作和保存

4. 文件命名 `.xls`的命名格式如下:
   ```c
   2022-05-27.xls
      年-月-日.xls
   2021 < 年 < 2099
      0 < 月 < 13
      0 < 日 < 32
   ```
   
5. 文件内容:

    | uuid          | key             |
    | ------------- | --------------- |
    | `satd977****` | `s2u801x8R****` |


6. 以上步骤完成后,将SD卡放在板子卡槽中,随后会进入 TUYA 注册界面,在键盘输入你要烧录的序列号，即uuid和key行以外的行数，**输入2次相同的行数**，烧录成功就会进入主界面
7. 在 **Etc->TUYA uuid** 会显示本机使用的`uuid`
8. **涂鸦智能APP** 可在手机应用商店下载

---



## 2 自动烧录

需要在 `tf/tuya_key/`同级目录下, 新建`burn_config.txt`

```r
/mnt/tf/tuya_key/
|-- 2023-01-12.xls		# uuid 和 key
`-- burn_config.txt		# 配置文件

```

![image-20230112120845303](https://gitee.com/gexiaol/picgo/raw/master/img/20230112120846.png)

### 2.1 burn_config.txt 文件内容

数字`1`为开始自动烧录的序号, 在电脑上手动修改

```r
tuya_index=1
```



 ### 2.2 烧录成功

进入HOME 并弹出提示,

`tuya_index=1` 自动 `+1`



![image-20230112120452310](https://gitee.com/gexiaol/picgo/raw/master/img/20230112120453.png)

### 2.3 烧录失败

无法进入HOME 弹出错误的提示

`tuya_index=1` 不变 

![image-20230112120333250](https://gitee.com/gexiaol/picgo/raw/master/img/20230112120345.png)



### 2.4 没有burn_config.txt

显示数字键盘, 手动输入

![image-20230112120553290](https://gitee.com/gexiaol/picgo/raw/master/img/20230112120554.png)

