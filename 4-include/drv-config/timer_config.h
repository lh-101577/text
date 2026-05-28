#ifndef __TIMER_CONFIG_H
#define __TIMER_CONFIG_H

#define SYSTICK		\
{					\
	.name = "SYSTICK", \
	.prot = SysTick, \
	.channel = 0, \
	.status = 0 , \
	.Init = TimerDrvInit, \
	.State = TimerDrvStart, \
	.Stop = TimerDrvStop, \
	.GetCount = TimerDrvGetCount, \
	.Control = TimerDrvControl,\
	.IrqHandler = NULL,	\
	.next = NULL, \
}
#define TIM2DEV		\
{					\
	.name = "TIM2", \
	.prot = TIM2,  \
	.channel = 0, \
	.status = 0 , \
	.Init = TimerDrvInit, \
	.State = TimerDrvStart, \
	.Stop = TimerDrvStop, \
	.GetCount = TimerDrvGetCount, \
	.Control = TimerDrvControl,\
	.IrqHandler = NULL,	\
	.next = NULL, \
}

#define TIM4DEV		\
{					\
	.name = "TIM4", \
	.prot = TIM4,  \
	.channel = 0, \
	.status = 0 , \
	.Init = TimerDrvInit, \
	.State = TimerDrvStart, \
	.Stop = TimerDrvStop, \
	.GetCount = TimerDrvGetCount, \
	.Control = TimerDrvControl,\
	.IrqHandler = NULL,	\
	.next = NULL, \
}

#define TIM5DEV		\
{					\
	.name = "TIM5", \
	.prot = TIM5,  \
	.channel = 0, \
	.status = 0 , \
	.Init = TimerDrvInit, \
	.State = TimerDrvStart, \
	.Stop = TimerDrvStop, \
	.GetCount = TimerDrvGetCount, \
	.Control = TimerDrvControl,\
	.IrqHandler = NULL,	\
	.next = NULL, \
}

#define TIM10DEV		\
{					\
	.name = "TIM10", \
	.prot = TIM10,  \
	.channel = 0, \
	.status = 0 , \
	.Init = TimerDrvInit, \
	.State = TimerDrvStart, \
	.Stop = TimerDrvStop, \
	.GetCount = TimerDrvGetCount, \
	.Control = TimerDrvControl,\
	.IrqHandler = NULL,	\
	.next = NULL, \
}


#define TIM3PWM3		\
{					\
	.name = "TIM3 PWM3", \
	.prot = TIM3,  \
	.channel = 3, \
	.status = 0 , \
	.Init = PWMDrvInit, \
	.State = PWMDrvState, \
	.Stop = PWMDrvStop, \
	.GetCount = NULL, \
	.Control = PWMDrvControl,\
	.next = NULL, \
}

#define TIM1PWM1		\
{					\
	.name = "TIM1 PWM1", \
	.prot = TIM1,  \
	.channel = 1, \
	.status = 0 , \
	.Init = PWMDrvInit, \
	.State = PWMDrvState, \
	.Stop = PWMDrvStop, \
	.GetCount = NULL, \
	.Control = PWMDrvControl,\
	.next = NULL, \
}

#define TIM8PWM1		\
{					\
	.name = "TIM8 PWM1", \
	.prot = TIM8,  \
	.channel = 1, \
	.status = 0 , \
	.Init = PWMDrvInit, \
	.State = PWMDrvState, \
	.Stop = PWMDrvStop, \
	.GetCount = NULL, \
	.Control = PWMDrvControl,\
	.next = NULL, \
}

#define TIM8PWM2		\
{					\
	.name = "TIM8 PWM2", \
	.prot = TIM8,  \
	.channel = 2, \
	.status = 0 , \
	.Init = PWMDrvInit, \
	.State = PWMDrvState, \
	.Stop = PWMDrvStop, \
	.GetCount = NULL, \
	.Control = PWMDrvControl,\
	.next = NULL, \
}

#define TIM8PWM3		\
{					\
	.name = "TIM8 PWM3", \
	.prot = TIM8,  \
	.channel = 3, \
	.status = 0 , \
	.Init = PWMDrvInit, \
	.State = PWMDrvState, \
	.Stop = PWMDrvStop, \
	.GetCount = NULL, \
	.Control = PWMDrvControl,\
	.next = NULL, \
}

#define TIM8PWM4		\
{					\
	.name = "TIM8 PWM4", \
	.prot = TIM8,  \
	.channel = 4, \
	.status = 0 , \
	.Init = PWMDrvInit, \
	.State = PWMDrvState, \
	.Stop = PWMDrvStop, \
	.GetCount = NULL, \
	.Control = PWMDrvControl,\
	.next = NULL, \
}

#endif /* __TIMER_CONFIG_H */

