#ifndef __DEV_ADC_H
#define __DEV_ADC_H


typedef struct ADCDev {
	char *name;
	void *port;
	unsigned char channel;
	int (*Init)(struct ADCDev *ptdev);
	int (*Start)(struct ADCDev *ptdev);
	int (*Stop)(struct ADCDev *ptdev);
	int (*Read)(struct ADCDev *ptdev,unsigned short *buf,unsigned int length);
	struct ADCDev *next;
}ADCDevice;

void ADCDeviceRegister(void);
int ADCDeviceInsert(ADCDevice *Ptdev);
ADCDevice *ADCDeviceFind(char *name);

#endif /* __DEV_ADC_H */

