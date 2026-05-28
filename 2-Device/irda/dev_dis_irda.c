#include "devices.h"
#include "errmo.h"
#include "Libs.h"

static int IrdaDevInit(struct IrdaDev *ptdev);
static int IrdaDevIrdaRead(struct IrdaDev *ptdev);
static int IrdaDevCode(struct IrdaDev *ptdev);

/* 20¼üÒ£¿ØÆ÷Âë±í */
const unsigned char KeyCode[20] = {
0x45, 0x47, 0x44, 0x40, 0x43, 
0x07, 0x15, 0x09, 0x16, 0x19, 
0x0D, 0x0C, 0x18, 0x5E, 0x08, 
0x1C, 0x5A, 0x42, 0x52, 0x4A
};
const char *KeyName[20] = {
"Open",   "Menu",    "Test",    "+", "Return", 
"Back",   "Suspend", "Forward", "0", "-", 
"Cancle", "1",       "2",       "3", "4", 
"5",      "6",       "7",       "8", "9"
};

static RingBuffer *gIrdabuf = NULL;
static TimerDevice *pTim10 = NULL;


IrdaDevice gIrdaDev = {
	.name = "NEC",
	.key = NULL,
	.Init = IrdaDevInit,
	.IrdaRead = IrdaDevIrdaRead
};

IrdaDevice *GetIrdaDevice(void)
{
	return &gIrdaDev;
}

static void IrdaIrqHandler(void)
{
	if(pTim10 == NULL) return;
	if(gIrdabuf == NULL) return;
	
    volatile unsigned int tick = pTim10->GetCount(pTim10);
    gIrdabuf->Write(gIrdabuf, (unsigned char *)&tick, sizeof(unsigned int));
}

static int IrdaDevInit(struct IrdaDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	GPIODevice *pPB1 = IODeviceFind("PB1");
	if(pPB1 == NULL) return -EIO;
	pPB1->IrqHandler = IrdaIrqHandler;
	if(pPB1->Init(pPB1) != ESUCCESS) return -EIO;
	
	pTim10 = TimerDeviceFind("TIM10");
	if(pTim10 == NULL) return -EIO;
	if(pTim10->Init(pTim10) != ESUCCESS) return -EIO;
	if(pTim10->Control(pTim10,SET_PREIOD_VALUE,10000) != ESUCCESS) return -EIO;
	if(pTim10->State(pTim10) != ESUCCESS) return -EIO;
	
	gIrdabuf = RingBufferNew(sizeof(unsigned int)<<8);
	if(gIrdabuf == NULL) return -EIO;
	
	return ESUCCESS;
}
static int IrdaDevIrdaRead(struct IrdaDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	int code = IrdaDevCode(ptdev);
	
	if(code < 0) return -EIO;
	
	for(unsigned int i = 0; i < 20; i++)
	{
		if(KeyCode[i] == code)
		{
			ptdev->key = (char *)KeyName[i];
			
			return ESUCCESS;
		}
	}
	return -EIO;
}
static int IrdaDevCode(struct IrdaDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
    unsigned char Q = 0;
    unsigned int duty = 0;
    unsigned int tick[2] = {0};
    unsigned char step = 0;
    unsigned int timeout = 1000;
    unsigned char i = 0;
    unsigned int value = 0;
    unsigned char cnt = 0;
    unsigned int tmp_buf[64] = {0};
	while(timeout)
	{
		timeout--;
        int ret= gIrdabuf->Read(gIrdabuf, (unsigned char*)&tick[Q], sizeof(unsigned int));
        if(ret != sizeof(unsigned int))
        {
            mdelay(1);
            continue;
        }
		Q++;
		if(Q == 2)
		{
			duty = (tick[1] - tick[0]) * 10;
			tick[0] = tick[1];
			Q = 1;
		}
		switch(step)
		{
			case 0 :
			{
				if(duty <= 9500 && duty >= 8500)
				{
					step++;
				}
				break;
			}
			case 1 :
			{
				if(duty <= 5000 && duty >= 4000)
				{
					step++;
				}
				else if(duty <= 2500 && duty >= 2000)
				{
					step = 0;
				}
				else 
				{
					step = 0;
				}
				break;
			}
			case 2 :
			{
				timeout = 1000;
				tmp_buf[i] = duty;
				i++;
				if(i == 64)
				{
					i = 0;
					step++;
				}
				break;
			}
			case 3 :
			{
				timeout = 1000;
				for(unsigned char n = 0; n < 64; n+=2)
				{
					if((tmp_buf[n] >= 500) && (tmp_buf[n] <= 600))
					{
						if((tmp_buf[n+1] >= 1000) && (tmp_buf[n+1] <= 2000))
						{
							value = value + (1<<cnt);
						}
						else if(tmp_buf[n+1] >= 500 && tmp_buf[n+1] <= 600)
						{
							
						}
					}
					cnt++;
				}
				step++;
				break;
			}
			case 4 :
			{
				timeout = 1000;
				unsigned char code = (value>>16)&0xFF;
				step = 0;
				Q = 0;
				return code;
			}
			
		}
	}
	return -EIO;
}


