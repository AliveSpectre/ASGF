#include "Headers/SafetyAPI.h"

namespace InternalAPI {

	int IsWindows11() {
		return (*(const ULONG*)(0x7FFE0000 + 0x260)) >= 22000;

	}

}