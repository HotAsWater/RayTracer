#pragma once

#include <mutex>
#include <SFML/Graphics.hpp>
#include <memory>
#include "observer/IObserver.hpp"

namespace RayTracer
{
    class WindowAtt
    {
    public:
        WindowAtt();

        void createImage(int width, int height);
        bool updateImage(int x, int y, const sf::Color& color);
        void notifyObserver();

        void setObserver(std::shared_ptr<RayTracer::IObserver<sf::Image>> observer);

    private:
        mutable std::mutex _mtx;
        sf::Image _image;
        std::shared_ptr<RayTracer::IObserver<sf::Image>> _observer;
    };
}
