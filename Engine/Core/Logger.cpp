#include "Logger.hpp"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#undef CreateWindow
#endif

#include <chrono>
#include <Engine/Application.hpp>

using namespace VSGE;
using namespace std;

#define INFO_PREFIX std::string("{INFO} ")
#define WARN_PREFIX string("{WARNING} ")
#define ERROR_PREFIX string("{ERROR} ")
#define DEBUG_PREFIX string("{DEBUG} ")


void SetConsoleColor(int color) {
#ifdef _WIN32
	HANDLE cout_handle = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(cout_handle, color | BACKGROUND_INTENSITY);
#endif
}

void PrintText(std::string text) {
	printf("%s", text.c_str());
}

void Logger::PrintPrefix(LogType type)
{
	switch (type) {
	case LogType::LOG_TYPE_INFO:
		PrintText(INFO_PREFIX);
		break;
	case LogType::LOG_TYPE_WARN:
		PrintText(WARN_PREFIX);
		break;
	case LogType::LOG_TYPE_ERROR:
		PrintText(ERROR_PREFIX);
		break;
	case LogType::LOG_TYPE_DEBUG:
		PrintText(DEBUG_PREFIX);
		break;
	}
}

void Logger::Log(const std::string& msg, LogType type) 
{
	PrintPrefix(type);

	PrintText(msg + "\n");
}

OpLogger Logger::Log(LogType type) 
{
	time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
	
	OpLogger mOpLogger;
	mOpLogger.NewEvent(type, now);

	PrintPrefix(type);

	return mOpLogger;
}

OpLogger::OpLogger() {
	_print_to_stdout = true;
}

OpLogger::~OpLogger() {
	if (!_pendingContent.empty())
		SendEvent();
}

void OpLogger::SendEvent() {
	MessageEvent _event(_pendingType, _pendingTime, _pendingContent);
	Application::Get()->OnEvent(std::move(_event));
	_pendingContent.clear();
}

void OpLogger::NewEvent(LogType pendingType, time_t pendingTime) {
	this->_pendingType = pendingType;
	this->_pendingTime = pendingTime;
	this->_pendingContent.clear();
}
void OpLogger::SetPrintToStdout(bool print) {
	_print_to_stdout = print;
}
OpLogger& OpLogger::operator<<(int var) {
	if(_print_to_stdout)
		printf("%i", var);
	_pendingContent += std::to_string(var);
	return *this;
}
OpLogger& OpLogger::operator<<(char var) {
	if (_print_to_stdout)
		printf("%c", var);
	_pendingContent += std::to_string(var);
	return *this;
}
OpLogger& OpLogger::operator<<(unsigned int var) {
	if (_print_to_stdout)
		printf("%u", var);
	_pendingContent += std::to_string(var);
	return *this;
}
OpLogger& OpLogger::operator<<(float var) {
	if (_print_to_stdout)
		printf("%f", var);
	_pendingContent += std::to_string(var);
	return *this;
}
OpLogger& OpLogger::operator<<(const char* var) {
	if (_print_to_stdout)
		printf("%s", var);
	_pendingContent += std::string(var);
	return *this;
}
OpLogger& OpLogger::operator<<(std::string var) {
	if (_print_to_stdout)
		printf("%s", var.c_str());
	_pendingContent += var;
	return *this;
}