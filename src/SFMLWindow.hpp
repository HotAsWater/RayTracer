#pragma once

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <mutex>
#include "observer/IObserver.hpp"

namespace RayTracer
{
	class SFML : public IObserver<sf::Image> {
	public:
		SFML() = default;
		SFML(int width, int height);

		void startDisplay(int w, int h);

		void onNotify(const sf::Image& image) override;

	private:
		sf::RenderWindow _window;
		sf::Texture _texture;
		sf::Sprite _sprite;
		std::mutex _mtx;
	};
}
