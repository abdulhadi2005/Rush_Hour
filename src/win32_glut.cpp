#ifdef _WIN32

#include "win32_glut.h"
#include <vector>
#include <cstring>

namespace {
    HWND g_hwnd = NULL;
    HDC g_hdc = NULL;
    HGLRC g_hglrc = NULL;

    int g_winX = 50;
    int g_winY = 50;
    int g_winW = 800;
    int g_winH = 600;
    bool g_needsRedisplay = true;

    void (*g_displayFunc)(void) = NULL;
    void (*g_specialFunc)(int, int, int) = NULL;
    void (*g_keyboardFunc)(unsigned char, int, int) = NULL;
    void (*g_mouseFunc)(int, int, int, int) = NULL;
    void (*g_passiveMotionFunc)(int, int) = NULL;
    void (*g_motionFunc)(int, int) = NULL;

    struct TimerEntry {
        UINT_PTR id;
        void (*func)(int);
        int value;
    };
    std::vector<TimerEntry> g_timers;
    UINT_PTR g_nextTimerId = 1;

    GLuint g_fontBase24 = 0;
    GLuint g_fontBase18 = 0;
    GLuint g_fontBase12 = 0;

    void initFonts() {
        auto createFontList = [](int height, const char* face) -> GLuint {
            GLuint base = glGenLists(96);
            HFONT hFont = CreateFontA(
                -height, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                ANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH, face
            );
            HFONT oldFont = (HFONT)SelectObject(g_hdc, hFont);
            wglUseFontBitmapsA(g_hdc, 32, 96, base);
            SelectObject(g_hdc, oldFont);
            DeleteObject(hFont);
            return base;
        };
        g_fontBase24 = createFontList(18, "Arial");
        g_fontBase18 = createFontList(15, "Arial");
        g_fontBase12 = createFontList(12, "Arial");
    }

    LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        switch (msg) {
            case WM_CLOSE:
                PostQuitMessage(0);
                return 0;
            case WM_DESTROY:
                PostQuitMessage(0);
                return 0;
            case WM_PAINT: {
                PAINTSTRUCT ps;
                BeginPaint(hwnd, &ps);
                if (g_displayFunc) {
                    g_displayFunc();
                }
                EndPaint(hwnd, &ps);
                return 0;
            }
            case WM_SIZE: {
                int w = LOWORD(lParam);
                int h = HIWORD(lParam);
                if (w > 0 && h > 0) {
                    glViewport(0, 0, w, h);
                }
                return 0;
            }
            case WM_KEYDOWN: {
                if (g_specialFunc) {
                    int glutKey = -1;
                    switch (wParam) {
                        case VK_LEFT:  glutKey = GLUT_KEY_LEFT; break;
                        case VK_UP:    glutKey = GLUT_KEY_UP; break;
                        case VK_RIGHT: glutKey = GLUT_KEY_RIGHT; break;
                        case VK_DOWN:  glutKey = GLUT_KEY_DOWN; break;
                        default: break;
                    }
                    if (glutKey != -1) {
                        POINT pt;
                        GetCursorPos(&pt);
                        ScreenToClient(hwnd, &pt);
                        g_specialFunc(glutKey, pt.x, pt.y);
                    }
                }
                return 0;
            }
            case WM_CHAR: {
                if (g_keyboardFunc) {
                    POINT pt;
                    GetCursorPos(&pt);
                    ScreenToClient(hwnd, &pt);
                    g_keyboardFunc((unsigned char)wParam, pt.x, pt.y);
                }
                return 0;
            }
            case WM_LBUTTONDOWN:
            case WM_LBUTTONUP: {
                if (g_mouseFunc) {
                    int x = (short)LOWORD(lParam);
                    int y = (short)HIWORD(lParam);
                    int state = (msg == WM_LBUTTONDOWN) ? GLUT_DOWN : GLUT_UP;
                    g_mouseFunc(GLUT_LEFT_BUTTON, state, x, y);
                }
                return 0;
            }
            case WM_RBUTTONDOWN:
            case WM_RBUTTONUP: {
                if (g_mouseFunc) {
                    int x = (short)LOWORD(lParam);
                    int y = (short)HIWORD(lParam);
                    int state = (msg == WM_RBUTTONDOWN) ? GLUT_DOWN : GLUT_UP;
                    g_mouseFunc(GLUT_RIGHT_BUTTON, state, x, y);
                }
                return 0;
            }
            case WM_MOUSEMOVE: {
                int x = (short)LOWORD(lParam);
                int y = (short)HIWORD(lParam);
                if ((wParam & MK_LBUTTON) && g_motionFunc) {
                    g_motionFunc(x, y);
                } else if (g_passiveMotionFunc) {
                    g_passiveMotionFunc(x, y);
                }
                return 0;
            }
            case WM_TIMER: {
                UINT_PTR tid = (UINT_PTR)wParam;
                KillTimer(hwnd, tid);
                for (size_t i = 0; i < g_timers.size(); ++i) {
                    if (g_timers[i].id == tid) {
                        void (*fn)(int) = g_timers[i].func;
                        int val = g_timers[i].value;
                        g_timers.erase(g_timers.begin() + i);
                        if (fn) fn(val);
                        break;
                    }
                }
                return 0;
            }
        }
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
}

void glutInit(int*, char**) {}
void glutInitDisplayMode(unsigned int) {}

void glutInitWindowPosition(int x, int y) {
    g_winX = x;
    g_winY = y;
}

void glutInitWindowSize(int width, int height) {
    g_winW = width;
    g_winH = height;
}

int glutCreateWindow(const char* title) {
    HINSTANCE hInst = GetModuleHandleA(NULL);
    WNDCLASSA wc;
    std::memset(&wc, 0, sizeof(wc));
    wc.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = "RushHourGLWindow";
    RegisterClassA(&wc);

    RECT rect = { 0, 0, g_winW, g_winH };
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&rect, style, FALSE);

    g_hwnd = CreateWindowExA(
        0, "RushHourGLWindow", title, style,
        g_winX, g_winY,
        rect.right - rect.left, rect.bottom - rect.top,
        NULL, NULL, hInst, NULL
    );

    g_hdc = GetDC(g_hwnd);
    PIXELFORMATDESCRIPTOR pfd;
    std::memset(&pfd, 0, sizeof(pfd));
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 24;
    pfd.cDepthBits = 16;
    pfd.iLayerType = PFD_MAIN_PLANE;

    int pf = ChoosePixelFormat(g_hdc, &pfd);
    SetPixelFormat(g_hdc, pf, &pfd);

    g_hglrc = wglCreateContext(g_hdc);
    wglMakeCurrent(g_hdc, g_hglrc);

    initFonts();

    ShowWindow(g_hwnd, SW_SHOW);
    UpdateWindow(g_hwnd);
    return 1;
}

void glutDisplayFunc(void (*func)(void)) { g_displayFunc = func; }
void glutSpecialFunc(void (*func)(int, int, int)) { g_specialFunc = func; }
void glutKeyboardFunc(void (*func)(unsigned char, int, int)) { g_keyboardFunc = func; }
void glutMouseFunc(void (*func)(int, int, int, int)) { g_mouseFunc = func; }
void glutPassiveMotionFunc(void (*func)(int, int)) { g_passiveMotionFunc = func; }
void glutMotionFunc(void (*func)(int, int)) { g_motionFunc = func; }

void glutTimerFunc(unsigned int millis, void (*func)(int value), int value) {
    if (!g_hwnd) return;
    UINT_PTR tid = g_nextTimerId++;
    g_timers.push_back({ tid, func, value });
    SetTimer(g_hwnd, tid, millis, NULL);
}

void glutPostRedisplay(void) {
    g_needsRedisplay = true;
    if (g_hwnd) {
        InvalidateRect(g_hwnd, NULL, FALSE);
    }
}

void glutSwapBuffers(void) {
    if (g_hdc) {
        SwapBuffers(g_hdc);
    }
}

void glutMainLoop(void) {
    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
        if (g_needsRedisplay && g_displayFunc) {
            g_needsRedisplay = false;
            g_displayFunc();
        }
    }
}

void glutBitmapCharacter(void* font, int character) {
    if (character < 32 || character > 126) return;
    GLuint base = g_fontBase24;
    if (font == GLUT_BITMAP_HELVETICA_18) base = g_fontBase18;
    else if (font == GLUT_BITMAP_HELVETICA_12 || font == GLUT_BITMAP_HELVETICA_10 ||
             font == GLUT_BITMAP_8_BY_13 || font == GLUT_BITMAP_9_BY_15 ||
             font == GLUT_BITMAP_TIMES_ROMAN_10) base = g_fontBase12;

    if (base != 0) {
        glListBase(base - 32);
        unsigned char ch = (unsigned char)character;
        glCallLists(1, GL_UNSIGNED_BYTE, &ch);
    }
}

#endif /* _WIN32 */
