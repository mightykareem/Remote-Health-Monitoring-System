#include "globals.h"
#include "RMC2.h"

RMC2& rmc2() {
	static RMC2 instance;
	return instance;
}
