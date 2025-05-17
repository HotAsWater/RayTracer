#include "WindowAtt.hpp"

namespace RayTracer
{
	WindowAtt::WindowAtt() : _observer(nullptr) {}

	void WindowAtt::createImage(int width, int height)
	{
		std::lock_guard<std::mutex> lock(_mtx);
		return _image.create(width, height);
	}

	bool WindowAtt::updateImage(int x, int y, const sf::Color& color)
	{
		std::lock_guard<std::mutex> lock(_mtx);
		if (x < 0 || y < 0 || x >= static_cast<int>(_image.getSize().x) || y >= static_cast<int>(_image.getSize().y))
			return false;

		_image.setPixel(x, y, color);
		return true;
	}

	void WindowAtt::notifyObserver()
	{
		std::lock_guard<std::mutex> lock(_mtx);
		if (_observer)
			_observer->onNotify(_image);
	}

	void WindowAtt::setObserver(std::shared_ptr<RayTracer::IObserver<sf::Image>> observer)
	{
		std::lock_guard<std::mutex> lock(_mtx);
		_observer = observer;
	}
}
