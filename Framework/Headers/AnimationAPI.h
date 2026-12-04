#pragma once

#include <windows.h>
#include <gdiplus.h>

#pragma comment(lib, "gdiplus.lib")

// ASGF Animation Engine ---

enum ASGF_ANIMTYPE {

	ASGF_BOTTOM = 1,
	ASGF_TOP = 2,
	ASGF_BOTTOMRIGHT = 3,
	ASGF_BOTTOMLEFT = 4,
	ASGF_TOPRIGHT = 5,
	ASGF_TOPLEFT = 6

};

enum ASGF_ANIMGET {

	ASGF_AUTO = 1,
	ASGF_HOVER = 2,
	ASGF_CLICK = 3,
	ASGF_MANUAL = 4

};

typedef struct {

	// Animation Container:

	HWND TargetWindow;
	RECT AnimatedRect;
	int AnimationTime;
	int AnimationType;
	int AnimationGet;
	BOOL AnimationReturn;
	POINT MovementPx;

	// Internal Information:

	RECT BasePos;
	DWORD LastTick;
	DWORD InitTime;
	float Progress;
	BOOL IsRunning;
	BOOL IsFinished;

} RectAnimation;

namespace AnimationAPI {

	void FillAnimationData(
		RectAnimation& Struct,
		HWND Window,
		RECT AnimatedRect,
		int AnimationTime,
		int AnimationType,
		int AnimationGet,
		BOOL AnimationReturn,
		POINT MovementPx
	);

	void SetAnimation(RectAnimation* Data, BOOL ManualStart = FALSE);

}

// ASGF Animation Engine ---