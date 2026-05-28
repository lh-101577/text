#ifndef __DEV_AT24C_H
#define __DEV_AT24C_H

typedef struct AT24CDev {
	char *name;
	int (*Init)(struct AT24CDev *ptdev);
	int (*Write)(struct AT24CDev *ptdev,unsigned short addr,unsigned char *wbuf,unsigned short length);
	int (*Read)(struct AT24CDev *ptdev,unsigned short addr,unsigned char *rbuf,unsigned short length);
	
}AT24CDevice;


#define UAE_AT24C02_MODULE				(1)
#define PAGE_SIZE						(8)

#if UAE_AT24C01A_MODULE
	#define MEM_SIZE_MAX				(128)
#endif /* UAE_AT24C01A_MODULE */
#if UAE_AT24C02_MODULE
	#define MEM_SIZE_MAX				(256)
	AT24CDevice *GetAT24C02Device(void);
#endif /* UAE_AT24C01A_MODULE */
#if UAE_AT24C04_MODULE
	#define MEM_SIZE_MAX				(512)
#endif /* UAE_AT24C01A_MODULE */
#if UAE_AT24C08A_MODULE
	#define MEM_SIZE_MAX				(1024)
#endif /* UAE_AT24C01A_MODULE */
#if UAE_AT24C016A_MODULE
	#define MEM_SIZE_MAX				(2048)
#endif /* UAE_AT24C01A_MODULE */

#endif /* __DEV_AT24C_H */
