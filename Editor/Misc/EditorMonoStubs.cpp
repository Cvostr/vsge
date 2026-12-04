#include "EditorMonoStubs.hpp"
#include <MonoScripting/MonoScriptingLayer.hpp>
#include <Core/Logger.hpp>

using namespace VSGEditor;
using namespace VSGE;

static void Quit() {
	Logger::Log(LogType::LOG_TYPE_INFO) << "Application.Quit does not take any effect in Editor!\n";
}

void VSGEditor::EditorStubAllCalls()
{
	MonoScriptingLayer::AddInternalCall("Application::Quit()", Quit);
}