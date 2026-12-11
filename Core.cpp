#include "Core.h"
#include <cmath>
#include <sstream>
#include <fstream>
#include <algorithm>

bool Mesh::isWall(int x, int y) const 
{
	if (x < 0 || y < 0 || x >= W || y >= H) // Out of bounds
    {
        return true;
    }
    return wall[idx(x, y)] == 1;
}

void Mesh::setWall(int x, int y, bool value)
{
    if (x < 0 || y < 0 || x >= W || y >= H) return;
    wall[idx(x, y)] = value ? 1 : 0;
}

int Mesh::particleCount(int x, int y)
{
    int n = 0;
    for (int d = 0; d < 4; ++d) n += In(x, y, d);
    return n;
}

void Mesh::clearParticles()
{
    std::fill(in.begin(), in.end(), 0);
    std::fill(out.begin(), out.end(), 0);
}





Core::Core() : rng(std::random_device{}()){}


void Core::buildChamber(Mesh& mesh)
{
    const int W = mesh.W;
    const int H = mesh.H;
    const int T = 2;

    std::fill(mesh.wall.begin(), mesh.wall.end(), 0);

    for (int t = 0; t < T; ++t)
    {
        for (int x = 0; x < W; ++x) { mesh.setWall(x, t, true); mesh.setWall(x, H - 1 - t, true); }
        for (int y = 0; y < H; ++y) { mesh.setWall(t, y, true); mesh.setWall(W - 1 - t, y, true); }
    }


    const int partX = W / 3;
    const int gapCenter = static_cast<int>(H * 0.44);
    const int gapHalf = 8;
    for (int y = 0; y < H; ++y)
    {
        if (std::abs(y - gapCenter) <= gapHalf) continue;   
        for (int t = 0; t < T; ++t)
            mesh.setWall(partX + t, y, true);
    }
}


void Core::fillRandom(Mesh& mesh, double p, int x0, int y0, int x1, int y1)
{
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    for (int y = y0; y < y1; ++y)
        for (int x = x0; x < x1; ++x)
        {
            if (mesh.isWall(x, y)) continue;
            for (int d = 0; d < 4; ++d)
                mesh.In(x, y, d) = (dist(rng) < p) ? 1 : 0;  
        }
}



void Core::reset(Mesh& mesh)
{
    mesh.clearParticles();
    buildChamber(mesh);
    fillRandom(mesh, 0.20, 0, 0, mesh.W / 3, mesh.H);
}

static const int DX[4] = { 1, 0, -1, 0 };
static const int DY[4] = { 0, -1, 0, 1 };

void Core::collision(Mesh& mesh)
{
    for (int y = 0; y < mesh.H; ++y)
        for (int x = 0; x < mesh.W; ++x)
        {
            if (mesh.isWall(x, y)) continue;

            int r = mesh.In(x, y, RIGHT);
            int u = mesh.In(x, y, UP);
            int l = mesh.In(x, y, LEFT);
            int d = mesh.In(x, y, DOWN);

            if (r == 1 && l == 1 && u == 0 && d == 0)        // (1,0,1,0) -> (0,1,0,1)
            {
                mesh.Out(x, y, RIGHT) = 0; 
                mesh.Out(x, y, UP) = 1;
                mesh.Out(x, y, LEFT) = 0;
                mesh.Out(x, y, DOWN) = 1;
            }
            else if (u == 1 && d == 1 && r == 0 && l == 0)   // (0,1,0,1) -> (1,0,1,0)
            {
                mesh.Out(x, y, RIGHT) = 1;
                mesh.Out(x, y, UP) = 0;
                mesh.Out(x, y, LEFT) = 1;
                mesh.Out(x, y, DOWN) = 0;
            }
            else                                           
            {
                mesh.Out(x, y, RIGHT) = r; 
                mesh.Out(x, y, UP) = u;
                mesh.Out(x, y, LEFT) = l; 
                mesh.Out(x, y, DOWN) = d;
            }
        }
}

void Core::streaming(Mesh& mesh)
{
    for (int y = 0; y < mesh.H; ++y)
        for (int x = 0; x < mesh.W; ++x)
        {
            if (mesh.isWall(x, y)) continue;

            for (int d = 0; d < 4; ++d)
            {
                
                int sx = x - DX[d];
                int sy = y - DY[d];

                if (mesh.isWall(sx, sy))
                    mesh.In(x, y, d) = mesh.Out(x, y, (d + 2) % 4);  
                else
                    mesh.In(x, y, d) = mesh.Out(sx, sy, d);          
            }
        }
}

void Core::step(Mesh& mesh)
{
    collision(mesh);
    streaming(mesh);
}

int Core::countParticles(Mesh& mesh)
{
    int n = 0;
    for (int i = 0; i < (int)mesh.in.size(); ++i) n += mesh.in[i];
    return n;
}

void Core::loadTest(Mesh& mesh, int n)
{
    mesh.clearParticles();
    buildChamber(mesh);

    const int cx = mesh.W / 6;   
    const int cy = mesh.H / 2;

    if (n == 1) {                                   
        mesh.In(cx - 10, cy, RIGHT) = 1;
    }
    if (n >= 2) {                                   
        mesh.In(cx - 10, cy, RIGHT) = 1;
        mesh.In(cx + 10, cy, LEFT) = 1;
    }
    if (n >= 3) mesh.In(cx, cy + 10, UP) = 1;     
    if (n >= 4) mesh.In(cx, cy - 10, DOWN) = 1;     
}