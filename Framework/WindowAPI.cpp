#include "Headers/WindowAPI.h"

namespace WindowAPI {

	ATOM ClassRegistration(
		WNDCLASSEX& RegistrationClass,
		LPCWSTR ClassName, WNDPROC WndProc,
		HINSTANCE WindowInstance, HBRUSH Background,
		LPCWSTR CursorStyle, HICON DefaultIcon, HICON SmallIcon,
		UINT WindowStyle

	) {
		ZeroMemory(&RegistrationClass, sizeof(RegistrationClass));
		RegistrationClass.cbSize = sizeof(WNDCLASSEX);
		RegistrationClass.lpszClassName = ClassName;
		RegistrationClass.lpfnWndProc = WndProc;
		RegistrationClass.hInstance = WindowInstance;
		RegistrationClass.hbrBackground = Background;
		RegistrationClass.hCursor = LoadCursor(NULL, CursorStyle);
		RegistrationClass.hIcon = DefaultIcon;
		RegistrationClass.hIconSm = SmallIcon;
		RegistrationClass.style = WindowStyle;

		ATOM RegisterData = RegisterClassEx(&RegistrationClass);

		return RegisterData;

	}

	Container FillContainer(
		DWORD exStyle, std::wstring className,
		std::wstring windowName, DWORD windowStyle,
		int spawnX, int spawnY, int windowWidth,
		int windowHeight, HWND windowFamily, HMENU windowId,
		HINSTANCE windowPassport, LPVOID lpParam
	) {

		Container Filled;

		Filled.ExStyle = exStyle, Filled.ClassName = std::move(className);
		Filled.WindowName = std::move(windowName), Filled.WindowStyle = windowStyle;
		Filled.SpawnX = spawnX; Filled.SpawnY = spawnY;
		Filled.WindowWidth = windowWidth; Filled.WindowHeight = windowHeight;
		Filled.WindowFamily = windowFamily; Filled.WindowId = windowId;
		Filled.WindowPassport = windowPassport; Filled.LpParam = lpParam;

		return Filled;

	}

	HWND LiteWindow(WNDCLASSEX Class, LPCWSTR WindowName, HBRUSH Background, int Width, int Height) {

		Class.cbSize = sizeof(WNDCLASSEX);

		if (Background) {
			Class.hbrBackground = Background;
		}

		if (!RegisterClassExW(&Class)) {
			if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
				return nullptr;
			}
		}

		POINT ScreenSize = MathAPI::ServiceMath::CalculateDisplayCenter();

		ScreenSize.x -= (Width / 2);
		ScreenSize.y -= (Height / 2);

		HWND Window = CreateWindowExW(
			0, Class.lpszClassName, WindowName,
			WS_OVERLAPPEDWINDOW, ScreenSize.x, ScreenSize.y,
			Width, Height, nullptr, nullptr, Class.hInstance, nullptr

		);

		if (Window) {
			ShowWindow(Window, SW_SHOW);
			UpdateWindow(Window);

		}

		return Window;

	}

}