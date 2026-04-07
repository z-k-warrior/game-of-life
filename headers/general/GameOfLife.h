#ifndef GAME_OF_LIFE_H
#define GAME_OF_LIFE_H

#include <vector>
#include <random>

class GameOfLife 
{
private:
    int m_width;
    int m_height;
    int m_generation;
    
    std::vector<std::vector<bool>> m_grid;
    std::vector<std::vector<bool>> m_nextGrid;
    
    int countNeighbors(int x, int y);
    
public:
    GameOfLife(int width, int height);
    ~GameOfLife();
    
    void update();
    void randomize();
    void clear();
    
    bool getCell(int x, int y) const { return m_grid[y][x]; }
    void setCell(int x, int y, bool alive);
    
    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }
    int getGeneration() const { return m_generation; }
    int getAliveCount() const;
};

#endif