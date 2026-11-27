#include "Headers/CustomizeAPI.h"

using namespace Gdiplus;

namespace CustomAPI {

	// RectAPI:

	RECT RectAPI::DrawRect(HWND Window, RECT Region, COLORREF Color) {

		HDC SetDC = GetDC(Window);

		if (SetDC) {

			HBRUSH RectBackground = ColorAPI::CreateBrush(Color);
			FillRect(SetDC, &Region, RectBackground);
			DeleteObject(RectBackground);
			ReleaseDC(Window, SetDC);

		}

		return Region;

	}

	RECT RectAPI::DrawRoundedRect(HWND Window, RECT Region, COLORREF Color, int Rounded) {

		HDC SetDC = GetDC(Window);

		if (SetDC) {

			HBRUSH LocalBrush = ColorAPI::CreateBrush(Color);
			HGDIOBJ Restore = SelectObject(SetDC, LocalBrush);

			RoundRect(SetDC, Region.left, Region.top, Region.right, Region.bottom, Rounded * 2, Rounded * 2);

			SelectObject(SetDC, Restore);
			DeleteObject(LocalBrush);
			ReleaseDC(Window, SetDC);

		}

		return Region;

	}

	void RectAPI::DrawTransparentRect(HDC hdc, RECT Region, COLORREF Color, BYTE Opacity, int Rounded) {

		Graphics PaintSetting(hdc);
		PaintSetting.SetSmoothingMode(SmoothingModeAntiAlias);
		SolidBrush RectColor(Gdiplus::Color(Opacity, GetRValue(Color), GetGValue(Color), GetBValue(Color)));

		if (Rounded > 0) {
			GraphicsPath PaintCoordinates;
			PaintCoordinates.AddArc(Region.left, Region.top, Rounded, Rounded, 180, 90);
			PaintCoordinates.AddArc(Region.right - Rounded, Region.top, Rounded, Rounded, 270, 90);
			PaintCoordinates.AddArc(Region.right - Rounded, Region.bottom - Rounded, Rounded, Rounded, 0, 90);
			PaintCoordinates.AddArc(Region.left, Region.bottom - Rounded, Rounded, Rounded, 90, 90);
			PaintCoordinates.CloseFigure();
			PaintSetting.FillPath(&RectColor, &PaintCoordinates);
		}
		else {
			PaintSetting.FillRectangle(
				&RectColor,
				static_cast<INT>(Region.left),
				static_cast<INT>(Region.top),
				static_cast<INT>(Region.right - Region.left),
				static_cast<INT>(Region.bottom - Region.top)
			);
		}

	}

	// ColorAPI:

	HBRUSH ColorAPI::CreateBrush(COLORREF Color) {

		HBRUSH FillBrush = CreateSolidBrush(Color);
		return FillBrush;

	}

	// WindowDesignAPI:

	BOOL WindowDesignAPI::UpdateWindowSettings(HWND Window, DWORD CheckParameter) {

		if (!Window || !IsWindow(Window)) {

			MessageBox(
				NULL,
				L"The program issued a command to change the settings of a non-existent window.",
				L"Update Service Error.",
				MB_ICONERROR
			);

			return FALSE;

		}

		if (CheckParameter == 1) {

			LONG_PTR ExtendedCheck = GetWindowLongPtrW(Window, GWL_EXSTYLE);
			return (ExtendedCheck & WS_EX_LAYERED) != 0;

		}

		return FALSE;

	}

	void WindowDesignAPI::SetWindowMode(HWND Window, COLORREF Color, DWORD Mode) {

		if (Mode == 1) {

			SetLayeredWindowAttributes(Window, Color, LAYERED, LWA_COLORKEY);
		}

		else if (Mode == 2) {
			SetLayeredWindowAttributes(Window, Color, 255, LWA_ALPHA);
		}

		else if (Mode == 3) {
			BOOL SetDark = TRUE;
			DwmSetWindowAttribute(Window, 20, &SetDark, sizeof(SetDark));
		}

		else {
			return;
		}

	}

	// TextAPI:

	void TextAPI::WindowText(HDC Window, int x, int y, LPCWSTR Text) {

		TextOut(Window, x, y, Text, wcslen((const wchar_t*)Text));

	}

	void TextAPI::RectCenteredText(HDC hdc, RECT Rect, LPCWSTR Text) {
		DrawText(hdc, Text, -1, &Rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}

}