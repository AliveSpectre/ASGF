#include <windows.h>
#include <gdiplus.h>
#include <shlwapi.h>

#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "gdiplus.lib")

namespace ResourceAPI {

	namespace LoadAPI {

		HICON LoadResourceIcon(HINSTANCE Source, int ResourceID);
		HCURSOR LoadResourceCursor(HINSTANCE Source, int ResourceID);
		HFONT LoadResourceFont(HINSTANCE Source, int ResourceID, LPCWSTR FontName, int FontSize, BOOL IsBold);
		Gdiplus::Bitmap* LoadResourceBitmap(HINSTANCE Source, int ResourceID);


	}

}