#ifndef __DEV_DAC_H
#define __DEV_DAC_H


typedef struct DACDev {
	char *name;
	unsigned char channel;
	int (*Init)(struct DACDev *ptdev);
	int (*Write)(struct DACDev *ptdev,unsigned short *buf,unsigned int length);
	struct DACDev *next;
}DACDevice;

void DACDeviceRegister(void);
int DACDeviceInsert(DACDevice *Ptdev);
DACDevice *DACDeviceFind(char *name);

#endif /* __DEV_DAC_H */

