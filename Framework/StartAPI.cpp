#include "Headers/StartAPI.h"

#pragma comment(lib, "gdiplus.lib")

namespace StartAPI {

    static ULONG_PTR gdiplusToken = 0;

    void GdiStart() {
        Gdiplus::GdiplusStartupInput gdiplusStartupInput;
        Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, nullptr);
    }

    void GdiStop() {
        if (gdiplusToken != 0) {
            Gdiplus::GdiplusShutdown(gdiplusToken);
            gdiplusToken = 0;
        }
    }

}