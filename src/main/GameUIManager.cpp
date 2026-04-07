#include <general/GameUIManager.h>  
#include <iostream>

GameUIManager::GameUIManager(GameOfLife* game)
    : m_game(game)
    , m_targetSteps(10)
    , m_currentSteps(0)
    , m_simulationRunning(false)
{
}

GameUIManager::~GameUIManager()
{
}

void GameUIManager::initialize(GLFWwindow* window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = NULL;
    
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();

    style.WindowRounding = 5.0f;
    style.FrameRounding = 3.0f;

    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.85f);
}

void GameUIManager::cleanup()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void GameUIManager::render()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    
    ImGui::SetNextWindowPos(ImVec2(15, 15), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(240, 210), ImGuiCond_FirstUseEver);
    ImGui::Begin("Game of Life", NULL, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
    
    ImGui::Text("Generation: %d", m_game->getGeneration());
    ImGui::Text("Alive cells: %d", m_game->getAliveCount());
    ImGui::Separator();
    
    ImGui::InputInt("Steps", &m_targetSteps);
    if (m_targetSteps < 1) m_targetSteps = 1;
    if (m_targetSteps > 100) m_targetSteps = 100;
    
    ImGui::Separator();
    
    if (!m_simulationRunning) 
    {
        // Absolute values sucks, but whatever...
        if (ImGui::Button("Start", ImVec2(65, 0))) 
        {
            m_simulationRunning = true;
            m_currentSteps = 0;
            std::cout << "[INFO] Simulation started for " << m_targetSteps << " steps" << std::endl;
        }

        ImGui::SameLine();
        if (ImGui::Button("Reset", ImVec2(65, 0))) 
        {
            m_game->clear();
            m_simulationRunning = false;
            m_currentSteps = 0;
            std::cout << "[INFO] Grid reset" << std::endl;
        }

        // Couldn't proportionally place "Random" button.
        // I'll leave it at (65,0) for now.
        ImGui::SameLine();
        if (ImGui::Button("Random", ImVec2(65, 0))) 
        {
            m_game->randomize();
            m_simulationRunning = false;
            m_currentSteps = 0;
            std::cout << "[INFO] Random configuration loaded" << std::endl;
        }
    } else 
    {
        if (ImGui::Button("Stop", ImVec2(224, 0))) 
        {
            m_simulationRunning = false;
            std::cout << "[INFO] Simulation stopped at generation " << m_game->getGeneration() << std::endl;
        }
    }
    
    ImGui::Separator();
    ImGui::Text("Progress: %d/%d", m_currentSteps, m_targetSteps);
    
    float progress = (float)m_currentSteps / (float)m_targetSteps;
    ImGui::ProgressBar(progress, ImVec2(224, 15));
    
    ImGui::End();
    
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void GameUIManager::updateSimulation(float deltaTime)
{
    if (m_simulationRunning && m_currentSteps < m_targetSteps) 
    {
        m_game->update();
        m_currentSteps++;
        
        if (m_currentSteps >= m_targetSteps) 
        {
            m_simulationRunning = false;
            std::cout << "[RESULT] Simulation completed after " << m_currentSteps << " steps " << std::endl;
            std::cout << "[RESULT] Final alive cells: " << m_game->getAliveCount() << std::endl;
        }
    }
}