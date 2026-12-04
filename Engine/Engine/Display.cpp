#include "Display.hpp"
#include <SDL2/SDL.h>

using namespace VSGE;

DisplayMode::DisplayMode(int width, int height, double rate) :
    _width(width),
    _height(height),
    _refreshRate(rate)
{

}

int DisplayMode::GetWidth() const
{
    return _width;
}

int DisplayMode::GetHeight() const
{
    return _height;
}

double DisplayMode::GetRefreshRate() const
{
    return _refreshRate;
}

Display::Display(DisplayId id, const std::string& name, int offsetX, int offsetY, int width, int height):
    _id(id),
    _name(name),
    _offsetX(offsetX),
    _offsetY(offsetY),
    _width(width),
    _height(height)
{

}

DisplayId Display::GetId() const
{
    return _id;
}

const std::string& Display::GetName() const
{
    return _name;
}

int Display::GetOffsetX() const
{
    return _offsetX;
}

int Display::GetOffsetY() const
{
    return _offsetY;
}

int Display::GetWidth() const
{
    return _width;
}

int Display::GetHeight() const
{
    return _height;
}

std::vector<DisplayMode> Display::GetModes()
{
    int modeCount = SDL_GetNumDisplayModes(_id);

    std::vector<DisplayMode> res;

    for (int i = 0; i < modeCount; ++i)
    {
        SDL_DisplayMode mode;
        if (SDL_GetDisplayMode(_id, i, &mode) == 0)
        {
            res.push_back(DisplayMode(mode.w, mode.h, mode.refresh_rate));
        }
    }

    return res;
}

DisplayMode Display::GetCurrentMode()
{
    SDL_DisplayMode mode;
    SDL_GetCurrentDisplayMode(_id, &mode);
    return DisplayMode(mode.w, mode.h, mode.refresh_rate);
}

Display Display::GetById(DisplayId id)
{
    const char* name = SDL_GetDisplayName(id);
    std::string sName = name ? name : "Unknown Display";

    SDL_Rect bounds;
    SDL_GetDisplayBounds(id, &bounds);

    return Display(id, sName, bounds.x, bounds.y, bounds.w, bounds.h);
}

std::vector<Display> Display::GetAll()
{
	int count = SDL_GetNumVideoDisplays();
	std::vector<Display> res;

    for (int i = 0; i < count; i++) 
    {
        res.push_back(GetById(i));
    }

    return res;
}