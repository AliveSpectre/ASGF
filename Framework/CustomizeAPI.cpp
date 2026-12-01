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

		if (Mode == ASGF_MODE_COLORKEY || Mode == ASGF_MODE_ALPHA) {

			if (!UpdateWindowSettings(Window, 1)) {
				LONG_PTR exStyle = GetWindowLongPtrW(Window, GWL_EXSTYLE);
				SetWindowLongPtrW(Window, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
			}

			if (Mode == ASGF_MODE_COLORKEY) {
				SetLayeredWindowAttributes(Window, Color, 0, LWA_COLORKEY);
			}

			else {
				SetLayeredWindowAttributes(Window, 0, 220, LWA_ALPHA);
			}

			return;
		}

		if (Mode == ASGF_MODE_DARK) {

			if (InternalAPI::IsWindows11()) {
				BOOL SetDark = TRUE;
				DwmSetWindowAttribute(Window, 20, &SetDark, sizeof(SetDark));
			}

			else {
				MessageBoxW(NULL, L"Warning, Some application features are not supported by your system version.", L"ASGF Notifications", MB_ICONWARNING);
			}
		}
	}

	// TextAPI:

	void TextAPI::WindowText(HDC Window, int x, int y, LPCWSTR Text) {

		TextOut(Window, x, y, Text, wcslen((const wchar_t*)Text));

	}

	void TextAPI::RectCenteredText(HDC hdc, RECT Rect, LPCWSTR Text) {
		DrawText(hdc, Text, -1, &Rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}

	// Font API

	void SetFont(HDC Window, int Variable, int Size) {

		if (!Window) {
			return;
		}

		int Weight = FW_NORMAL;
		DWORD Italic = FALSE;

		if (Variable == ASGF_FONT_BOLD) {
			Weight = FW_BOLD;
		}
		else if (Variable == ASGF_FONT_ITALIC) {
			Italic = TRUE;
		}

		int height = -MulDiv(Size, GetDeviceCaps(Window, LOGPIXELSY), 72);

		HFONT CreatingFont = CreateFontW(
			height, 0, 0, 0, Weight,
			Italic, FALSE, FALSE,
			DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
			CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
			DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI"

		);

		if (CreatingFont) {

			HFONT OldFont = (HFONT)SelectObject(Window, CreatingFont);

			if (OldFont && OldFont != GetStockObject(SYSTEM_FONT)) {
				DeleteObject(OldFont);
			}

		}
	}

}