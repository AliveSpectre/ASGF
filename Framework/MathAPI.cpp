#include "Headers/MathAPI.h"

namespace AppMath {

	// Service Math:

	void ServiceMath::CalculateDisplaySize(int* Width, int* Height) {

		if (!Width || !Height) {
			return;
		}

		*Width = GetSystemMetrics(SM_CXSCREEN);
		*Height = GetSystemMetrics(SM_CYSCREEN);

	}

	POINT ServiceMath::CalculateDisplayCenter() {

		int LocalWidth = 0, LocalHeight = 0;
		CalculateDisplaySize(&LocalWidth, &LocalHeight);

		POINT Center;
		Center.x = LocalWidth / 2;
		Center.y = LocalHeight / 2;

		return Center;

	}

	// Window Math:

	RECT WindowMath::CalculateWindowSize(HWND CalculatingWindow) {

		RECT WindowRect = { 0, 0, 0, 0 };
		GetClientRect(CalculatingWindow, &WindowRect);

		if (WindowRect.left == 0 && WindowRect.top == 0 && WindowRect.right == 0 && WindowRect.bottom == 0) {
			return RECT{ -1, -1, -1, -1 };
		}

		return WindowRect;

	}

	POINT WindowMath::CalculateWindowCenter(HWND CalculationWindow) {

		RECT LocalRectCopy = WindowMath::CalculateWindowSize(CalculationWindow);
		if (LocalRectCopy.left == -1 && LocalRectCopy.top == -1 && LocalRectCopy.right == -1 && LocalRectCopy.bottom == -1) {
			return { -1, -1 };
		}

		POINT Center;
		Center.x = (LocalRectCopy.left + LocalRectCopy.right) / 2;
		Center.y = (LocalRectCopy.top + LocalRectCopy.bottom) / 2;

		return Center;

	}

	// Default:

	POINT FillPoint(POINT* Target, int PosX, int PosY) {
		
		Target->x = PosX;
		Target->y = PosY;

		return *Target;

	}

}