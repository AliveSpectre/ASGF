#pragma once
#include <windows.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include "SafetyAPI.h"

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "dwmapi.lib")

enum ASGF_Types {

	// Window Mode:
	ASGF_MODE_COLORKEY = 1,
	ASGF_MODE_ALPHA = 2,
	ASGF_MODE_DARK = 3,

	ASGF_MODE_DEFAULT = 4,

	// Fonts Variable
	ASGF_FONT_BOLD = 5,
	ASGF_FONT_ITALIC = 6,
	ASGF_FONT_DEFAULT = 7

};

struct RGBTypes {
	BYTE r, g, b;
};

constexpr RGBTypes Black = { 0, 0, 0 };
constexpr RGBTypes White = { 255, 255, 255 };
constexpr RGBTypes Gray = { 99, 99, 99 };

namespace CustomAPI {

	namespace RectAPI {
		RECT DrawRect(HWND Window, RECT Region, COLORREF Color);
		RECT DrawRoundedRect(HWND Window, RECT Region, COLORREF Color, int Rounded);
		void DrawTransparentRect(HDC hdc, RECT Region, COLORREF Color, BYTE Opacity, int Rounded);

	}

	namespace ColorAPI {
		HBRUSH CreateBrush(COLORREF Color);

	}

	namespace WindowDesignAPI {
		BOOL UpdateWindowSettings(HWND Window, DWORD CheckParameter);
		void SetWindowMode(HWND Window, COLORREF Color, DWORD Mode);
		
	}
	
	namespace TextAPI {
		void WindowText(HDC hdc, int x, int y, LPCWSTR Text);
		void RectCenteredText(HDC hdc, RECT Rect, LPCWSTR Text);

	}

	namespace FontAPI {
		void SetFont(HDC hdc, int Variable, int Size);;

	}

}