#ifndef __Libs_H
#define __Libs_H

#include "config.h"

#if USE_PRINTF_LIB
	#include "./printf/printf.h"
#endif 

#if USE_BUFFER_LIB
	#include "./ring_buffer/ring_buffer.h"
#endif 

#endif /* __DEVICES_H */

