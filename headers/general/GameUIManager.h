#ifndef GAME_UI_MANAGER_H
#define GAME_UI_MANAGER_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>

#include <general/GameOfLife.h>

class GameUIManager 
{
private:
    GameOfLife* m_game;
    
    int m_targetSteps;
    int m_currentSteps;
    bool m_simulationRunning;
    
public:
    GameUIManager(GameOfLife* game);
    ~GameUIManager();
    
    void initialize(GLFWwindow* window);
    void cleanup();
    void render();
    void updateSimulation(float deltaTime);
    
    bool isSimulationRunning() const { return m_simulationRunning; }
};

#endif