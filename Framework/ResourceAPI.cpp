#include "Headers/ResourceAPI.h"

namespace ResourceAPI {

	HICON LoadAPI::LoadResourceIcon(HINSTANCE Source, int ResourceID) {

		return LoadIconW(Source, MAKEINTRESOURCEW(ResourceID));

	}

	HCURSOR LoadAPI::LoadResourceCursor(HINSTANCE Source, int ResourceID) {

		return LoadCursorW(Source, MAKEINTRESOURCEW(ResourceID));

	}

	HFONT LoadAPI::LoadResourceFont(HINSTANCE Source, int ResourceID, LPCWSTR FontName, int FontSize, BOOL IsBold) {

		HRSRC ResourceObj = FindResourceW(Source, MAKEINTRESOURCE(ResourceID), RT_RCDATA);

		if (!ResourceObj) {
			return nullptr;

		}

		HGLOBAL ResourceData = LoadResource(Source, ResourceObj);
		if (!ResourceData) {
			return nullptr;

		}

		void* LockResourceData = LockResource(ResourceData);
		DWORD ResourceDataSize = SizeofResource(Source, ResourceObj);

		if (!LockResourceData || ResourceDataSize == 0) {
			return nullptr;

		}

		HFONT LogicalFont = CreateFontW(
			FontSize, 0, 0, 0, BOLD_FONTTYPE ? FW_BOLD : FW_NORMAL,
			FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, FontName
		);

		return LogicalFont;

	}

}
