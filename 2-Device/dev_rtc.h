#ifndef __DEV_RTC_H
#define __DEV_RTC_H

typedef struct RealTime {
	unsigned char year;
	unsigned char month;
	unsigned char Day;
	unsigned char week;
}RealDate;

typedef struct RealDate {
	unsigned char hour;
	unsigned char minute;
	unsigned char second;
}RealTime;

typedef struct RTCDev {
	RealTime Time;
	RealDate Date;
	int (*Init)(struct RTCDev *ptdev);
	int (*SetTime)(struct RTCDev *ptdev);
	int (*GetTime)(struct RTCDev *ptdev);	
}RTCDevice;

RTCDevice *GetRTCDevcie(void);

#endif /* __DEV_RTC_H */

