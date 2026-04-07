#include <general/GameOfLife.h>
#include <iostream>

GameOfLife::GameOfLife(int width, int height)
    : m_width(width), m_height(height), m_generation(0)
{
    m_grid.resize(m_height, std::vector<bool>(m_width, false));
    m_nextGrid.resize(m_height, std::vector<bool>(m_width, false));
}

GameOfLife::~GameOfLife() {}

void GameOfLife::update()
{
    for (int y = 0; y < m_height; y++) {
        for (int x = 0; x < m_width; x++) {
            int neighbors = countNeighbors(x, y);
            
            if (m_grid[y][x]) {
                if (neighbors < 2 || neighbors > 3)
                    m_nextGrid[y][x] = false;
                else
                    m_nextGrid[y][x] = true;
            } else {
                if (neighbors == 3)
                    m_nextGrid[y][x] = true;
                else
                    m_nextGrid[y][x] = false;
            }
        }
    }
    
    m_grid = m_nextGrid;
    m_generation++;
}

int GameOfLife::countNeighbors(int x, int y)
{
    int count = 0;
    
    for (int dy = -1; dy <= 1; dy++) 
    {
        for (int dx = -1; dx <= 1; dx++) 
        {
            if (dx == 0 && dy == 0) continue;
            
            int nx = x + dx;
            int ny = y + dy;
            
            if (nx >= 0 && nx < m_width && ny >= 0 && ny < m_height) 
            {
                if (m_grid[ny][nx]) count++;
            }
        }
    }
    
    return count;
}

void GameOfLife::randomize()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 1);
    
    for (int y = 0; y < m_height; y++) 
    {
        for (int x = 0; x < m_width; x++) 
        {
            m_grid[y][x] = (dis(gen) == 1);
        }
    }

    m_generation = 0;
}

void GameOfLife::clear()
{
    for (int y = 0; y < m_height; y++) 
    {
        for (int x = 0; x < m_width; x++) 
        {
            m_grid[y][x] = false;
        }
    }
    
    m_generation = 0;
}

void GameOfLife::setCell(int x, int y, bool alive)
{
    if (x >= 0 && x < m_width && y >= 0 && y < m_height) 
    {
        m_grid[y][x] = alive;
    }
}

int GameOfLife::getAliveCount() const
{
    int count = 0;
    for (int y = 0; y < m_height; y++) 
    {
        for (int x = 0; x < m_width; x++) 
        {
            if (m_grid[y][x]) count++;
        }
    }

    return count;
}