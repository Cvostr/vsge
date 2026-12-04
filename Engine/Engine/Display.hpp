#pragma once

#include <vector>
#include <Core/VarTypes/Base.hpp>

namespace VSGE {

	typedef uint64 DisplayId;

	class DisplayMode {
	private:
		int _width;
		int _height;
		double _refreshRate;
	public:
		DisplayMode(int width, int height, double rate);

		/// <summary>
		/// Get Display Width of this mode
		/// </summary>
		/// <returns></returns>
		int GetWidth() const;

		/// <summary>
		/// Get Display Height of this mode
		/// </summary>
		/// <returns></returns>
		int GetHeight() const;

		/// <summary>
		/// Get fractional refresh rate of this mode
		/// </summary>
		/// <returns></returns>
		double GetRefreshRate() const;
	};


	class Display {
	private:
		DisplayId _id;
		std::string _name;

		int _offsetX;
		int _offsetY;
		int _width;
		int _height;
	public:

		Display(DisplayId id, const std::string& name, int offsetX, int offsetY, int width, int height);

		/// <summary>
		/// Obtain internal ID of this display, given by presentational library
		/// </summary>
		/// <returns></returns>
		DisplayId GetId() const;

		/// <summary>
		/// Obtain product name of this display
		/// </summary>
		/// <returns></returns>
		const std::string& GetName() const;

		/// <summary>
		/// Get X offset of this display, Relative to primary display
		/// </summary>
		/// <returns></returns>
		int GetOffsetX() const;

		/// <summary>
		/// Get Y offset of this display, Relative to primary display
		/// </summary>
		/// <returns></returns>
		int GetOffsetY() const;

		/// <summary>
		/// Get width of this display
		/// </summary>
		/// <returns></returns>
		int GetWidth() const;

		/// <summary>
		/// Get height of this display
		/// </summary>
		/// <returns></returns>
		int GetHeight() const;

		/// <summary>
		/// Get all modes of this display
		/// </summary>
		/// <returns></returns>
		std::vector<DisplayMode> GetModes();

		DisplayMode GetCurrentMode();

		/// <summary>
		/// Get all connected displays
		/// </summary>
		/// <returns></returns>
		static std::vector<Display> GetAll();
		
		/// <summary>
		/// Obtain Display info by specified internal ID
		/// </summary>
		/// <param name="id">internal ID of this display, given by presentational library</param>
		/// <returns></returns>
		static Display GetById(DisplayId id);
	};
}