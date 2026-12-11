#include "App.h"
#include <algorithm>

App::App()
    : window(sf::VideoMode(GRID_W * CELL, GRID_H * CELL), "LGA"), mesh(GRID_W, GRID_H), core(), renderer(CELL)
{
    window.setFramerateLimit(60);
    core.reset(mesh);   
}

void App::restart()
{
    core.reset(mesh);
}

void App::startTest(int n)
{
    core.loadTest(mesh, n);
    paused = true;          
    stepsPerFrame = 1;
}

void App::run()
{
    while (window.isOpen())
    {
        input_reader();
        update();
        render();
    }
}

void App::input_reader()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            window.close();

        if (event.type != sf::Event::KeyPressed) continue;

        switch (event.key.code)
        {
        case sf::Keyboard::Escape: window.close(); break;
        case sf::Keyboard::R:      restart(); paused = false; break;
        case sf::Keyboard::Space:  paused = !paused; break;
        case sf::Keyboard::N:
        case sf::Keyboard::Right:  stepOnce = true; break;
        case sf::Keyboard::Up:     stepsPerFrame = std::min(stepsPerFrame * 2, 64); break;
        case sf::Keyboard::Down:   stepsPerFrame = std::max(stepsPerFrame / 2, 1); break;

        case sf::Keyboard::Num1: case sf::Keyboard::Numpad1: startTest(1); break;
        case sf::Keyboard::Num2: case sf::Keyboard::Numpad2: startTest(2); break;
        case sf::Keyboard::Num3: case sf::Keyboard::Numpad3: startTest(3); break;
        case sf::Keyboard::Num4: case sf::Keyboard::Numpad4: startTest(4); break;
        default: break;
        }
    }
}

void App::update()
{
    if (!paused)
    {
        for (int i = 0; i < stepsPerFrame; ++i)
            core.step(mesh);
    }
    else if (stepOnce)
    {
        core.step(mesh);
    }
    stepOnce = false;
}

void App::render()
{
    window.clear(sf::Color(18, 20, 30));
    renderer.draw(window, mesh);
    window.display();
}
