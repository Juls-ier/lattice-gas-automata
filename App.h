#pragma once

#include <SFML/Graphics.hpp>
#include "Core.h"
#include "Renderer.h"

class App
{
private:

    static const int CELL = 4;          // each cell -> 4x4 px
    static const int GRID_W = 200;      // 200 * 4 = 800 px
    static const int GRID_H = 200;


    sf::RenderWindow window;
    Mesh mesh;         
    Core core;
    Renderer renderer;

    bool paused = true;
    bool stepOnce = false;

    bool screenshotRequested = false;
    int  stepsPerFrame = 1;

    long long stepCount = 0;
    int  particlesAtStart = 0;


    void input_reader();
    void update();
    void render();
    void restart();
    void startTest(int n);
    
    void saveScreenshot();
    void computeDensities(double& left, double& right);
    void updateTitle();


public:
    
    App();
    void run();
};