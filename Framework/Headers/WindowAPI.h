#pragma once
#include <windows.h>
#include <iostream> 
#include "MathAPI.h"

class Container {

public:
    DWORD ExStyle = 0;
    std::wstring ClassName;
    std::wstring WindowName;
    DWORD WindowStyle = WS_OVERLAPPEDWINDOW;
    int SpawnX = CW_USEDEFAULT;
    int SpawnY = CW_USEDEFAULT;
    int WindowWidth = CW_USEDEFAULT;
    int WindowHeight = CW_USEDEFAULT;
    HWND WindowFamily = nullptr;
    HMENU WindowId = nullptr;
    HINSTANCE WindowPassport = nullptr;
    LPVOID LpParam = nullptr;

    HWND ReturnedWindow = nullptr;

    HWND ContainerWindow() {

        if (!WindowPassport) {
            WindowPassport = GetModuleHandleW(nullptr);
        }

        ReturnedWindow = CreateWindowExW(
        ExStyle, ClassName.c_str(), WindowName.c_str(), WindowStyle,
        SpawnX, SpawnY, WindowWidth, WindowHeight,
        WindowFamily, WindowId, WindowPassport, LpParam

        );

        return ReturnedWindow;

    }

};

namespace WindowAPI {

	ATOM ClassRegistration(
		WNDCLASSEX& RegistrationClass,
		LPCWSTR ClassName, WNDPROC WndProc,
		HINSTANCE WindowInstance, HBRUSH Background,
		LPCWSTR CursorStyle, HICON DefaultIcon, HICON SmallIcon,
		UINT WindowStyle

	);

    Container FillContainer(
        DWORD ExStyle, std::wstring ClassName,
        std::wstring WindowName, DWORD WindowStyle,
        int SpawnX, int SpawnY, int WindowWidth,
        int WindowHeight, HWND WindowFamily, HMENU WindowId,
        HINSTANCE WindowPassport, LPVOID LpParam
    );

    HWND LiteWindow(WNDCLASSEX Class, LPCWSTR WindowName, HBRUSH Background, int Width, int Height);

    

}