#include "SFMLWindow.hpp"

namespace RayTracer
{
    SFML::SFML(int width, int height): _window(sf::VideoMode(width, height), "RayTracer") {}

    void SFML::startDisplay(int w, int h)
    {
        _window.setSize((sf::Vector2u) {static_cast<unsigned int>(w), static_cast<unsigned int>(h)});
        sf::Image image;
        image.create(w, h, sf::Color::Red);
        sf::Texture texture;
        texture.loadFromImage(image);
        _sprite.setTexture(texture);

        while (_window.isOpen())
        {
            sf::Event event;
            while (_window.pollEvent(event))
            {
                if (event.type == sf::Event::Closed)
                    _window.close();
            }

            std::lock_guard<std::mutex> lock(_mtx);
            _window.clear();
            _window.draw(_sprite);
            _window.display();
        }
    }

    void SFML::onNotify(const sf::Image& image)
    {
        std::lock_guard<std::mutex> lock(_mtx);
        _texture.loadFromImage(image);
        _sprite.setTexture(_texture);
    }
}