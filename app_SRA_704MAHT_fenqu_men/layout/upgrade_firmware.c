#include <stdbool.h>
#include <linux/fb.h>
#include <stdlib.h>
#include <unistd.h>
#include <stddef.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/ioctl.h>

#include <pthread.h>
#include "string.h"
#include "tuya/tuya_uuid_and_key.h"
#include "user_data.h"
#include "user_file.h"




#define UPGRADE_PRINTF if(1)(printf("\r[UPGRADE  ]	"), printf)


extern void *osal_fb_mmap_viraddr(int fb_len, int fb_fd);
/*
dev:    size   erasesize  name
mtd0: 00037000 00001000 "UBOOT"
mtd1: 00001000 00001000 "ENV"
mtd2: 00001000 00001000 "ENVBK"
mtd3: 00010000 00001000 "DTB"
mtd4: 00190000 00001000 "KERNEL"
mtd5: 00025000 00001000 "LOGO"
mtd6: 001b6000 00001000 "ROOTFS"
mtd7: 0097e000 00001000 "CONFIG"
mtd8: 002ce000 00001000 "APP"
*/


#define FB_PATH 	"/dev/fb0"
#define FIRMWARE_PATH	SD_BASE_PATH "/tmp"


static int upgrade_total = 0;
static int upgrade_count = 0;

static unsigned char *fb_adder = NULL;
static struct fb_var_screeninfo var_info;
static struct fb_fix_screeninfo fix_info;

static bool fb_init(void)
{
	int fd = open(FB_PATH, O_RDWR);
	if (fd < 0)
	{
		printf("open %s failed \n", FB_PATH);
		return false;
	}
	/***** 获取fb的相关的信息 *****/

	ioctl(fd, FBIOGET_VSCREENINFO, &var_info);

	var_info.activate |= FB_ACTIVATE_FORCE;
	var_info.activate |= FB_ACTIVATE_NOW;
	var_info.xres = var_info.xres_virtual;
	var_info.yres = var_info.yres_virtual;
	/***** 设置RGB565格式 *****/
	var_info.bits_per_pixel = 24; // 16;
	var_info.red.offset = 16;     // 11;
	var_info.red.length = 8;      // 5;
	var_info.green.offset = 8;    // 5;
	var_info.green.length = 8;    // 6;
	var_info.blue.offset = 0;     // 0;
	var_info.blue.length = 8;     // 5;
	ioctl(fd, FBIOPUT_VSCREENINFO, &var_info);

	/***** 获取不可变参数 *****/
	ioctl(fd, FBIOGET_FSCREENINFO, &fix_info);

	/***** 初始化tde 需要的fb layer ******/
	fb_adder = (unsigned char *)osal_fb_mmap_viraddr(fix_info.smem_len, fd);
	memset((void *)fb_adder, 0x00, fix_info.smem_len);
	var_info.reserved[0] = 0;
	ioctl(fd, FBIOPUT_VSCREENINFO, &var_info);
	return true;
}

/***
** 日期: 2022-05-18 15:18
** 作者: leo.liu
** 函数作用：画矩形
** 返回参数说明：
***/
static void fb_rect_draw(int x, int y, int w, int h, char r, char g, char b)
{
	unsigned char *addr = fb_adder + y * 1024 * 3 + x * 3;
	for (int j = 0; j < h; j++)
	{
		for (int i = 0; i < w; i++)
		{
			addr[i * 3 + 2] = r;
			addr[i * 3 + 1] = g;
			addr[i * 3] = b;
		}
		addr += 1024 * 3;
	}
}
/***
** 日期: 2022-05-18 15:18
** 作者: leo.liu
** 函数作用：初始化矩形框
** 返回参数说明：
***/
static void fb_rect_init(void)
{
	
	fb_rect_draw(210, 296, 604, 1, 0xFF, 0xFF, 0xFF);
	fb_rect_draw(210 + 604 - 1, 296, 1, 12, 0xFF, 0xFF, 0xFF);
	fb_rect_draw(210, 296, 1, 12, 0xFF, 0xFF, 0xFF);
	fb_rect_draw(210, 296 + 12 - 1, 604, 1, 0xFF, 0xFF, 0xFF);
}

/***
** 日期: 2022-05-18 16:06
** 作者: leo.liu
** 函数作用：进度条显示
** 返回参数说明：
***/
static void upgrade_fb_progress_display(void)
{
	fb_rect_draw(212, 298, upgrade_total ? (upgrade_count * 600 / upgrade_total) : 600, 8, 0xFF, 0xFF, 0xFF);
}



/***
** 日期: 2022-05-18 14:51
** 作者: leo.liu
** 函数作用：检测板级文件升级
** 返回参数说明：
***/
static unsigned int platform_mask = 0x00;
static void detect_platform_check(void)
{
	UPGRADE_PRINTF("check platform\n");
	platform_mask = 0x00;
	/*  if (access(FIRMWARE_PATH "/platform/u-boot.bin", F_OK) == 0)
	 {
	     upgrade_total++;
	     platform_mask |= 0x01;
	     printf("find:u-boot.bin \n");
	 } */
	if (access(FIRMWARE_PATH "/platform/env_ak3761d_nor.img", F_OK) == 0)
	{
		upgrade_total ++;
		platform_mask |= 0x02;
		UPGRADE_PRINTF("find:env_ak3761d_nor.img \n");
	}
	if (access(FIRMWARE_PATH "/platform/EVB_CBDM_AK3760E_V1.0.1_MO_AK.dtb", F_OK) == 0)		
	{
		upgrade_total++;
		platform_mask |= 0x04;
		UPGRADE_PRINTF("find:EVB_CBDM_AK3760E_V1.0.1_MO_AK.dtb \n");
	}
	if (access(FIRMWARE_PATH "/platform/uImage", F_OK) == 0)
	{
		upgrade_total++;
		platform_mask |= 0x08;
		UPGRADE_PRINTF("find:uImage \n");
	}
	if (access(FIRMWARE_PATH "/platform/LOGO.rgb", F_OK) == 0)		
	{
		upgrade_total++;
		platform_mask |= 0x10;
		UPGRADE_PRINTF("find:LOGO.rgb \n");
	}
	if (access(FIRMWARE_PATH "/platform/root.sqsh4", F_OK) == 0)
	{
		upgrade_total++;
		platform_mask |= 0x20;
		UPGRADE_PRINTF("find:root.sqsh4 \n");
	}
	if (access(FIRMWARE_PATH "/platform/usr.jffs2", F_OK) == 0)
	{
		upgrade_total++;
		platform_mask |= 0x40;
		UPGRADE_PRINTF("find:usr.jffs2 \n");
	}
	if (access(FIRMWARE_PATH "/platform/usr.sqsh4", F_OK) == 0)
	{
		upgrade_total++;
		platform_mask |= 0x80;
		UPGRADE_PRINTF("find:usr.sqsh4 \n");
	}
}

/***
** 日期: 2022-05-18 15:52
** 作者: leo.liu
** 函数作用：获取文件大小
** 返回参数说明：
***/
static int upgrade_file_size_get(const char *path)
{
	int fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		return -1;
	}
	int size = lseek(fd, 0, SEEK_END);
	lseek(fd, 0, SEEK_SET);
	close(fd);
	return size;
}

/***
** 日期: 2022-05-18 15:52
** 作者: leo.liu
** 函数作用：升级u-boot
** 返回参数说明：
***/
#if 0
 static bool upgrade_u_boot_firmware(void)
{
    int size = upgrade_file_size_get(FIRMWARE_PATH "/platform/u-boot.bin");
    if (size < 0)
    {
        return false;
    }
    /* mtd0: 00037000 00001000 "UBOOT" */
    system("mtd_debug erase /dev/mtd0 0 0x00037000");

    char cmd[128] = {0};
    sprintf(cmd, "mtd_debug write /dev/mtd0 0 %d %s", size, FIRMWARE_PATH "/platform/u-boot.bin");
    printf(" %s \n",cmd);
    system(cmd);
    upgrade_count++;
    return true;
}
#endif

static bool upgrade_nor_img_firmware(void)
{
	UPGRADE_PRINTF("env_ak3761d_nor.img\n");
	/*
    mtd1: 00001000 00001000 "ENV"
    mtd2: 00001000 00001000 "ENVBK"
     */
	int size = upgrade_file_size_get(FIRMWARE_PATH "/platform/env_ak3761d_nor.img");
	if ((size < 0) || (size > 0x00001000))
	{
		UPGRADE_PRINTF("\033[31m" "err: upgrade nor fail \n" "\033[0m");
		return false;
	}

	system("mtd_debug erase /dev/mtd1 0 0x00001000");
	system("mtd_debug erase /dev/mtd2 0 0x00001000");

	char cmd[128] = {0};
	sprintf(cmd, "mtd_debug write /dev/mtd1 0 %d %s", size, FIRMWARE_PATH "/platform/env_ak3761d_nor.img");
	printf(" %s \n", cmd);
	system(cmd);

	memset(cmd, 0, sizeof(cmd));
	sprintf(cmd, "mtd_debug write /dev/mtd2 0 %d %s", size, FIRMWARE_PATH "/platform/env_ak3761d_nor.img");
	printf(" %s \n", cmd);
	system(cmd);

	
	return true;
}

static bool upgrade_dtb_firmware(void)
{
	UPGRADE_PRINTF("EVB_CBDM_AK3760E_V1.0.1_MO_AK.dtb\n");

	/* mtd3: 00010000 00001000 "DTB"" */
	int size = upgrade_file_size_get(FIRMWARE_PATH "/platform/EVB_CBDM_AK3760E_V1.0.1_MO_AK.dtb");
	if ((size < 0) || (size > 0x00010000))
	{
		UPGRADE_PRINTF("file size: %d \n", size);
		UPGRADE_PRINTF("\033[31m" "err: upgrade dtb fail \n" "\033[0m");
		return false;
	}

	system("mtd_debug erase /dev/mtd3 0 0x00010000");

	char cmd[128] = {0};
	sprintf(cmd, "mtd_debug write /dev/mtd3 0 %d %s", size, FIRMWARE_PATH "/platform/EVB_CBDM_AK3760E_V1.0.1_MO_AK.dtb");
	printf(" %s \n", cmd);
	system(cmd);
	
	return true;
}

static bool upgrade_uImage_firmware(void)
{
	UPGRADE_PRINTF("uImage\n");
	int size = upgrade_file_size_get(FIRMWARE_PATH "/platform/uImage");
	if ((size < 0) || (size > 0x00190000))
	{
		UPGRADE_PRINTF("uImage size: %d \n", size);
		UPGRADE_PRINTF("\033[31m" "err: upgrade uImage fail \n" "\033[0m");
		return false;
	}
	/* mtd4: 00190000 00001000 "KERNEL" */
	system("mtd_debug erase /dev/mtd4 0 0x00190000");

	char cmd[128] = {0};
	sprintf(cmd, "mtd_debug write /dev/mtd4 0 %d %s", size, FIRMWARE_PATH "/platform/uImage");
	printf(" %s \n", cmd);
	system(cmd);
	
	return true;
}

static bool upgrade_logo_firmware(void)
{
	UPGRADE_PRINTF("LOGO.rgb\n");
	int size = upgrade_file_size_get(FIRMWARE_PATH "/platform/LOGO.rgb");
	if ((size < 0) || (size > 0x00025000))
	{
		UPGRADE_PRINTF("logo size: %d \n", size);
		UPGRADE_PRINTF("\033[31m" "err: upgrade logo fail \n" "\033[0m");
		return false;
	}
	/* mtd5: 00025000 00001000 "LOGO" */
	system("mtd_debug erase /dev/mtd5 0 0x00025000");

	char cmd[128] = {0};
	sprintf(cmd, "mtd_debug write /dev/mtd5 0 %d %s", size, FIRMWARE_PATH "/platform/LOGO.rgb");
	printf(" %s \n", cmd);
	system(cmd);
	
	return true;
}

static bool upgrade_rootfs_firmware(void)
{
	UPGRADE_PRINTF("root.sqsh4\n");
	int size = upgrade_file_size_get(FIRMWARE_PATH "/platform/root.sqsh4");
	if ((size < 0) || (size > 0x001b6000))
	{
		UPGRADE_PRINTF("rootfs size: %d \n", size);
		UPGRADE_PRINTF("\033[31m" "err: upgrade rootfs fail \n" "\033[0m");
		return false;
	}
	/* mtd6: 001b6000 00001000 "ROOTFS" */
	system("mtd_debug erase /dev/mtd6 0 0x001b6000");

	char cmd[128] = {0};
	sprintf(cmd, "mtd_debug write /dev/mtd6 0 %d %s", size, FIRMWARE_PATH "/platform/root.sqsh4");
	printf(" %s \n", cmd);
	system(cmd);
	
	return true;
}
static bool upgrade_config_firmware(void)
{
#if 0
	UPGRADE_PRINTF("usr.jffs2\n");
	int size = upgrade_file_size_get(FIRMWARE_PATH "/platform/usr.jffs2");
	if ((size < 0) || (size > 0x0097e000))
	{
		UPGRADE_PRINTF("config size: %d \n", size);
		UPGRADE_PRINTF("\033[31m" "err: upgrade config fail \n" "\033[0m");
		return false;
	}
	/*mtd7: 0097e000 00001000 "CONFIG" */
	// 9720  9054
	system("mtd_debug erase /dev/mtd7 0 0x0097e000");

	char cmd[128] = {0};
	sprintf(cmd, "mtd_debug write /dev/mtd7 0 %d %s", size, FIRMWARE_PATH "/platform/usr.jffs2");
	
	printf(" %s \n", cmd);
	system(cmd);
#endif

	return true;
}

static bool upgrade_usr_firmware(void)
{
	UPGRADE_PRINTF("usr.sqsh4\n");
	int size = upgrade_file_size_get(FIRMWARE_PATH "/platform/usr.sqsh4");
	if ((size < 0) || (size > 0x002ce000))
	{
		UPGRADE_PRINTF("usr size: %d \n", size);
		UPGRADE_PRINTF("\033[31m" "err: upgrade usr fail \n" "\033[0m");
		return false;
	}
	/*mtd8: 002ce000 00001000 "APP"*/
	system("mtd_debug erase /dev/mtd8 0 0x002ce000");

	char cmd[128] = {0};
	sprintf(cmd, "mtd_debug write /dev/mtd8 0 %d %s", size, FIRMWARE_PATH "/platform/usr.sqsh4");
	printf(" %s \n", cmd);
	system(cmd);
	
	return true;
}


/***
** 日期: 2022-05-18 14:54
** 作者: leo.liu
** 函数作用：铃声文件检测
** 返回参数说明：
***/
static unsigned int rings_mask = 0x00;
static void detect_rings_check(void)
{
	UPGRADE_PRINTF("check rings\n");
	rings_mask = 0x00;

	if (access(FIRMWARE_PATH "/rings", F_OK) == 0)
	{
		upgrade_total++;
		rings_mask |= 0x01;
		UPGRADE_PRINTF("find rings dir \n");
		system("rm -rf /etc/config/run/rings/* &");
	}
	UPGRADE_PRINTF("check rings done \n");


	
}

static void upgrade_rings_firmware(void)
{
	
	UPGRADE_PRINTF("upgrade ring \n\r");
	if (access("/etc/config/run", F_OK) != 0)
	{
		system("mkdir /etc/config/run");
	}
	if (access("/etc/config/run/rings", F_OK) != 0)
	{
		system("mkdir /etc/config/run/rings");
	}
	

	if ((rings_mask & 0x01) && (access(FIRMWARE_PATH "/rings", F_OK) == 0))
	{
		if (access("/etc/config/run/rings", F_OK) == 0)
		{
			system("rm -rf /etc/config/run/rings/*");
		}
		system("cp " FIRMWARE_PATH "/rings/* /etc/config/run/rings/ ");

		upgrade_count++;
		upgrade_fb_progress_display();
	}

	system("sync");

	
}

/***
** 日期: 2022-05-18 14:57
** 作者: leo.liu
** 函数作用：更新壁纸检测
** 返回参数说明：
***/
static unsigned int wallpaper_mask = 0x00;
static void detect_wallpaper_check(void)
{
	UPGRADE_PRINTF("check wallpaper\n\r");
	if (access(FIRMWARE_PATH "/wallpaper/frame_1.jpg", F_OK) == 0)
	{
		upgrade_total++;
		wallpaper_mask |= 0x01;
		UPGRADE_PRINTF("find:frame_1.jpg \n");
		system("rm -rf /etc/config/run/wallpaper/frame_1.jpg &");

	}
	if (access(FIRMWARE_PATH "/wallpaper/frame_2.jpg", F_OK) == 0)
	{
		upgrade_total++;
		wallpaper_mask |= 0x02;
		UPGRADE_PRINTF("find:frame_2.jpg \n");
		system("rm -rf /etc/config/run/wallpaper/frame_2.jpg &");
	}
}

static void upgrade_wallpaper_firmware(void)
{
	UPGRADE_PRINTF("upgrade wallpaper \n\r");
	if (access("/etc/config/run", F_OK) != 0)
	{
		system("mkdir /etc/config/run");
	}

	if (access("/etc/config/run/wallpaper", F_OK) != 0)
	{
		system("mkdir /etc/config/run/wallpaper");
	}

	if ((wallpaper_mask & 0x01) && (access(FIRMWARE_PATH "/wallpaper/frame_1.jpg", F_OK) == 0))
	{
		if (access("/etc/config/run/wallpaper/frame_1.jpg", F_OK) == 0)
		{
			system("rm -rf /etc/config/run/wallpaper/frame_1.jpg");
			system("sync");
		}
		system("cp " FIRMWARE_PATH "/wallpaper/frame_1.jpg /etc/config/run/wallpaper/ ");

		upgrade_count++;
		upgrade_fb_progress_display();
	}

	if ((wallpaper_mask & 0x02) && (access(FIRMWARE_PATH "/wallpaper/frame_2.jpg", F_OK) == 0))
	{
		if (access("/etc/config/run/wallpaper/frame_2.jpg", F_OK) == 0)
		{
			system("rm -rf /etc/config/run/wallpaper/frame_2.jpg");
			system("sync");
		}
		system("cp " FIRMWARE_PATH "/wallpaper/frame_2.jpg /etc/config/run/wallpaper/ ");

		upgrade_count++;
		upgrade_fb_progress_display();
	}
}

/***
** 日期: 2022-05-18 14:59
** 作者: leo.liu
** 函数作用：检测app更新
** 返回参数说明：
***/
static unsigned int app_mask = 0x00;
static void detect_app_check(void)
{
	
	UPGRADE_PRINTF("check app\n\r");
	if (access(FIRMWARE_PATH "/SAR_KEY.BIN", F_OK) == 0)
	{
		if(upgrade_total == 0)
		{
			upgrade_total += 1;
		}
		
		app_mask |= 0x01;
		UPGRADE_PRINTF("find:SAR_KEY.BIN \n");
		system("rm -rf /etc/config/run/SAR_KEY.BIN &");
	}
}

static void upgrade_app_progress_display(int etc_bin, int tf_bin)
{
	fb_rect_draw(212, 298, etc_bin * 600 / tf_bin, 8, 0xFF, 0xFF, 0xFF);
}


static void upgrade_app_firmware(void)
{
	UPGRADE_PRINTF("upgrade app \n\r");

	if ((app_mask & 0x01) && (access(FIRMWARE_PATH "/SAR_KEY.BIN", F_OK) == 0))
	{

		UPGRADE_PRINTF("rm -rf /etc/config/run/SAR_KEY.BIN \n");
		system("rm -rf /etc/config/run/SAR_KEY.BIN");
		system("sync");
		
		fb_rect_draw(212, 298, 600, 8, 0x00, 0x00, 0x00);		// 刷新进度条
		
		UPGRADE_PRINTF("cp " FIRMWARE_PATH "/SAR_KEY.BIN /etc/config/run/  &\n");
		system("cp " FIRMWARE_PATH "/SAR_KEY.BIN /etc/config/run/  &");

		{
			/*************************************************************************
			 * @brief  检测.BIN 是否拷贝完成
			 * @date   2022-10-27 14:40
			 * @author xiaoele
			 **************************************************************************/
			double etc_bin_size = 0;
			double tf_bin_size = 0;
			char cmd[128] = {0};

			while(1)
			{
				usleep(300*1000);	/* 0.3s */

				etc_bin_size = upgrade_file_size_get("/etc/config/run/SAR_KEY.BIN");
				tf_bin_size = upgrade_file_size_get(FIRMWARE_PATH "/SAR_KEY.BIN");
				upgrade_app_progress_display(etc_bin_size/1024, tf_bin_size/1024);

				sprintf(cmd, "echo -en \"[UPGRADE  ]	upgrade app %02.2f%% \r\"", (etc_bin_size/tf_bin_size)*100);
				system(cmd);

				if(etc_bin_size == tf_bin_size)
				{
					UPGRADE_PRINTF("\n");
					break;
				}
			}
		}
	}
}

/***
** 日期: 2022-05-18 15:01
** 作者: leo.liu
** 函数作用：探测ui资源
** 返回参数说明：
***/
static unsigned int rom_bin_mask = 0x00;
static void detect_rom_check(void)
{
	
	UPGRADE_PRINTF("check rom.bin \n\r");
	if (access(FIRMWARE_PATH "/rom.bin", F_OK) == 0)
	{
		upgrade_total++;
		rom_bin_mask |= 0x01;
		UPGRADE_PRINTF("find:rom.bin \n");
		system("rm -rf /etc/config/run/rom.bin");
	}
}

static void upgrade_rom_bin_firmware(void)
{
	UPGRADE_PRINTF("upgrade rom.bin \n\r");
	if ((rom_bin_mask & 0x01) && (access(FIRMWARE_PATH "/rom.bin", F_OK) == 0))
	{
		if (access("/etc/config/run/rom.bin", F_OK) == 0)
		{
			system("rm -rf /etc/config/run/rom.bin");
			system("sync");
		}
		system("cp " FIRMWARE_PATH "/rom.bin /etc/config/run/ ");

		upgrade_count++;
		upgrade_fb_progress_display();
	}
}

/***
** 日期: 2022-05-18 15:02
** 作者: leo.liu
** 函数作用：检测字库更新
** 返回参数说明：
***/
static unsigned int font_mask = 0x00;
static void detect_font_check(void)
{
	
	UPGRADE_PRINTF("check font ...\n\r");
	if (access(FIRMWARE_PATH "/sat_leo.ttf", F_OK) == 0)
	{
		upgrade_total++;
		font_mask |= 0x01;
		UPGRADE_PRINTF("find:sat_leo.ttf \n");
		system("rm -rf /etc/config/run/sat_leo.ttf");
	}
}

static void upgrade_font_firmware(void)
{
	UPGRADE_PRINTF("upgrade font \n\r");
	if ((font_mask & 0x01) && (access(FIRMWARE_PATH "/sat_leo.ttf", F_OK) == 0))
	{
		if (access("/etc/config/run/sat_leo.ttf", F_OK) == 0)
		{
			system("rm -rf /etc/config/run/sat_leo.ttf");
			system("sync");
		}
		system("cp " FIRMWARE_PATH "/sat_leo.ttf /etc/config/run/ ");

		upgrade_count++;
		upgrade_fb_progress_display();
	}
}

static unsigned int lang_mask = 0x00;
static void detect_language_xls_check(void)
{
	
	UPGRADE_PRINTF("check language xls ...\n\r");
	if (access(FIRMWARE_PATH "/language.xls", F_OK) == 0)
	{
		upgrade_total++;
		lang_mask |= 0x01;
		UPGRADE_PRINTF("find:language.xls\n");
		system("rm -rf /etc/config/run/language.xls");
	}
}

static void upgrade_language_xls_firmware(void)
{
	UPGRADE_PRINTF("upgrade language xls \n\r");
	if ((lang_mask & 0x01) && (access(FIRMWARE_PATH "/language.xls", F_OK) == 0))
	{
		if (access("/etc/config/run/language.xls", F_OK) == 0)
		{
			system("rm -rf /etc/config/run/language.xls");
			system("sync");
		}
		system("cp " FIRMWARE_PATH "/language.xls /etc/config/run/ ");

		upgrade_count++;
		upgrade_fb_progress_display();
	}
}

/***
** 日期: 2022-05-18 15:04
** 作者: leo.liu
** 函数作用：更新板机文件
** 返回参数说明：
***/
static void upgrade_platform_firmware(void)
{
	UPGRADE_PRINTF("upgrade platform \n");

	/*  if ((platform_mask & 0x01) && (access(FIRMWARE_PATH "/platform/u-boot.bin", F_OK)==0))
	 {
	     upgrade_u_boot_firmware();
	     upgrade_fb_progress_display();
	 } */
	if ((platform_mask & 0x02) && (access(FIRMWARE_PATH "/platform/env_ak3761d_nor.img", F_OK) == 0))
	{
		upgrade_nor_img_firmware();

		upgrade_count++;
		upgrade_fb_progress_display();
	}
	if ((platform_mask & 0x04) && (access(FIRMWARE_PATH "/platform/EVB_CBDM_AK3760E_V1.0.1_MO_AK.dtb", F_OK) == 0))
	{
		upgrade_dtb_firmware();

		upgrade_count++;
		upgrade_fb_progress_display();
	}
	if ((platform_mask & 0x08) && (access(FIRMWARE_PATH "/platform/uImage", F_OK) == 0))
	{
		upgrade_uImage_firmware();

		upgrade_count++;
		upgrade_fb_progress_display();
	}
	if ((platform_mask & 0x10) && (access(FIRMWARE_PATH "/platform/LOGO.rgb", F_OK) == 0))
	{
		upgrade_logo_firmware();

		upgrade_count++;
		upgrade_fb_progress_display();
	}
	if ((platform_mask & 0x20) && (access(FIRMWARE_PATH "/platform/root.sqsh4", F_OK) == 0))
	{
		upgrade_rootfs_firmware();

		upgrade_count++;
		upgrade_fb_progress_display();
	}

	if ((platform_mask & 0x40) && (access(FIRMWARE_PATH "/platform/usr.jffs2", F_OK) == 0))
	{
		upgrade_config_firmware();

		upgrade_count++;
		upgrade_fb_progress_display();
	}

	if ((platform_mask & 0x80) && (access(FIRMWARE_PATH "/platform/usr.sqsh4", F_OK) == 0))
	{
		upgrade_usr_firmware();

		upgrade_count++;
		upgrade_fb_progress_display();
	}


	UPGRADE_PRINTF("upgrade platform done \n\r");

}

/***
** 日期: 2022-05-18 15:03
** 作者: leo.liu
** 函数作用：更新固件
** 返回参数说明：
***/
static void upgrade_firmware(void)
{
	
	system("sync");
	if (platform_mask != 0)
	{
		upgrade_platform_firmware();
	}

	if (rings_mask != 0)
	{
		upgrade_rings_firmware();
	}
	if (wallpaper_mask != 0)
	{
		upgrade_wallpaper_firmware();
	}

	if (rom_bin_mask != 0)
	{
		upgrade_rom_bin_firmware();
	}

	if (font_mask != 0)
	{
		upgrade_font_firmware();
	}

	
	
	if (lang_mask != 0)
	{
		upgrade_language_xls_firmware();
	}

	if (app_mask != 0)
	{
		upgrade_app_firmware();
	}
	
}



void upgrade_check_firmware(void)
{
	/******************************* <修改内容> *******************************
	 * 1. @brief  在这里加载fb 防止LOGO花屏
	 *    @date   2022-10-28 13:52
	 *    @author xiaoele
	 ***************************************************************************/
	fb_init();

	
	if(user_data_get()->upgrade_flag == 1)
	{
		UPGRADE_PRINTF("上次升级完成,整在执行重启 \n");
	}
	else
	{
		UPGRADE_PRINTF("check firmware start \n");

		/* 取消 /mnt路径下下所有挂载点 */
		system("umount /mnt/.upgrade/");		/* 取消挂载 /mnt/.upgrade/ */

		/* 重新挂载 */
		mount_sdcard_func();

		detect_app_check();				/***** 检测执行文件 *****/
		detect_platform_check();		/***** 检测板级文件更新 *****/
		detect_rings_check();			/***** 检测铃声升级*****/
		detect_wallpaper_check();		/***** 检测壁纸更新 *****/
		detect_rom_check();				/***** 检测ui资源 *****/
		detect_font_check();			/***** 探测字库 *****/
		detect_language_xls_check();	/* 检测语言表 */
	} 

	
	if (upgrade_total > 0)
	{
		UPGRADE_PRINTF("upgrade total is:%d \n", upgrade_total);
		user_data_get()->upgrade_flag = -1;		/* 正在升级... */

		fb_rect_init();
		upgrade_firmware();
		
		user_data_get()->upgrade_flag = 1;		/* APP升级完成... */
		strncpy(user_data_get()->etc.password, "1234", 4);
		user_data_save();
		
		UPGRADE_PRINTF("upgrade finish \n");
		// system("reboot");
		if(IPS_ENABLE)
		{
			usleep(1000 * 1000);
			exit(-1);

		}
		else
		{
			usleep(1000 * 1000);
			system("reboot");
		}
		while (1);
	}
	else
	{
		UPGRADE_PRINTF("we don t need upgrade \n");
		UPGRADE_PRINTF("rm -rf %s  &\n", FIRMWARE_PATH);
		system("rm -rf " FIRMWARE_PATH " &");
		system("sync");
	}
		
}