#include "Window.hpp"
#include <Core/Logger.hpp>
#include "Application.hpp"
#include <System/PlatformSpecific.hpp>
#include <SDL2/SDL_syswm.h>

#undef CreateWindow

using namespace VSGE;

Window* Window::_this = nullptr;

void VSGE::Window::SetWindowSize(int32 width, int32 height) {
	if (width < 1 && height < 1) 
		return;

	mWindowWidth = width;
	mWindowHeight = height;

	if (mWindow)
		SDL_SetWindowSize(this->mWindow, width, height);
}

void VSGE::Window::SetPosition(int32 posX, int32 posY) {
	if (mWindow)
		SDL_SetWindowPosition(this->mWindow, posX, posY);

	mWindowPosX = posX;
	mWindowPosY = posY;
}

void VSGE::Window::SetWindowTitle(const std::string& title) {
	if (mWindow)
		SDL_SetWindowTitle(mWindow, title.c_str());
}

void VSGE::Window::SetWindowMode(WindowMode mode) {
	if (mWindow == nullptr)
        return;

    switch (mode) {
        case WindowMode::Windowed:
            SDL_SetWindowFullscreen(mWindow, SDL_FALSE);
            SDL_SetWindowBordered(mWindow, SDL_TRUE);
            // Restore saved size
            SDL_SetWindowSize(this->mWindow, mWindowWidth, mWindowHeight);
            break;
        case WindowMode::Fullscreen:
            SDL_SetWindowFullscreen(mWindow, SDL_TRUE);
            SDL_SetWindowBordered(mWindow, SDL_TRUE);
            break;
        case WindowMode::Borderless:
            SDL_SetWindowFullscreen(mWindow, SDL_FALSE);
            SDL_SetWindowBordered(mWindow, SDL_FALSE);
            // Restore saved size
            SDL_SetWindowSize(this->mWindow, mWindowWidth, mWindowHeight);
            // Window in center of screen
            mWindowPosX = SDL_WINDOWPOS_CENTERED;
            mWindowPosY = SDL_WINDOWPOS_CENTERED;
            SDL_SetWindowPosition(this->mWindow, mWindowPosX, mWindowPosY);
            break;
    }
}

void VSGE::Window::SetCursorMode(CursorMode mode) {
    if (mWindow) 
    {
        // Reset cursor mode in SDL
        SDL_SetRelativeMouseMode(SDL_FALSE);
        SDL_SetWindowGrab(mWindow, SDL_FALSE);

        switch (mode)
        {
            case CursorMode::Locked:
                // Automatically hides cursor
                SDL_SetRelativeMouseMode(SDL_TRUE);
                break;
            case CursorMode::Confined:
                // TODO: show or hide cursor?
                SDL_SetWindowGrab(mWindow, SDL_TRUE);
                break;
        }
    }
}

void VSGE::Window::SetResizable(bool resizable) {
	if(mWindow)
		SDL_SetWindowResizable(mWindow, SDL_bool(resizable));
}

int32 VSGE::Window::GetWindowWidth() { 
    return mWindowWidth; 
}

int32 VSGE::Window::GetWindowHeight() {
    return mWindowHeight; 
}

int32 VSGE::Window::GetWindowPositionX() {
    return mWindowPosX; 
}

int32 VSGE::Window::GetWindowPositionY() {
    return mWindowPosY; 
}

bool VSGE::Window::CreateWindow(int32 width, int32 height, const std::string& title) {
    mWindowWidth = width;
    mWindowHeight = height;

    WIN32_DisableHIDPIWindowScale();

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) //Trying to init SDL
    {
        Logger::Log(LogType::LOG_TYPE_ERROR) << "SDL2 Initialization failed! Reason: " << SDL_GetError() << "\n";
        return false;
    }

    SDL_version compiled{};
    SDL_version linked{};

    SDL_VERSION(&compiled);
    SDL_GetVersion(&linked);

    Logger::Log(LogType::LOG_TYPE_DEBUG) << "SDL2 Initialized. Version: Headers: "
        << (compiled.major) << "."
        << (compiled.minor) << "."
        << (compiled.patch) << ", Code: "
        << (linked.major) << "."
        << (linked.minor) << "."
        << (linked.patch) << "\n";

    Application* app = Application::Get();
    ApplicationCreateInfo desc = app->GetDescription();
    if (!desc.headless) {
        SDL_DisplayMode current;
        SDL_GetCurrentDisplayMode(0, &current);
        Logger::Log() << "Opening SDL2 window\n";

        uint32 winMode = 0;
        if (desc.graphicsApi == GRAPHICS_API_VULKAN)
            winMode = SDL_WINDOW_VULKAN;
        
        mWindow = SDL_CreateWindow(title.c_str(), mWindowPosX, mWindowPosY, width, height, winMode); //Create window
        if (mWindow == nullptr)
        {
            Logger::Log(LogType::LOG_TYPE_ERROR) << "Error opening window " << SDL_GetError() << "\n";
            return false;
    }
}

    return true;
}

KeyCode GetKeyCode(int sdl_code) {
    switch (sdl_code) {
    case SDLK_LCTRL:
        return KEY_CODE_LCTRL;
    case SDLK_RCTRL:
        return KEY_CODE_RCTRL;
    case SDLK_TAB:
        return KEY_CODE_TAB;
    case SDLK_LSHIFT:
        return KEY_CODE_LSHIFT;
    case SDLK_LALT:
        return KEY_CODE_LALT;
    case SDLK_RALT:
        return KEY_CODE_RALT;
    case SDLK_BACKSPACE:
        return KEY_CODE_BACKSPACE;
    case SDLK_SPACE:
        return KEY_CODE_SPACE;
    case SDLK_ESCAPE:
        return KEY_CODE_ESCAPE;

    case SDLK_UP:
        return KEY_CODE_UP;
    case SDLK_DOWN:
        return KEY_CODE_DOWN;
    case SDLK_LEFT:
        return KEY_CODE_LEFT;
    case SDLK_RIGHT:
        return KEY_CODE_RIGHT;
    case SDLK_DELETE:
        return KEY_CODE_DELETE;

    case SDLK_F1:
        return KEY_CODE_F1;
    case SDLK_F2:
        return KEY_CODE_F2;
    case SDLK_F3:
        return KEY_CODE_F3;
    case SDLK_F4:
        return KEY_CODE_F4;
    case SDLK_F5:
        return KEY_CODE_F5;
    case SDLK_F6:
        return KEY_CODE_F6;
    case SDLK_F7:
        return KEY_CODE_F7;
    case SDLK_F8:
        return KEY_CODE_F8;
    case SDLK_F9:
        return KEY_CODE_F9;
    case SDLK_F10:
        return KEY_CODE_F10;
    case SDLK_F11:
        return KEY_CODE_F11;
    case SDLK_F12:
        return KEY_CODE_F12;
    }
    return (KeyCode)sdl_code;
}

void VSGE::Window::ProcessWindowEvent(const SDL_WindowEvent& event) 
{
    Application* app = Application::Get();

    switch (event.event)
    {
        case SDL_WINDOWEVENT_RESIZED: {
            EventWindowResized event_win_resized(
                event.data1,
                event.data2,
                mWindowWidth,
                mWindowHeight
            );

            mWindowWidth = event.data1;
            mWindowHeight = event.data2;

            app->OnEvent(event_win_resized);
            break;
        }
        case SDL_WINDOWEVENT_MINIMIZED: {
            EventWindowMinimized event_win_minimized;
            app->OnEvent(event_win_minimized);
            break;
        }
        case SDL_WINDOWEVENT_MAXIMIZED: {
            EventWindowMaximized event_win_maximized;
            app->OnEvent(event_win_maximized);
            break;
        }
        case SDL_WINDOWEVENT_RESTORED: {
            EventWindowRestored event_win_restored;
            app->OnEvent(event_win_restored);
            break;
        }
    }
}

void VSGE::Window::PollEvents() {
    if (!mWindow)
        return;
    Application* app = Application::Get();

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (mGenerateLibEvent)
        {
            LibraryWindowEvent libevent;
            libevent.ptr = &event;
            app->OnEvent(libevent);
        }

        switch (event.type)
        {
            case SDL_MOUSEMOTION: {
                EventMouseMotion mouseMotionEvent(event.motion.x,
                    event.motion.y,
                    event.motion.xrel,
                    event.motion.yrel);
                app->OnEvent(mouseMotionEvent);
                break;
            }
            case SDL_MOUSEBUTTONDOWN: {
                EventMouseButtonDown mouseBtnDownEvent(event.button.button);
                app->OnEvent(mouseBtnDownEvent);
                break;
            }
            case SDL_MOUSEBUTTONUP: {
                EventMouseButtonUp mouseBtnUpEvent(event.button.button);
                app->OnEvent(mouseBtnUpEvent);
                break;
            }
            case SDL_MOUSEWHEEL: {
                EventMouseScrolled mouseScrolledEvent(event.wheel.x, event.wheel.y);
                app->OnEvent(mouseScrolledEvent);
                break;
            }
            case SDL_KEYDOWN: {
                EventKeyButtonDown keyboardBtnDownEvent(GetKeyCode(event.key.keysym.sym));
                app->OnEvent(keyboardBtnDownEvent);
                break;
            }
            case SDL_KEYUP: {
                EventKeyButtonUp keyboardBtnUpEvent(GetKeyCode(event.key.keysym.sym));
                app->OnEvent(keyboardBtnUpEvent);
                break;
            }
            case SDL_WINDOWEVENT: {
                ProcessWindowEvent(event.window);
                break;
            }
            case SDL_QUIT: {
                EventWindowClose eventWinClose;
                app->OnEvent(eventWinClose);
                break;
            }
        }
    }
}

void VSGE::Window::DestroyWindow() {
	if (mWindow) {
		SDL_DestroyWindow(mWindow);
		mWindow = nullptr;
	}
}

Display VSGE::Window::GetDisplay()
{
    int displayId = SDL_GetWindowDisplayIndex(mWindow);
    return Display::GetById(displayId);
}

void* VSGE::Window::GetHWND() {
	void* result = nullptr;
#ifdef _WIN32
    SDL_SysWMinfo wmInfo;
    SDL_VERSION(&wmInfo.version);
    SDL_GetWindowWMInfo(this->mWindow, &wmInfo);
	result = wmInfo.info.win.window;
#endif
    return result;
}

void VSGE::Window::SetGenerateLibEvent(bool generate)
{
    mGenerateLibEvent = generate;
}

SDL_Window* VSGE::Window::GetSdlWinPtr() 
{
    return mWindow; 
}