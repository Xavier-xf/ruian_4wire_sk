/*
 * Copyright (C) 2019 Anyka(Guangzhou) Microelectronics Technology Co., Ltd.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/clk.h>
#include <linux/completion.h>
#include <linux/delay.h>

#include <linux/iio/iio.h>
#include <linux/iio/machine.h>
#include <linux/iio/driver.h>

#include <linux/kernel.h>
#include <linux/init.h>

#include <linux/of_platform.h>
#include <linux/spinlock.h>
#include <asm/io.h>
#include <mach/map.h>


#define RESET_CTRL_REG			(AK_VA_SYSCTRL + 0x20)
#define AD_DA_CLK1_REG			(AK_VA_SYSCTRL + 0x0C)
#define SAR_ADC_CFG_REG			(AK_VA_SYSCTRL + 0x98)
#define SAR_ADC_ACR_REG1		(AK_VA_SYSCTRL + 0x9C)
#define SAR_ADC_ACR_REG2		(AK_VA_SYSCTRL + 0xA0)
#define SAR_ADC_ACR_REG3		(AK_VA_SYSCTRL + 0xA4)
#define SAR_IF_CFG_REG			(AK_VA_SYSCTRL + 0x5C)
#define SAR_TIMING_CFG_REG		(AK_VA_SYSCTRL + 0x60)
#define SAR_THRESHOLD_REG		(AK_VA_SYSCTRL + 0x64)
#define SAR_IF_SMP_DAT_REG		(AK_VA_SYSCTRL + 0x68)
#define SAR_IF_INT_STATUS_REG	(AK_VA_SYSCTRL + 0x6C)
#define BAT_AND_TS_THREHOLD_REG	(AK_VA_SYSCTRL + 0xEC)  /* BAT AND TS THRESHOLD*/
#define BAT_SAMPLE_VAL_REG		(AK_VA_SYSCTRL + 0xF0)  /* BAT Sample DATA */
#define XP_XN_SAMPLE_VAL_REG	(AK_VA_SYSCTRL + 0xF4)  /* XP & XN SAMPLE VAL*/
#define YP_YN_SAMPLE_VAL_REG	(AK_VA_SYSCTRL + 0xF8)


#if defined(CONFIG_MACH_AK37D) || defined(CONFIG_MACH_AK37E)
#define ADC1_MAIN_CLK			(24000000)
#endif

#ifdef CONFIG_MACH_AK39EV330
#define ADC1_MAIN_CLK			(12000000)
#endif

#define ADC1_DEFAULT_CLK		(4000000)
#define DEFAULT_SAMPLE			(5000)
#define AK_AVCC				(3300)			/* AVCC always 3.3V */

#define AK_ADC1_AD0			(0)
#define AK_ADC1_AD1			(1)
#define AK_ADC1_BAT			(2)
#define AK_ADC1_XP			(3)
#define AK_ADC1_XN			(4)
#define AK_ADC1_YP			(5)
#define AK_ADC1_YN			(6)



#define adc1_read_bat()		adc1_read_channel(AK_ADC1_BAT)
#define adc1_read_ad5()		adc1_read_channel(AK_ADC1_AD1)
#define adc1_read_ain0()		adc1_read_channel(AK_ADC1_AD0)
#define adc1_read_ain1()		adc1_read_channel(AK_ADC1_AD1)


#define SARADC_TIMEOUT			msecs_to_jiffies(100)

struct anyka_saradc_data {
	int				num_bits;
	const struct iio_chan_spec	*channels;
	int				num_channels;
	unsigned long			clk_rate;

};

struct anyka_saradc {
	void __iomem		*regs;
	struct clk		*pclk;
	struct clk		*clk;
	struct completion	completion;
	struct regulator	*vref;
	struct reset_control	*reset;
	const struct anyka_saradc_data *data;
	u16			last_val;
};

typedef enum SARADC_VERF_SEL_TYPE
{
	SARADC_VREF_USE_HPVDD = 0,
	SARADC_VREF_USE_BGR,

}T_SARADC_VERF_SEL_TYPE;

static spinlock_t adc1_lock;
void adc_close_channel(int channel_type);
void adc_open_channel(int channel_type);
unsigned long adc1_read_channel(int channel);
int adc_open_init(int channel_type);

static unsigned int vref_select;
static unsigned int battery_divider;
static unsigned int sampling_num;

static ssize_t adc_info_show(struct device *dev, struct device_attribute *attr,char *buf)
{
    char *verf_voltage;
    if (vref_select == SARADC_VREF_USE_HPVDD)
        /* use HPVDD(3.3v)*/
        verf_voltage = "3.3V";
    else if (vref_select == SARADC_VREF_USE_BGR)
        verf_voltage = "3.0V";

	return sprintf(buf,
            "Work clock: %uHz\nReference voltage: %s\nBattery divider: %u\nSampling number: %u\n",
            ADC1_DEFAULT_CLK, verf_voltage, battery_divider, sampling_num);
}

static DEVICE_ATTR(adc_info, 0400 , adc_info_show, NULL);

static struct attribute *aksaradc_attributes[] = {
        &dev_attr_adc_info.attr,
        NULL,
};
static const struct attribute_group aksaradc_attrs = {
        .attrs = aksaradc_attributes,
};

/* div     SARADC CLK = 24Mhz/(div+1); */
static void adc1_clk_cfg(unsigned long div)
{
	unsigned long saradc_chief_driven;
	unsigned long saradc_module_driven;
    unsigned long regval;

	/*
	*            reserve the driven value
    * H3/H3B chip register(0x0800005C) bit5 and bit6 enable/disable Ain0/Ain1 sample.
    * H3D chip register(0x0800005C) bit6 and bit7 enable/disable Ain0/Ain1 sample.
    */
	saradc_chief_driven = ((__raw_readl(SAR_IF_CFG_REG)) & (0x1<<0));
#if defined(CONFIG_MACH_AK37D)
	saradc_module_driven = ((__raw_readl(SAR_IF_CFG_REG)) & (0xf<<6));
#elif defined(CONFIG_MACH_AK39EV330)
    saradc_module_driven = ((__raw_readl(SAR_IF_CFG_REG)) & (0x7<<5));
#elif defined(CONFIG_MACH_AK37E)
    saradc_module_driven = ((__raw_readl(SAR_IF_CFG_REG)) & (0xf<<5));
#endif
	/* disable module chief driven by sar adc clk  */
	regval = __raw_readl(SAR_IF_CFG_REG);
    regval &= (~(1<<0));
    __raw_writel(regval,SAR_IF_CFG_REG);

	/*
	*            disable Ain0_sampling   Ain1_sampling   Bat_sampling
    * H3/H3B chip register(0x0800005C) bit5 and bit6 enable/disable Ain0/Ain1 sample.
    * H3D chip register(0x0800005C) bit6 and bit7 enable/disable Ain0/Ain1 sample.
    */
	regval = __raw_readl(SAR_IF_CFG_REG);
#if defined(CONFIG_MACH_AK37D)
    regval &= (~(0xf<<6));
#elif defined(CONFIG_MACH_AK39EV330)
    regval &= (~(0x7<<5));
#elif defined(CONFIG_MACH_AK37E)
    regval &= (~(0xf<<5));
#endif
    __raw_writel(regval,SAR_IF_CFG_REG);

	/* disable sar adc clk */
	regval = __raw_readl(AD_DA_CLK1_REG);
    regval &= (~(0x1<<3));
    __raw_writel(regval,AD_DA_CLK1_REG);

	/* cofig div */
	regval = __raw_readl(AD_DA_CLK1_REG);
    regval &= (~0x7);
    __raw_writel(regval,AD_DA_CLK1_REG);

	regval = __raw_readl(AD_DA_CLK1_REG);
    regval |= (div & 0x7);
    __raw_writel(regval,AD_DA_CLK1_REG);

	/* open sar adc clk */
	regval = __raw_readl(AD_DA_CLK1_REG);
    regval |= (0x1<<3);
    __raw_writel(regval,AD_DA_CLK1_REG);

	/* get back the driven cfg */
	regval = __raw_readl(SAR_IF_CFG_REG);
    regval |= (saradc_chief_driven | saradc_module_driven);
    __raw_writel(regval,SAR_IF_CFG_REG);
}

static void power_on_adc1(void)
{
    unsigned long regval;

	regval = __raw_readl(SAR_ADC_ACR_REG2);
    regval &= (~(1 << 0));
    __raw_writel(regval,SAR_ADC_ACR_REG2);
}

static void power_off_adc1(void)
{
    unsigned long regval;

	regval = __raw_readl(SAR_ADC_ACR_REG2);
    regval |= (1 << 0);
    __raw_writel(regval,SAR_ADC_ACR_REG2);
}

/* channel_type can be ain0, ain1, bat */
unsigned long adc_get_sample_val(int channel_type)
{
	unsigned long val = 0;
    unsigned long regval;
#ifdef CONFIG_MACH_AK37D
    unsigned long sample_val[4];
#endif
	/* disable  sample  */
	regval = __raw_readl(SAR_IF_CFG_REG);
    regval &= (~(1<<0));
    __raw_writel(regval,SAR_IF_CFG_REG);

	/* clear sample done interrupt  */
	regval = __raw_readl(SAR_IF_INT_STATUS_REG);
    regval &= (~0x1);
    __raw_writel(regval,SAR_IF_INT_STATUS_REG);

	/* enable  sample   */
	regval = __raw_readl(SAR_IF_CFG_REG);
    regval |= (1<<0);
    __raw_writel(regval,SAR_IF_CFG_REG);

	/* wait sample done  */
	// while (1)//flm 2023-11-09 17:11 Description://  PreData:  CurData: 
	// 	/* code */
	// }
	//flm 2023-11-09 17:27 Description:按键监控页面抓拍-图像卡顿 
	int overtime = 0;
	while( (__raw_readl(SAR_IF_INT_STATUS_REG) & 1) == 0)
	{
		overtime++;
		mdelay(1);
		pr_debug("sample NOT done.\n");
		if(overtime >= 10){
			pr_debug("\033[32m *************************************************************************************************** \033[0m \n");
			overtime = 0;
			break;
		}
	}

	/* disable  sample  */
	regval = __raw_readl(SAR_IF_CFG_REG);
    regval &= (~(1<<0));
    __raw_writel(regval,SAR_IF_CFG_REG);

	if( (channel_type == AK_ADC1_AD0) || (channel_type == AK_ADC1_AD1) )
	{
		val = ((__raw_readl(SAR_IF_SMP_DAT_REG)>>(channel_type*12)) & 0xfff);
	}
	else if(channel_type == AK_ADC1_BAT)
	{
#ifdef CONFIG_MACH_AK37D
		val = ((__raw_readl(BAT_SAMPLE_VAL_REG)) & 0xfff);
#else
        val = ((__raw_readl(SAR_IF_INT_STATUS_REG)>>20) & 0xfff);
#endif
	}
#ifdef CONFIG_MACH_AK37D
    if(channel_type == AK_ADC1_XP || channel_type > AK_ADC1_XP)
	{
		if((__raw_readl(SAR_IF_CFG_REG) & (1<<9)) == (1<<9)){
			//xp
			sample_val[0] = (__raw_readl(XP_XN_SAMPLE_VAL_REG) & 0xfff);

			//xn
			sample_val[1] = ((__raw_readl(XP_XN_SAMPLE_VAL_REG)>>12) & 0xfff);

			//yp
			sample_val[2] = (__raw_readl(YP_YN_SAMPLE_VAL_REG) & 0xfff);

			//yn
			sample_val[3] = ((__raw_readl(YP_YN_SAMPLE_VAL_REG)>>12) & 0xfff);

			val = sample_val[channel_type-3];
			pr_debug("channel:%d,val:%lu\n",channel_type,val);
		}
    }
#endif
	return val;
}


/* Read AD0/AD1/BAT voltage */
unsigned long adc1_read_channel(int channel)
{
	unsigned long val = 0;
	unsigned long flags;
    unsigned short vref;

	adc_open_init(channel);
 	spin_lock_irqsave(&adc1_lock, flags);		
	val = adc_get_sample_val(channel);
	/*  vref select  */
    if (vref_select == SARADC_VREF_USE_HPVDD){
        /* use HPVDD(3.3v)*/
	    vref = 3300;
    }else if (vref_select == SARADC_VREF_USE_BGR){
        /* use BGR(3.0v)*/
        vref = 3000; 
    }
	pr_debug("value is %ld \n",val);
	if (channel == AK_ADC1_BAT)
	{
        if( battery_divider == 0 ){
            /* disable bat div ratio */
            val = val*(vref)/4095;
		    pr_debug(" battery val is %ld mv\n",val);
		}else if( battery_divider == 1){
			/* enable the bat div radio  use 1:2 ratio */
            val = val*(2)*(vref)/4095;
		    pr_debug(" battery val is %ld mv\n",val);
		}
	}
	else
		val = val*(vref)/4095;

	adc_close_channel(channel);
	power_off_adc1();
	spin_unlock_irqrestore(&adc1_lock, flags);

	return val;
}
EXPORT_SYMBOL_GPL(adc1_read_channel);


/* channel_type: SARADC_AIN0, SARADC_AIN1, SARADC_BAT */
void adc_close_channel(int channel_type)
{
	unsigned long state;
    unsigned long regval;

	/*
	*          close channel
    * H3/H3B chip register(0x0800005C) bit5 and bit6 enable/disable Ain0/Ain1 sample.
    * H3D chip register(0x0800005C) bit6 and bit7 enable/disable Ain0/Ain1 sample.
    */
    #ifdef CONFIG_MACH_AK37D
    if(channel_type > AK_ADC1_BAT)
        regval |= ( 1<<(6+3) );
    else
        regval |= ( 1<<(6+channel_type) );
    #else
    regval = (1<<(channel_type+5));
    #endif

	if( (__raw_readl(SAR_IF_CFG_REG) & regval) == 0)
	{
		pr_debug("this channel already close.\n");
	}

	/* reserve the sample switch state */
	state = (__raw_readl(SAR_IF_CFG_REG) & (1<<0));

	/* close sample */
	regval = __raw_readl(SAR_IF_CFG_REG);
    regval &= (~(1<<0));
    __raw_writel(regval,SAR_IF_CFG_REG);

	/* clear channel interrupt state and sample interrupt state */
	regval = __raw_readl(SAR_IF_INT_STATUS_REG);
    regval &= (~((1<<0) | (1<<(channel_type+1))));
    __raw_writel(regval,SAR_IF_INT_STATUS_REG);

	regval = __raw_readl(SAR_IF_CFG_REG);
    /*
    *                  close channel
    * H3/H3B chip register(0x0800005C) bit5 and bit6 enable/disable Ain0/Ain1 sample.
    * H3D chip register(0x0800005C) bit6 and bit7 enable/disable Ain0/Ain1 sample.
    */
    #ifdef CONFIG_MACH_AK37D
    if(channel_type > AK_ADC1_BAT)
        regval &= (~(1<<(3+6)));
    else
        regval &= (~(1<<(channel_type+6)));
    #else
    regval &= (~(1<<(channel_type+5)));
    #endif

    __raw_writel(regval,SAR_IF_CFG_REG);

	if( channel_type == AK_ADC1_BAT)
	{
		/* disable bat div ratio */
		regval = __raw_readl(SAR_ADC_ACR_REG2);
        regval &= (~(1<<7));
        __raw_writel(regval,SAR_ADC_ACR_REG2);
	}

	/* resume the sample switch state */
	regval = __raw_readl(SAR_IF_CFG_REG);
    regval |= state;
    __raw_writel(regval,SAR_IF_CFG_REG);
}

/* channel_type : SARADC_AIN0, SARADC_AIN1, SARADC_BAT */
unsigned long adc_config_channel( unsigned long clkdiv,int channel_type)
{
	unsigned long samplerate;
	unsigned long adc1_clk;
	unsigned long spl_cycle, spl_hold, spl_wait,cycle_time;
    unsigned long regval;

	/* make sure the saradc is power on */
	if( (__raw_readl(SAR_ADC_ACR_REG2) &  (1<<0))  ==  (1<<0))
	{
		pr_debug("saradc is power down, please initial first.\n");
	}

	/* disable sample */
	regval = __raw_readl(SAR_IF_CFG_REG);
    regval &= (~(1<<0));
    __raw_writel(regval,SAR_IF_CFG_REG);

	/* clear all interrupt state */
	regval = __raw_readl(SAR_IF_INT_STATUS_REG);
    regval = 0x0;
    __raw_writel(regval,SAR_IF_INT_STATUS_REG);

/* H3D pg û���⼸��BIT  */
#if 0
      //select channel
    if((channel_type == 0) || (channel_type == 1))
    {
	    regval = __raw_readl(SAR_ADC_ACR_REG2);
        regval |= ( 1<<(5+channel_type) );
        __raw_writel(regval,SAR_ADC_ACR_REG2);
	}
    else if(channel_type == 2)
	{    
	    regval = __raw_readl(SAR_ADC_ACR_REG2);
        regval |= ( 1<<4 );
        __raw_writel(regval,SAR_ADC_ACR_REG2);
    }
#endif
	
	/*
    *                  enable channel
    * H3/H3B chip register(0x0800005C) bit5 and bit6 enable/disable Ain0/Ain1 sample.
    * H3D chip register(0x0800005C) bit6 and bit7 enable/disable Ain0/Ain1 sample.
    */
	regval = __raw_readl(SAR_IF_CFG_REG);
#ifdef CONFIG_MACH_AK37D
    if(channel_type > AK_ADC1_BAT)
        regval |= ( 1<<(6+3) );
    else
        regval |= ( 1<<(6+channel_type) );
#else
    regval  |= ( 1<<(5+channel_type) );
#endif

    __raw_writel(regval,SAR_IF_CFG_REG);

    /* config sample rate */
	/* one channel one time, default samplerate is 5000 */
	adc1_clk = ADC1_MAIN_CLK / (clkdiv + 1);
    /* should be 4 times sample_rate for touch screen . */
    if(channel_type > AK_ADC1_BAT){
	    samplerate = DEFAULT_SAMPLE * 4;
        cycle_time = 29;
    }else{
        samplerate = DEFAULT_SAMPLE;
        cycle_time = 25;
    }
    /*
    *��ƽ���:wait=2  hold=wait+22   cycle>=hold+1
	*��ʵ��: ��ͨ��������wait=2   hold=wait+20   hold=cycle=22���������ɲ���
	*��ͨ��������wait=2   hold=wait+20   cycle=29���������ɲ���
	*��Ҫע����ǣ���ͨ��������cycleҪ��wait��27���٣�������27�������ͨ����Ĵ����Ķ�Ӧ����
    */
	spl_cycle = adc1_clk / samplerate;
    if((spl_cycle < cycle_time) || (spl_cycle > 65535) )
    {
		pr_err("Sardac cycle time must higher than %ld  and  lower than 65536!\n",cycle_time);
		return 0;
	}
	spl_wait = 2;
	spl_hold = spl_wait + 22;

    /*
    * H3/H3B spl_wait(0x0800005C  bit14~bit21)
    * H3D spl_wait(0x0800005C  bit16~bit23)
    */
	regval = __raw_readl(SAR_IF_CFG_REG);
#ifdef CONFIG_MACH_AK37D
    regval &= (~(0xff << 16));
#else
    regval &= (~(0xff << 14));
#endif
    __raw_writel(regval,SAR_IF_CFG_REG);

	regval = __raw_readl(SAR_IF_CFG_REG);
#ifdef CONFIG_MACH_AK37D
    regval |= (spl_wait << 16);
#else
    regval |= (spl_wait << 14);
#endif
    __raw_writel(regval,SAR_IF_CFG_REG);

	regval = __raw_readl(SAR_TIMING_CFG_REG);
    regval = 0;
    __raw_writel(regval,SAR_TIMING_CFG_REG);

    
	regval = __raw_readl(SAR_TIMING_CFG_REG);
    regval = spl_cycle | (spl_hold << 16) ;
    __raw_writel(regval,SAR_TIMING_CFG_REG);

	/*  config sample cnt
	*   H3/H3B spl_num(0x0800005C  bit8~bit10)
	*   H3D spl_num(0x0800005C  bit24~bit26)
	*/
	regval = __raw_readl(SAR_IF_CFG_REG);
#ifdef CONFIG_MACH_AK37D
    regval &= (~(0x7<<24));
#else
    regval &= (~(0x7<<8));
#endif
    __raw_writel(regval,SAR_IF_CFG_REG);
    /*sampling number ranges from 1 to 7. configurate by DTS.*/
	regval = __raw_readl(SAR_IF_CFG_REG);
#ifdef CONFIG_MACH_AK37D
    regval |= (sampling_num<<24);
#else
    regval |= (sampling_num<<8);
#endif
    __raw_writel(regval,SAR_IF_CFG_REG);

#ifdef CONFIG_MACH_AK37D
    /* config ts_mode */
    if(channel_type > AK_ADC1_BAT)
    {
        /*enable touch sample and close touch screen mode.*/
        regval = __raw_readl(SAR_ADC_ACR_REG3);
        regval |= (0x3<<23);
        __raw_writel(regval,SAR_ADC_ACR_REG3);

        /* enable sample all four channel.  */
        regval = __raw_readl(SAR_IF_CFG_REG);
        regval |= (1<<14);
        __raw_writel(regval,SAR_IF_CFG_REG);
    }
	if (channel_type == AK_ADC1_AD1) {
		/*
		* Enable GPIO[23] to be multiplexed as AIN1 for SAR ADC
		*/
		regval = __raw_readl(SAR_ADC_ACR_REG3);
		regval |= (0x1<<29);
		__raw_writel(regval, SAR_ADC_ACR_REG3);
	}
#endif

	/* config threshold */
	{
		/* config threshold val */
		if((channel_type==AK_ADC1_AD0)||(channel_type==AK_ADC1_AD1)){
		    regval = __raw_readl(SAR_THRESHOLD_REG);
            regval &= (~(0x3ff<<(channel_type*12)));
            __raw_writel(regval,SAR_THRESHOLD_REG);

            regval = __raw_readl(SAR_THRESHOLD_REG);
            regval |= (100<<(channel_type*12));
            __raw_writel(regval,SAR_THRESHOLD_REG);
        }

        if(channel_type==AK_ADC1_BAT)
        {
            #ifdef CONFIG_MACH_AK37D
            regval = __raw_readl(BAT_AND_TS_THREHOLD_REG);
            regval &= (~(0xfff<<0));
            __raw_writel(regval,BAT_AND_TS_THREHOLD_REG);

            regval = __raw_readl(BAT_AND_TS_THREHOLD_REG);
            regval |= (100<<0);
            __raw_writel(regval,BAT_AND_TS_THREHOLD_REG);
            #else
            regval = __raw_readl(SAR_IF_INT_STATUS_REG);
            regval &= (~(0xfff<<8));
            __raw_writel(regval,SAR_IF_INT_STATUS_REG);

            regval = __raw_readl(SAR_IF_INT_STATUS_REG);
            regval |= (100<<8);
            __raw_writel(regval,SAR_IF_INT_STATUS_REG);
            #endif
        }

        #ifdef CONFIG_MACH_AK37D
        if(channel_type > AK_ADC1_BAT)
        {
		   regval = __raw_readl(BAT_AND_TS_THREHOLD_REG);
           regval &= (~(0xfff<<12));
           __raw_writel(regval,BAT_AND_TS_THREHOLD_REG);

           regval = __raw_readl(BAT_AND_TS_THREHOLD_REG);
           regval |= (100<<12);
           __raw_writel(regval,BAT_AND_TS_THREHOLD_REG);
        }
        #endif
		/* config threshold polarity */
		regval = __raw_readl(SAR_IF_CFG_REG);
        #ifdef CONFIG_MACH_AK37D
        regval &= (~(0x1<<(channel_type+10)));
        #else
        regval &= (~(0x1<<(channel_type+11)));
        #endif
        __raw_writel(regval,SAR_IF_CFG_REG);

        regval = __raw_readl(SAR_IF_CFG_REG);
        #ifdef CONFIG_MACH_AK37D
        regval |= (1<<(channel_type+10));
        #else
        regval |= (1<<(channel_type+11));
        #endif
        __raw_writel(regval,SAR_IF_CFG_REG);

		/* config threshold interrupt  */
		regval = __raw_readl(SAR_IF_CFG_REG);
        regval &= (~(0x1<<(channel_type+2)));
        __raw_writel(regval,SAR_IF_CFG_REG);


        regval = __raw_readl(SAR_IF_CFG_REG);
        regval |= (1<<(channel_type+2));
        __raw_writel(regval,SAR_IF_CFG_REG);
	}

    /* enable or disable vbat ratio */
	if( channel_type == AK_ADC1_BAT)
	{
		if( battery_divider == 0 ){
            /* disable bat div ratio */
            regval = __raw_readl(SAR_ADC_ACR_REG2);
            regval &= (~(1<<7));
            __raw_writel(regval,SAR_ADC_ACR_REG2);  
		}else if( battery_divider == 1){
			/* enable the bat div radio  use 1:2 ratio */
		    regval = __raw_readl(SAR_ADC_ACR_REG2);
            regval |= (1<<7);
            __raw_writel(regval,SAR_ADC_ACR_REG2);
		}
	}

	/* config sample done interrupt */
	regval = __raw_readl(SAR_IF_CFG_REG);
    regval &= (~(0x1<<1));
    __raw_writel(regval,SAR_IF_CFG_REG);


	regval = __raw_readl(SAR_IF_CFG_REG);
    regval |= (0<<1);
    __raw_writel(regval,SAR_IF_CFG_REG);
     
	return 0;
}

/*channel_type: SARADC_AIN0, SARADC_AIN1, SARADC_BAT*/
void adc_open_channel(int channel_type)
{
	unsigned long state;
    unsigned long regval;

	/* make sure the saradc is power on  */
	if( (__raw_readl(SAR_ADC_ACR_REG2) &  (1<<0))  ==  (1<<0))
	{
		pr_debug("saradc is power down, please initial first.\n");
	}

	/*
    *                  check whether the channel already open
    * H3/H3B chip register(0x0800005C) bit5 and bit6 enable/disable Ain0/Ain1 sample.
    * H3D chip register(0x0800005C) bit6 and bit7 enable/disable Ain0/Ain1 sample.
    */
#ifdef CONFIG_MACH_AK37D
    if(channel_type > AK_ADC1_BAT)
        regval |= ( 1<<(6+3) );
    else
        regval |= ( 1<<(6+channel_type) );
#else
    regval = (1<<(5+channel_type));
#endif
	if( (__raw_readl(SAR_IF_CFG_REG) &  regval) == regval )
	{
		pr_debug("this channel already open.\n");
		return ;
	}

	/* reserve the sample switch state  */
	state = (__raw_readl(SAR_IF_CFG_REG) & (1<<0));

	/* close sample  */
	regval = __raw_readl(SAR_IF_CFG_REG);
    regval &= (~(1<<0));
    __raw_writel(regval,SAR_IF_CFG_REG);

	/* clear channel interrupt state and sample interrupt state  */
	regval = __raw_readl(SAR_IF_INT_STATUS_REG);
    regval &= (~((1<<0) | (1<<(channel_type+1))));
    __raw_writel(regval,SAR_IF_INT_STATUS_REG);

    /*
    *                  enable channel
    * H3/H3B chip register(0x0800005C) bit5 and bit6 enable/disable Ain0/Ain1 sample.
    * H3D chip register(0x0800005C) bit6 and bit7 enable/disable Ain0/Ain1 sample.
    */
	regval = __raw_readl(SAR_IF_CFG_REG);
#ifdef CONFIG_MACH_AK37D
    if(channel_type > AK_ADC1_BAT)
        regval |= ( 1<<(6+3) );
    else
        regval |= ( 1<<(6+channel_type) );
#else
    regval |= ( 1<<(5+channel_type));
#endif
    __raw_writel(regval,SAR_IF_CFG_REG);

	/* resume the sample switch state  */
	regval = __raw_readl(SAR_IF_CFG_REG);
    regval |= state;
    __raw_writel(regval,SAR_IF_CFG_REG);

}

int adc_open_init(int channel_type)
{
	unsigned long  clkdiv;
    unsigned long regval;

	spin_lock_init(&adc1_lock);
#if defined(CONFIG_MACH_AK37D) || defined(CONFIG_MACH_AK39EV330)
	/* reset saradc controller */
	regval = __raw_readl(RESET_CTRL_REG);
    regval &= (~(1<<30));
    __raw_writel(regval,RESET_CTRL_REG);

	/* config adc1 clk */
	clkdiv = ADC1_MAIN_CLK/ADC1_DEFAULT_CLK - 1;
	clkdiv &= 0x7;
	adc1_clk_cfg(clkdiv);

	/* release reset controller */
	regval = __raw_readl(RESET_CTRL_REG);
    regval |= (1<<30);
    __raw_writel(regval,RESET_CTRL_REG);
#elif defined(CONFIG_MACH_AK37E)
    /* reset saradc controller */
	regval = __raw_readl(RESET_CTRL_REG);
    regval |= (1<<30);
    __raw_writel(regval,RESET_CTRL_REG);

	/* config adc1 clk */
	clkdiv = ADC1_MAIN_CLK/ADC1_DEFAULT_CLK - 1;
	clkdiv &= 0x7;
	adc1_clk_cfg(clkdiv);

    /* release reset controller */
	regval = __raw_readl(RESET_CTRL_REG);
    regval &= (~(1<<30));
    __raw_writel(regval,RESET_CTRL_REG);    
 #endif   
	/* disable all sample */
    /*
    * H3/H3B chip register(0x0800005C) bit5 and bit6 enable/disable Ain0/Ain1 sample.
    * H3D chip register(0x0800005C) bit6 and bit7 enable/disable Ain0/Ain1 sample.
    */
	regval = __raw_readl(SAR_IF_CFG_REG);
    /*H3D chip has 4 adc channel for touch screen */
#ifdef CONFIG_MACH_AK37D
    regval &= ( ~( (1<<0) | (0xf<<6) ) );
#else
    regval &= ( ~( (1<<0) | (0x7<<5) ) );
#endif
    __raw_writel(regval,SAR_IF_CFG_REG);

	/* clear all adc1 interrupt state */
	regval = __raw_readl(SAR_IF_INT_STATUS_REG);
    regval = 0x0;
    __raw_writel(regval,SAR_IF_INT_STATUS_REG);

	/* mask all adc1 interrupt */
	regval = __raw_readl(SAR_IF_CFG_REG);
    regval &= (~ (0xf<<1));
    __raw_writel(regval,SAR_IF_CFG_REG);

	/* power on saradc */
	power_on_adc1();
    /*reset saradc analog */
    regval = __raw_readl(SAR_ADC_ACR_REG2);
    regval &= ~(1<<1);
    __raw_writel(regval,SAR_ADC_ACR_REG2);

    regval = __raw_readl(SAR_ADC_ACR_REG2);
    regval |= (1<<1);
    __raw_writel(regval,SAR_ADC_ACR_REG2);

	/*  vref select  */
    if (vref_select == SARADC_VREF_USE_HPVDD){
        /* use HPVDD(3.3v)*/
	    regval = __raw_readl(SAR_ADC_ACR_REG2);
        regval &= (~(1<<3));
        __raw_writel(regval,SAR_ADC_ACR_REG2);

        regval = __raw_readl(SAR_ADC_ACR_REG2);
        regval &= (~(1<<14));
        __raw_writel(regval,SAR_ADC_ACR_REG2);
    }else if (vref_select == SARADC_VREF_USE_BGR){
        /* use BGR(3.0v)*/
	    regval = __raw_readl(SAR_ADC_ACR_REG2);
        regval &= (~(1<<3));
        __raw_writel(regval,SAR_ADC_ACR_REG2);

        regval = __raw_readl(SAR_ADC_ACR_REG2);
        regval |= (1<<14);
        __raw_writel(regval,SAR_ADC_ACR_REG2);
    }

	/* disable  sample   */
	regval = __raw_readl(SAR_IF_CFG_REG);
    regval &= (~(1<<0));
    __raw_writel(regval,SAR_IF_CFG_REG);

	adc_close_channel(channel_type);

	adc_config_channel(clkdiv , channel_type);

	adc_open_channel(channel_type);

	return 0;
}
static int anyka_saradc_read_raw(struct iio_dev *indio_dev,
				    struct iio_chan_spec const *chan,
				    int *val, int *val2, long mask)
{
	struct anyka_saradc *info = iio_priv(indio_dev);
	int ret;

	switch (mask) {
	case IIO_CHAN_INFO_RAW:
		mutex_lock(&indio_dev->mlock);

		*val = adc1_read_channel(chan->channel);
		if (*val < 0)
			return *val;

		mutex_unlock(&indio_dev->mlock);
		return IIO_VAL_INT;
	case IIO_CHAN_INFO_SCALE:
        /*  vref select  */
        if (vref_select == SARADC_VREF_USE_HPVDD){
            /* use HPVDD(3.3v)*/
	        ret = 3300;
        }else if (vref_select == SARADC_VREF_USE_BGR){
            /* use BGR(2.970v)*/
            ret = 2970;
        }

		*val = ret / 1000;
		*val2 = info->data->num_bits;
		return IIO_VAL_FRACTIONAL_LOG2;
	default:
		return -EINVAL;
	}
}


static const struct iio_info anyka_saradc_iio_info = {
	.read_raw = anyka_saradc_read_raw,
	.driver_module = THIS_MODULE,
};

#define ADC_CHANNEL(_index, _id) {				\
	.type = IIO_VOLTAGE,					\
	.indexed = 1,						\
	.channel = _index,					\
	.info_mask_separate = BIT(IIO_CHAN_INFO_RAW),		\
	.info_mask_shared_by_type = BIT(IIO_CHAN_INFO_SCALE),	\
	.datasheet_name = _id,					\
}

static const struct iio_chan_spec anyka_saradc_iio_channels[] = {
	ADC_CHANNEL(0, "adc0"),
	ADC_CHANNEL(1, "adc1"),
	ADC_CHANNEL(2, "adc2"),
#ifdef CONFIG_MACH_AK37D
	ADC_CHANNEL(3, "adc3"),
	ADC_CHANNEL(4, "adc4"),
	ADC_CHANNEL(5, "adc5"),
	ADC_CHANNEL(6, "adc6"),
#endif
};

static const struct anyka_saradc_data saradc_data = {
	.num_bits = 12,
	.channels = anyka_saradc_iio_channels,
	.num_channels = ARRAY_SIZE(anyka_saradc_iio_channels),
	.clk_rate = 3000000,
};


static const struct of_device_id anyka_saradc_match[] = {
	{
		.compatible = "anyka,ak37d-sar-adc",
		.data = &saradc_data,
	},
	{
		.compatible = "anyka,ak39ev330-sar-adc",
		.data = &saradc_data,
	},
	{
		.compatible = "anyka,ak37e-sar-adc",
		.data = &saradc_data,
	},
	{},
};
MODULE_DEVICE_TABLE(of, anyka_saradc_match);



static int anyka_saradc_probe(struct platform_device *pdev)
{
	struct anyka_saradc *info = NULL;
	struct device_node *np = pdev->dev.of_node;
	struct iio_dev *indio_dev = NULL;
	struct resource	*mem;
	const struct of_device_id *match;
	int ret;

	if (!np)
		return -ENODEV;

	indio_dev = devm_iio_device_alloc(&pdev->dev, sizeof(*info));
	if (!indio_dev) {
		dev_err(&pdev->dev, "failed allocating iio device\n");
		return -ENOMEM;
	}
	info = iio_priv(indio_dev);

	match = of_match_device(anyka_saradc_match, &pdev->dev);
	info->data = match->data;

	mem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	info->regs = devm_ioremap_resource(&pdev->dev, mem);
	if (IS_ERR(info->regs))
		return PTR_ERR(info->regs);

	info->clk = devm_clk_get(&pdev->dev, NULL);
	if (IS_ERR(info->clk)) {
		dev_err(&pdev->dev, "failed to get adc clock\n");
		return PTR_ERR(info->clk);
	}

	/*
	 * Use a default value for the converter clock.
	 * This may become user-configurable in the future.
	 */
	ret = clk_set_rate(info->clk, info->data->clk_rate);
	if (ret < 0) {
		dev_err(&pdev->dev, "failed to set adc clk rate, %d\n", ret);
		return ret;
	}

	ret = clk_prepare_enable(info->clk);
	if (ret < 0) {
		dev_err(&pdev->dev, "failed to enable converter clock\n");
		goto err_clk;
	}

	platform_set_drvdata(pdev, indio_dev);

	ret = of_property_read_u32(pdev->dev.of_node, "vref-select",
				   &vref_select);
	if (ret < 0) {
		dev_warn(&pdev->dev,
			 "Could not read vref-select property\n");
	}

    ret = of_property_read_u32(pdev->dev.of_node, "battery-divider",
				   &battery_divider);
	if (ret < 0) {
		dev_warn(&pdev->dev,
			 "Could not read battery-divider property\n");
	}

    ret = of_property_read_u32(pdev->dev.of_node, "sampling-num",
				   &sampling_num);
	if (ret < 0) {
		dev_warn(&pdev->dev,
			 "Could not read battery-divider property\n");
	}

	indio_dev->name = dev_name(&pdev->dev);
	indio_dev->dev.parent = &pdev->dev;
	indio_dev->dev.of_node = pdev->dev.of_node;
	indio_dev->info = &anyka_saradc_iio_info;
	indio_dev->modes = INDIO_DIRECT_MODE;

	indio_dev->channels = info->data->channels;
	indio_dev->num_channels = info->data->num_channels;

	ret = iio_device_register(indio_dev);
	if (ret)
		goto err_clk;

    sysfs_create_group(&pdev->dev.kobj, &aksaradc_attrs);

	return 0;

err_clk:
	clk_disable_unprepare(info->clk);

	return ret;
}

static int anyka_saradc_remove(struct platform_device *pdev)
{
	struct iio_dev *indio_dev = platform_get_drvdata(pdev);
	struct anyka_saradc *info = iio_priv(indio_dev);

    sysfs_remove_group(&pdev->dev.kobj, &aksaradc_attrs);

	iio_device_unregister(indio_dev);
	clk_disable_unprepare(info->clk);
	return 0;
}

#ifdef CONFIG_PM
static int anyka_saradc_suspend(struct platform_device *pdev, pm_message_t state)
{
	pr_info("%s\n", __func__);

	return 0;
}

static int anyka_saradc_resume(struct platform_device *pdev)
{
	pr_info("%s\n", __func__);

	return 0;
}
#else
#define anyka_saradc_suspend NULL
#define anyka_saradc_resume NULL
#endif

static struct platform_driver anyka_saradc_driver = {
	.probe		= anyka_saradc_probe,
	.remove		= anyka_saradc_remove,
	.suspend	= anyka_saradc_suspend,
	.resume		= anyka_saradc_resume,
	.driver		= {
		.name	= "anyka-saradc",
		.of_match_table = of_match_ptr(anyka_saradc_match),
		.owner		= THIS_MODULE,
	},
};


static int __init ak_saradc_init(void)
{
	return platform_driver_register(&anyka_saradc_driver);
}

static void __exit ak_saradc_exit(void)
{
	platform_driver_unregister(&anyka_saradc_driver);
}

module_init(ak_saradc_init);
module_exit(ak_saradc_exit);


MODULE_DESCRIPTION("Anyka Sar adc driver");
MODULE_AUTHOR("Anyka Microelectronic Ltd.");
MODULE_LICENSE("GPL");
MODULE_VERSION("1.0.05");
