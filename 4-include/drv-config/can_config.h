#ifndef __CAN_CONFIG_H
#define __CAN_CONFIG_H

#define CAN1DEV		\
{					\
	.name = "CAN1", \
	.channel = 1,	\
	.Init = DrvInit,\
	.Start = DrvStart,		\
	.Stop = DrvStop,		\
	.SetFilter = DrvSetFilter,	\
	.Write = DrvWrite,			\
	.Read = DrvRead,			\
}

#define CAN2DEV		\
{					\
	.name = "CAN2", \
	.channel = 2,	\
	.Init = DrvInit,\
	.Start = DrvStart,		\
	.Stop = DrvStop,		\
	.SetFilter = DrvSetFilter,	\
	.Write = DrvWrite,			\
	.Read = DrvRead,			\
}


#endif /* __CAN_CONFIG_H */
