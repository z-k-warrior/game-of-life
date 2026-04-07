#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <general/GameOfLife.h>
#include <general/GameRenderer.h>
#include <general/GameUIManager.h>

GLFWwindow* createWindow();
void initOpenGL();

int main()
{
    GLFWwindow* window = createWindow();
    initOpenGL();
    
    GameOfLife game(30, 30);
    GameRenderer renderer(&game);
    GameUIManager ui(&game);
    
    renderer.setCellSize(20.0f);
    renderer.setWindowSize(1024, 768);
    ui.initialize(window);
    
    game.randomize();
    
    std::cout << "=== Conway's Game of Life ===" << std::endl;
    std::cout << "Grid: 30x30" << std::endl;
    std::cout << "Controls: Start, Stop, Reset, Random" << std::endl;
    std::cout << "==============================" << std::endl << std::endl;
    
    float lastTime = 0.0f;
    float updateDelay = 0.5f;
    
    while (!glfwWindowShouldClose(window)) 
    {
        float currentTime = glfwGetTime();
        
        if (currentTime - lastTime >= updateDelay) 
        {
            ui.updateSimulation(updateDelay);
            lastTime = currentTime;
        }
        
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        renderer.render();
        ui.render();
        
        glfwSwapBuffers(window);
        glfwPollEvents();
        
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) 
        {
            glfwSetWindowShouldClose(window, true);
        }
    }
    
    ui.cleanup();
    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}

GLFWwindow* createWindow()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    GLFWwindow* window = glfwCreateWindow(1024, 768, "Conway's Game of Life", NULL, NULL);
    
    if (!window) 
    {
        std::cerr << "Failed to create window" << std::endl;
        glfwTerminate();
        exit(1);
    }
    
    glfwMakeContextCurrent(window);
    return window;
}

void initOpenGL()
{
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) 
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        exit(1);
    }
    
    glViewport(0, 0, 1024, 768);
    
    std::cout << "PC's OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
}