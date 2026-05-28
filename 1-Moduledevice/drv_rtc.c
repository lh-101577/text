#include "devices.h"
#include "drivers.h"
#include "errmo.h"
#include "Libs.h"
#include "stm32f4xx_hal.h"

static int RTCDevInit(struct RTCDev *ptdev);
static int RTCDevSetTime(struct RTCDev *ptdev);
static int RTCDevGetTime(struct RTCDev *ptdev);	

extern RTC_HandleTypeDef hrtc;

RTCDevice gRTCDev = {
	.Date.year = 26,
	.Date.month = 2,
	.Date.Day = 28,
	.Date.week = 3,
	.Time.hour = 23,
	.Time.minute = 59,
	.Time.second = 55,
	.Init = RTCDevInit,
	.SetTime = RTCDevSetTime,
	.GetTime = RTCDevGetTime
};
RTCDevice *GetRTCDevcie(void)
{
	return &gRTCDev;
}
static int RTCDevInit(struct RTCDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	unsigned int Data = HAL_RTCEx_BKUPRead(&hrtc,RTC_BKP_DR0);
	if(Data != RTC_SET_TIME_FLAG)
	{
		RTC_DateTypeDef nDate;
		nDate.Year = ptdev->Date.year;
		nDate.Month = ptdev->Date.month;
		nDate.Date = ptdev->Date.Day;
		nDate.WeekDay = ptdev->Date.week;
		
		HAL_StatusTypeDef status =  HAL_RTC_SetDate(&hrtc,&nDate,RTC_FORMAT_BIN);
		if(status != HAL_OK) return -EIO;
		
		unsigned int *pDate = (unsigned int *)&nDate.WeekDay;
		HAL_RTCEx_BKUPWrite(&hrtc,RTC_BKP_DR1,*pDate);
				
		RTC_TimeTypeDef nTime;
		nTime.Hours = ptdev->Time.hour;
		nTime.Minutes = ptdev->Time.minute;
		nTime.Seconds = ptdev->Time.second;
		
		status =  HAL_RTC_SetTime(&hrtc,&nTime,RTC_FORMAT_BIN);
		if(status != HAL_OK) return -EIO;
		
		unsigned int *pTime = (unsigned int *)&ptdev->Time.hour;
		*pTime = (*pTime) & 0x00FFFFFF;
		HAL_RTCEx_BKUPWrite(&hrtc,RTC_BKP_DR2,*pTime);
		
		HAL_RTCEx_BKUPWrite(&hrtc,RTC_BKP_DR0,RTC_SET_TIME_FLAG);
	}
	else
	{
		RTC_DateTypeDef nDate;
		unsigned int nData = HAL_RTCEx_BKUPRead(&hrtc,RTC_BKP_DR1);
		
		nDate.Year = (nData & 0xFF000000) >> 24;
		nDate.Date = (nData & 0x00FF0000) >> 16;
		nDate.Month = (nData & 0x0000FF00) >> 8;
		nDate.WeekDay = (nData & 0x000000FF);
		
//		HAL_StatusTypeDef status =  HAL_RTC_SetDate(&hrtc,&nDate,RTC_FORMAT_BIN);
//		if(status != HAL_OK) return -EIO;
		
		ptdev->Date.year = nDate.Year;
		ptdev->Date.month = nDate.Month;
		ptdev->Date.Day = nDate.Date;
		ptdev->Date.week = nDate.WeekDay;
	}
	return ESUCCESS;
}
static int RTCDevSetTime(struct RTCDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	RTC_DateTypeDef nDate;
	nDate.Year = ptdev->Date.year;
	nDate.Month = ptdev->Date.month;
	nDate.Date = ptdev->Date.Day;
	nDate.WeekDay = ptdev->Date.week;
	
	HAL_StatusTypeDef status =  HAL_RTC_SetDate(&hrtc,&nDate,RTC_FORMAT_BIN);
	if(status != HAL_OK) return -EIO;
				
	RTC_TimeTypeDef nTime;
	nTime.Hours = ptdev->Time.hour;
	nTime.Minutes = ptdev->Time.minute;
	nTime.Seconds = ptdev->Time.second;
	
	status =  HAL_RTC_SetTime(&hrtc,&nTime,RTC_FORMAT_BIN);
	if(status != HAL_OK) return -EIO;
	
	HAL_RTCEx_BKUPWrite(&hrtc,RTC_BKP_DR0,RTC_SET_TIME_FLAG);
}
static int RTCDevGetTime(struct RTCDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	RTC_DateTypeDef nDate;
	HAL_StatusTypeDef status =  HAL_RTC_GetDate(&hrtc,&nDate,RTC_FORMAT_BIN);
	if(status != HAL_OK) return -EIO;
	unsigned int *pDate = (unsigned int *)&nDate.WeekDay;
	HAL_RTCEx_BKUPWrite(&hrtc,RTC_BKP_DR1,*pDate);

	RTC_TimeTypeDef nTime;
	status =  HAL_RTC_GetTime(&hrtc,&nTime,RTC_FORMAT_BIN);
	if(status != HAL_OK) return -EIO;

	ptdev->Date.year = nDate.Year;
	ptdev->Date.month = nDate.Month;
	ptdev->Date.Day = nDate.Date;
	ptdev->Date.week = nDate.WeekDay;
	
	ptdev->Time.hour = nTime.Hours;
	ptdev->Time.minute = nTime.Minutes;
	ptdev->Time.second = nTime.Seconds;
	
	return ESUCCESS;
}

