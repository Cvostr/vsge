#include "Application.hpp"
#include <algorithm>
#include <Core/Time.hpp>
#include <Graphics/Renderer.hpp>
#include <iostream>

using namespace VSGE;

Application* Application::_this = nullptr;

extern Application* VSGEMain(int argc, char* argv[]);

Application::Application(ApplicationCreateInfo descr) :
	_running(false),
	_window(new Window()),
	_renderer(nullptr),
	_description(descr)
{
	_this = this;
}

const ApplicationCreateInfo& Application::GetDescription() const
{ 
	return _description; 
}

const GraphicsApi Application::GetGraphicsApi() const {
	return _description.graphicsApi;
}

Application::~Application() {
	SAFE_RELEASE(_window)
}

void Application::OnUpdate() 
{
	TimePerf::Get()->Tick();

	{
		std::lock_guard<std::mutex> lock(_queuedEventsMutex);
		while (!_queuedEvents.empty())
		{
			IEvent* event_ptr = _queuedEvents.front();
			_queuedEvents.pop();

			OnEvent(*(event_ptr));
			delete event_ptr;
		}
	}

	for (auto Layer : _layers) {
		Layer->OnUpdate();
	}
}

void Application::OnEvent(const IEvent& event) {
	for (auto layer : _layers) {
		if (_running) {
			layer->OnEvent(event);
		}
	}
}

void Application::QueueEvent(const IEvent* event) 
{
	std::lock_guard<std::mutex> lock(_queuedEventsMutex);
	_queuedEvents.push((IEvent*)event);
}

void Application::Run() {
	_running = true;

	while (_running) {
		this->_window->PollEvents();
		OnUpdate();
	}
}

void Application::Stop() { 
	_running = false;
	_window->DestroyWindow();
	RemoveAllLayers();
}

void Application::AddLayer(IApplicationLayer* layer) {
	//Check, if this layer already registered
	for (auto _layer : _layers) {
		if (_layer == layer)
			return;
	}

	_layers.push_back(layer);
	layer->OnAttach();
}

void Application::RemoveLayer(IApplicationLayer* layer) {
	layer->OnDetach();
	tApplicationLayerList::iterator it = std::remove(_layers.begin(), _layers.end(), layer);
	_layers.erase(it, _layers.end());
	delete layer;
}

void Application::RemoveAllLayers() {
	while (_layers.size() > 0)
		RemoveLayer(_layers[0]);
}

void Application::SetRenderer(IRenderer* renderer) {
	_renderer = renderer;
}

IRenderer* Application::GetRenderer() {
	return _renderer;
}

int main(int argc, char* argv[]) {

	Application* app = nullptr;

	try {
		app = VSGEMain(argc, argv);
	}
	catch (const std::exception& ex) {
		std::cerr << "Error initializing VSGE Application: " << ex.what();
		return 1;
	}

	app->Run();

	return 0;
}