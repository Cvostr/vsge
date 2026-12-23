#include "EditorMonoStubs.hpp"
#include <MonoScripting/MonoScriptingLayer.hpp>
#include <Core/Logger.hpp>
#include <Engine/Window.hpp>

using namespace VSGEditor;
using namespace VSGE;

static void Quit() {
	Logger::Log(LogType::LOG_TYPE_INFO) << "Application.Quit is called, but does not take any effect in Editor!\n";
}

static void SetFullscreenMode(WindowMode mode) {
	Logger::Log(LogType::LOG_TYPE_INFO) << "Screen.SetFullscreenMode(" << (int)mode << ") is called, but does not take any effect in Editor!\n";
}

static void SetScreenResolution(int32 width, int32 height) {
	Logger::Log(LogType::LOG_TYPE_INFO) << "Screen.SetResolution(" << width << ", " << height << ") is called, but does not take any effect in Editor!\n";
}

void VSGEditor::EditorStubAllCalls()
{
	MonoScriptingLayer::AddInternalCall("Application::Quit()", Quit);
	MonoScriptingLayer::AddInternalCall("Screen::SetFullscreenMode(FullscreenMode)", SetFullscreenMode);
	MonoScriptingLayer::AddInternalCall("Screen::SetResolution(int,int)", SetScreenResolution);
}