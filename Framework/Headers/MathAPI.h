#pragma once
#include <windows.h>

namespace MathAPI {

	namespace ServiceMath {
		void CalculateDisplaySize(int* Width, int* Height);
		POINT CalculateDisplayCenter();

	}

	namespace WindowMath {
		RECT CalculateWindowSize(HWND CalculatingWindow);
		POINT CalculateWindowCenter(HWND CalculationWindow);

	}

	POINT FillPoint(POINT* TargetPoint);

}