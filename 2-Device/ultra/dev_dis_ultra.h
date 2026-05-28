#ifndef __DEV_DIS_ULTRA_H
#define __DEV_DIS_ULTRA_H

typedef struct ULTRADev {
	float distance;
	int (*Init)(struct ULTRADev *ptdev);
	int (*Read)(struct ULTRADev *ptdev);
}ULTRADevice;

ULTRADevice *GetUltraDevice(void);

#endif /*  __DEV_DIS_ULTRA_H */

