#include <Windows.h>
#include <cmath>
#include <tchar.h>
#pragma comment(lib, "winmm.lib")
#define M_PI   3.14159265358979323846264338327950288

typedef union _RGBQUAD {
	COLORREF rgb;
	struct {
		BYTE r;
		BYTE g;
		BYTE b;
		BYTE Reserved;
	};
} _RGBQUAD, * PRGBQUAD;

DWORD WINAPI Payload1 ( LPVOID lpParam ) {
	HDC desk;
	int sw, sh;
	while ( true ) {
		desk = GetDC ( nullptr );
		sw = GetSystemMetrics ( 0 );
		sh = GetSystemMetrics ( 1 );
		StretchBlt ( desk, 0, -10, sw, sh + 20, desk, 0, 0, sw, sh, SRCINVERT );
		ReleaseDC ( nullptr, desk );
		Sleep ( 4 );
	}
}

DWORD WINAPI Payload2 ( LPVOID lpParam ) {
	int w = GetSystemMetrics ( 0 );
	int h = GetSystemMetrics ( 1 );
	while ( true ) {
		HDC hdc = GetDC ( 0 );
		BitBlt ( hdc, -10, 0, w, h, hdc, 0, 0, SRCERASE );
		BitBlt ( hdc, w - 10, 0, w, h, hdc, 0, 0, SRCERASE );
		ReleaseDC ( 0, hdc );
	}
}

DWORD WINAPI shader1 ( LPVOID lpParam ) {
	HDC hdcScreen = GetDC ( nullptr ), hdcMem = CreateCompatibleDC ( hdcScreen );
	INT w = GetSystemMetrics ( 0 ), h = GetSystemMetrics ( 1 );
	BITMAPINFO bmi = { 0 };
	PRGBQUAD rgbScreen = { 0 };
	bmi.bmiHeader.biSize = sizeof ( BITMAPINFO );
	bmi.bmiHeader.biBitCount = 32;
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biWidth = w;
	bmi.bmiHeader.biHeight = h;
	HBITMAP hbmTemp = CreateDIBSection ( hdcScreen, &bmi, 0, (void**)&rgbScreen, 0, 0 );
	SelectObject ( hdcMem, hbmTemp );
	while ( true ) {
		hdcScreen = GetDC ( nullptr );
		BitBlt ( hdcMem, 0, 0, w, h, hdcScreen, 0, 0, SRCCOPY );
		for (int i = 0; i < w * h; i++) {
			int x = i % w, y = i / w;
			rgbScreen[i].rgb += x ^ y;
		}
		BitBlt ( hdcScreen, 0, 0, w, h, hdcMem, 0, 0, SRCCOPY );
		ReleaseDC ( nullptr, hdcScreen ); DeleteDC ( hdcScreen );
	}
}

DWORD WINAPI sines ( LPVOID lpParam ) {
	HDC hdc = GetDC ( 0 ); HWND wnd = GetDesktopWindow ( );
	int sw = GetSystemMetrics ( 0 ), sh = GetSystemMetrics ( 1 );
	double angle = 0;
	while ( true ) {
		hdc = GetDC ( 0 );
		for (float i = 0; i < sw + sh; i += 0.99f) {
			int a = sin ( angle ) * 20;
			BitBlt ( hdc, i, 0, 1, sh, hdc, i, a, SRCCOPY );
			angle += M_PI / 40;
			DeleteObject ( &a ); DeleteObject ( &i );
		}
		ReleaseDC ( wnd, hdc );
		DeleteDC ( hdc ); DeleteObject ( wnd ); DeleteObject ( &sw ); DeleteObject ( &sh ); DeleteObject ( &angle );
	}
}

DWORD WINAPI shader2 ( LPVOID lpParam ) {
	HDC hdcScreen = GetDC ( nullptr ), hdcMem = CreateCompatibleDC ( hdcScreen );
	INT w = GetSystemMetrics ( 0 ), h = GetSystemMetrics ( 1 );
	BITMAPINFO bmi = { 0 };
	PRGBQUAD rgbScreen = { 0 };
	bmi.bmiHeader.biSize = sizeof ( BITMAPINFO );
	bmi.bmiHeader.biBitCount = 32;
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biWidth = w;
	bmi.bmiHeader.biHeight = h;
	HBITMAP hbmTemp = CreateDIBSection ( hdcScreen, &bmi, 0, (void**)&rgbScreen, 0, 0 );
	SelectObject ( hdcMem, hbmTemp );
	while ( true ) {
		hdcScreen = GetDC ( nullptr );
		BitBlt ( hdcMem, 0, 0, w, h, hdcScreen, 0, 0, SRCERASE );
		for (int i = 0; i < w * h; i++) {
			int x = i % w, y = i / w;
			rgbScreen[i].rgb += x + y;
		}
		BitBlt ( hdcScreen, 0, 0, w, h, hdcMem, 0, 0, SRCERASE );
		ReleaseDC ( NULL, hdcScreen ); DeleteDC ( hdcScreen );
	}
}

DWORD WINAPI shader3 ( LPVOID lpParam ) {
	HDC hdcScreen = GetDC ( nullptr ), hdcMem = CreateCompatibleDC ( hdcScreen );
	INT w = GetSystemMetrics ( 0 ), h = GetSystemMetrics ( 1 );
	BITMAPINFO bmi = { 0 };
	PRGBQUAD rgbScreen = { 0 };
	bmi.bmiHeader.biSize = sizeof ( BITMAPINFO );
	bmi.bmiHeader.biBitCount = 32;
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biWidth = w;
	bmi.bmiHeader.biHeight = h;
	HBITMAP hbmTemp = CreateDIBSection ( hdcScreen, &bmi, 0, (void**)&rgbScreen, 0, 0 );
	SelectObject ( hdcMem, hbmTemp );
	while ( true ) {
		hdcScreen = GetDC ( nullptr );
		BitBlt ( hdcMem, 0, 0, w, h, hdcScreen, 0, 0, SRCERASE );
		for (int i = 0; i < w * h; i++) {
			rgbScreen[i].rgb = rand ( );
		}
		BitBlt ( hdcScreen, 0, 0, w, h, hdcMem, 0, 0, SRCERASE );
		ReleaseDC ( nullptr, hdcScreen ); DeleteDC ( hdcScreen );
	}
}

DWORD WINAPI shader4 ( LPVOID lpParam ) {
	int time = GetTickCount64 ( );
	int w = GetSystemMetrics ( 0 ), h = GetSystemMetrics ( 1 );
	RGBQUAD* data = (RGBQUAD*)VirtualAlloc ( nullptr, (w * h + w) * sizeof ( RGBQUAD ), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE );
	for (int i = 0;; i++, i %= 3) {
		HDC desk = GetDC ( nullptr );
		HDC hdcdc = CreateCompatibleDC ( desk );
		HBITMAP hbm = CreateBitmap ( w, h, 1, 32, data );
		SelectObject ( hdcdc, hbm );
		BitBlt ( hdcdc, 0, 0, w, h, desk, 0, 0, SRCERASE );
		GetBitmapBits ( hbm, 4 * h * w, data );
		int v = 0;
		BYTE byte = 0;
		if ((GetTickCount64 ( ) - time) > 10)
			byte = rand ( ) % 0xff;
		for (int i = 0; w * h > i; ++i) {
			if (!(i % h) && !(rand ( ) % 110))
				v = rand ( ) % 24;
			*((BYTE*)data + 4 * i + v) -= 5;
		}
		SetBitmapBits ( hbm, w * h * 4, data );
		BitBlt ( desk, 0, 0, w, h, hdcdc, 0, 0, SRCERASE );
		DeleteObject ( hbm );
		DeleteObject ( hdcdc );
		DeleteObject ( desk );
	}
}

VOID WINAPI sound2 ( ) {
	HWAVEOUT hWaveOut = nullptr;
	WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
	waveOutOpen ( &hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL );
	static char buffer[8000 * 30] = { 0 };
	for (DWORD t = 0; t < sizeof ( buffer ); ++t)
		buffer[t] = static_cast<char> ( t >> 6 | t << 1 ) + ( 6 );

	WAVEHDR header = { buffer, sizeof ( buffer ), 0, 0, 0, 0, 0, 0 };
	waveOutPrepareHeader ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutWrite ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutUnprepareHeader ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutClose ( hWaveOut );
}

VOID WINAPI sound3 ( ) {
	HWAVEOUT hWaveOut = nullptr;
	WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 16000, 16000, 1, 8, 0 };
	waveOutOpen ( &hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL );
	static char buffer[16000 * 30] = { 0 };
	for (DWORD t = 0; t < sizeof ( buffer ); ++t)
		buffer[t] = static_cast<char> ( ( t >> 6 | t << 1) + ( t >> 5 | t << 3 | t >> 3) | t >> 2 | t << 1 );

	WAVEHDR header = { buffer, sizeof ( buffer ), 0, 0, 0, 0, 0, 0 };
	waveOutPrepareHeader ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutWrite ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutUnprepareHeader ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutClose ( hWaveOut );
}

VOID WINAPI sound4 ( ) {
	HWAVEOUT hWaveOut = nullptr;
	WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 16000, 16000, 1, 8, 0 };
	waveOutOpen ( &hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL );
	static char buffer[16000 * 30] = { 0 };
	for (DWORD t = 0; t < sizeof ( buffer ); ++t)
		buffer[t] = static_cast<char> ( t * ( t >> 2 | t >> 9 | t | t >> 18 ) );

	WAVEHDR header = { buffer, sizeof ( buffer ), 0, 0, 0, 0, 0, 0 };
	waveOutPrepareHeader ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutWrite ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutUnprepareHeader ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutClose ( hWaveOut );
}

VOID WINAPI sound5 ( ) {
	HWAVEOUT hWaveOut = nullptr;
	WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
	waveOutOpen ( &hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL );
	static char buffer[8000 * 30] = { 0 };
	for (DWORD t = 0; t < sizeof ( buffer ); ++t)
		buffer[t] = static_cast<char> ( t * t / ( 1 + ( t >> 9 & t >> 8 ) ) & 128 );

	WAVEHDR header = { buffer, sizeof ( buffer ), 0, 0, 0, 0, 0, 0 };
	waveOutPrepareHeader ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutWrite ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutUnprepareHeader ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutClose ( hWaveOut );
}

VOID WINAPI sound6 ( ) {
	HWAVEOUT hWaveOut = nullptr;
	WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
	waveOutOpen ( &hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL );
	static char buffer[8000 * 30] = { 0 };
	for (DWORD t = 0; t < sizeof ( buffer ); ++t)
		buffer[t] = static_cast<char> ( t * ( 4 | 7 & t >> 13 ) >> ( ~t >> 11 & 1 ) & 128 ) + ( t * ( t >> 11 & t >> 13 ) * ( ~t >> 9 & 3 ) & 64 );

	WAVEHDR header = { buffer, sizeof ( buffer ), 0, 0, 0, 0, 0, 0 };
	waveOutPrepareHeader ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutWrite ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutUnprepareHeader ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutClose ( hWaveOut );
}

VOID WINAPI sound7 ( ) {
	HWAVEOUT hWaveOut = nullptr;
	WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
	waveOutOpen ( &hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL );
	static char buffer[8000 * 30] = { 0 };
	for (DWORD t = 0; t < sizeof ( buffer ); ++t)
		buffer[t] = static_cast<char> ( t * ( ( t & 4096 ? t % 65536 < 59392 ? 7 : t & 7 : 16 ) ^ ( 1 & t >> 14 ) ) >> ( 3 & -t >> ( t & 2048 ? 2 : 10 ) ) );

	WAVEHDR header = { buffer, sizeof ( buffer ), 0, 0, 0, 0, 0, 0 };
	waveOutPrepareHeader ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutWrite ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutUnprepareHeader ( hWaveOut, &header, sizeof ( WAVEHDR ) );
	waveOutClose ( hWaveOut );
}

int main ( ) {

	if (MessageBoxA ( nullptr, "Enodwide.exe this is a Gdi run?", "Enodwide.exe", MB_YESNO | MB_ICONWARNING ) == IDNO)
	{
		ExitProcess ( 0 );
	}
	else
	{
		if (MessageBoxA ( nullptr, "Final chance! to close it", "Final Warning - Enodwide.exe", MB_YESNO | MB_ICONWARNING ) == IDNO)
		{
			ExitProcess ( 0 );
		}
		else
		{

			Sleep ( 1000 );

			HANDLE thread1 = CreateThread ( nullptr, 0, Payload1, nullptr, 0, nullptr );
			PlaySoundA ( "sound1.wav", nullptr, SND_FILENAME | SND_ASYNC );
			Sleep ( 30000 );
			TerminateThread ( thread1, 0 );
			CloseHandle ( thread1 );
			RedrawWindow ( nullptr, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW );
			Sleep ( 100 );
			HANDLE thread2 = CreateThread ( nullptr, 0, Payload2, nullptr, 0, nullptr );
			sound2 ( );
			Sleep ( 30000 );
			TerminateThread ( thread2, 0 );
			CloseHandle ( thread2 );
			RedrawWindow ( nullptr, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW );
			Sleep ( 100 );
			HANDLE thread3 = CreateThread ( nullptr, 0, shader1, nullptr, 0, nullptr );
			sound3 ( );
			Sleep ( 30000 );
			TerminateThread ( thread3, 0 );
			CloseHandle ( thread3 );
			RedrawWindow ( nullptr, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW );
			Sleep ( 100 );
			HANDLE thread4 = CreateThread ( nullptr, 0, sines, nullptr, 0, nullptr );
			sound4 ( );
			Sleep ( 30000 );
			TerminateThread ( thread4, 0 );
			CloseHandle ( thread4 );
			RedrawWindow ( nullptr, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW );
			Sleep ( 100 );
			HANDLE thread5 = CreateThread ( nullptr, 0, shader2, nullptr, 0, nullptr );
			sound5 ( );
			Sleep ( 30000 );
			TerminateThread ( thread5, 0 );
			CloseHandle ( thread5 );
			RedrawWindow ( nullptr, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW );
			Sleep ( 100 );
			HANDLE thread6 = CreateThread ( nullptr, 0, shader3, nullptr, 0, nullptr );
			sound6 ( );
			Sleep ( 30000 );
			TerminateThread ( thread6, 0 );
			CloseHandle ( thread6 );
			RedrawWindow ( nullptr, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW );
			Sleep ( 100 );
			HANDLE thread7 = CreateThread ( nullptr, 0, shader4, nullptr, 0, nullptr );
			sound7 ( );
			Sleep ( 30000 );
			TerminateThread ( thread7, 0 );
			CloseHandle ( thread7 );
			RedrawWindow ( nullptr, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW );
			Sleep ( 100 );

		}
	}
}