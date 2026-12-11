#pragma once
#include <vector>
#include <iostream>
#include <cmath>
#include <chrono>
#include <random>


enum Dir { RIGHT = 0, UP = 1, LEFT = 2, DOWN = 3 };


class Mesh
{
public:
    int W, H;
	std::vector<int> in;																						 // right, left, up, down <- for each cell
	std::vector<int> out;																					 // 0 or 1 <- for each cell
	std::vector<int> wall;																						 // 1 -> wall , 0 -> empty

																															// Constructor; 4 integers per cell for in and out
    Mesh(int w, int h) : W(w), H(h), in(w* h * 4, 0), out(w* h * 4, 0), wall(w* h, 0) {}

																																	// Get the index of cell
    int idx(int x, int y) const { return y * W + x; }
    bool isWall(int x, int y) const;
	void setWall(int x, int y, bool value);

	int& In(int x, int y, int d) { return in[idx(x, y) * 4 + d]; }
	int& Out(int x, int y, int d) { return out[idx(x, y) * 4 + d]; }

	int particleCount(int x, int y);  
	void clearParticles();

};

class Core {

private:
	std::mt19937 rng;
public:
	Core();
	void buildChamber(Mesh& mesh);
	void fillRandom(Mesh& mesh, double p, int x0, int y0, int x1, int y1);
	void reset(Mesh& mesh);

	void collision(Mesh& mesh);       
	void streaming(Mesh& mesh);       
	void step(Mesh& mesh);            
	int  countParticles(Mesh& mesh);  
	void loadTest(Mesh& mesh, int n); 


};