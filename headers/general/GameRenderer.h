#ifndef GAME_RENDERER_H
#define GAME_RENDERER_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <general/GameOfLife.h>

class GameRenderer 
{
private:
    GameOfLife* m_game;
    float m_cellSize;
    
    GLuint m_vao;
    GLuint m_vbo;
    GLuint m_shaderProgram;
    GLuint m_uniformProjection;
    
    int m_windowWidth;
    int m_windowHeight;
    
    void setupBuffers();
    void compileShaders();

    void checkShaderCompile(GLuint shader, const std::string& type);
    void checkProgramLink(GLuint program);
    
public:
    GameRenderer(GameOfLife* game);
    ~GameRenderer();
    
    void render();
    
    void setCellSize(float size) { m_cellSize = size; }
    void setWindowSize(int width, int height);
};

#endif