#include <general/GameRenderer.h>
#include <iostream>
#include <vector>


// I'll stick to inline shader source code
// I'm too lazy to write another shader loader class

// ==INLINE GLSL INPUT START==
const char* vertexShaderSource = R"glsl(
#version 330 core
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec3 aColor;

out vec3 Color;

uniform mat4 projection;

void main()
{
    gl_Position = projection * vec4(aPos, 0.0, 1.0);
    Color = aColor;
}
)glsl";

const char* fragmentShaderSource = R"glsl(
#version 330 core
in vec3 Color;
out vec4 FragColor;

void main()
{
    FragColor = vec4(Color, 1.0);
}
)glsl";
// ==INLINE GLSL INPUT END==

GameRenderer::GameRenderer(GameOfLife* game)
    : m_game(game)
    , m_cellSize(20.0f)
    , m_vao(0)
    , m_vbo(0)
    , m_shaderProgram(0)
    , m_windowWidth(1024)
    , m_windowHeight(768)
{
    setupBuffers();
    compileShaders();
}

GameRenderer::~GameRenderer()
{
    if (m_vao) glDeleteVertexArrays(1, &m_vao);
    if (m_vbo) glDeleteBuffers(1, &m_vbo);
    if (m_shaderProgram) glDeleteProgram(m_shaderProgram);
}

void GameRenderer::setupBuffers()
{
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    
    // Position for vertex
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Vertex color, like in 3D
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

void GameRenderer::compileShaders()
{
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    checkShaderCompile(vertexShader, "VERTEX");
    
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    checkShaderCompile(fragmentShader, "FRAGMENT");
   
    m_shaderProgram = glCreateProgram();
    glAttachShader(m_shaderProgram, vertexShader);
    glAttachShader(m_shaderProgram, fragmentShader);
    glLinkProgram(m_shaderProgram);
    checkProgramLink(m_shaderProgram);
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void GameRenderer::checkShaderCompile(GLuint shader, const std::string& type)
{
    GLint success;
    GLchar infoLog[1024];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) 
    {
        glGetShaderInfoLog(shader, 1024, NULL, infoLog);
        std::cerr << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << std::endl;
    }
}

void GameRenderer::checkProgramLink(GLuint program)
{
    GLint success;
    GLchar infoLog[1024];
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success) 
    {
        glGetProgramInfoLog(program, 1024, NULL, infoLog);
        std::cerr << "ERROR::PROGRAM_LINKING_ERROR\n" << infoLog << std::endl;
    }
}

void GameRenderer::render()
{
    if (!m_game) return;
    
    glUseProgram(m_shaderProgram);
    
    // Setup orthographic projection because I use 2D grid
    glm::mat4 projection = glm::ortho(0.0f, (float)m_windowWidth, (float)m_windowHeight, 0.0f);
    GLint projLoc = glGetUniformLocation(m_shaderProgram, "projection");
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
    
    int width = m_game->getWidth();
    int height = m_game->getHeight();
    
    // Calculate grid position to center it
    // Thanks for the maths forums
    float gridWidth = width * m_cellSize;
    float gridHeight = height * m_cellSize;

    float startX = (m_windowWidth - gridWidth) / 2.0f;
    float startY = (m_windowHeight - gridHeight) / 2.0f;
    
    std::vector<float> vertices;
    
    // Alive cells here
    for (int y = 0; y < height; y++) 
    {
        for (int x = 0; x < width; x++) 
        {
            if (m_game->getCell(x, y)) 
            {
                float xpos = startX + x * m_cellSize;
                float ypos = startY + y * m_cellSize;
                float size = m_cellSize - 1.0f;
                
                float r = 0.0f, g = 1.0f, b = 1.0f;
                
                vertices.push_back(xpos); vertices.push_back(ypos); vertices.push_back(r); vertices.push_back(g); vertices.push_back(b);
                vertices.push_back(xpos + size); vertices.push_back(ypos); vertices.push_back(r); vertices.push_back(g); vertices.push_back(b);
                vertices.push_back(xpos); vertices.push_back(ypos + size); vertices.push_back(r); vertices.push_back(g); vertices.push_back(b);
              
                vertices.push_back(xpos + size); vertices.push_back(ypos); vertices.push_back(r); vertices.push_back(g); vertices.push_back(b);
                vertices.push_back(xpos + size); vertices.push_back(ypos + size); vertices.push_back(r); vertices.push_back(g); vertices.push_back(b);
                vertices.push_back(xpos); vertices.push_back(ypos + size); vertices.push_back(r); vertices.push_back(g); vertices.push_back(b);
            }
        }
    }
    
    if (!vertices.empty()) 
    {
        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);
        
        glBindVertexArray(m_vao);
        glDrawArrays(GL_TRIANGLES, 0, vertices.size() / 5);
    }
    
    std::vector<float> lineVertices;
    
    for (int i = 0; i <= width; i++) 
    {
        float x = startX + i * m_cellSize;

        lineVertices.push_back(x); lineVertices.push_back(startY); lineVertices.push_back(0.4f); lineVertices.push_back(0.4f); lineVertices.push_back(0.4f);
        lineVertices.push_back(x); lineVertices.push_back(startY + gridHeight); lineVertices.push_back(0.4f); lineVertices.push_back(0.4f); lineVertices.push_back(0.4f);
    }
    
    for (int i = 0; i <= height; i++) 
    {
        float y = startY + i * m_cellSize;
        
        lineVertices.push_back(startX); lineVertices.push_back(y); lineVertices.push_back(0.4f); lineVertices.push_back(0.4f); lineVertices.push_back(0.4f);
        lineVertices.push_back(startX + gridWidth); lineVertices.push_back(y); lineVertices.push_back(0.4f); lineVertices.push_back(0.4f); lineVertices.push_back(0.4f);
    }
    
    if (!lineVertices.empty()) 
    {
        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER, lineVertices.size() * sizeof(float), lineVertices.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_LINES, 0, lineVertices.size() / 5);
    }
}

void GameRenderer::setWindowSize(int width, int height)
{
    m_windowWidth = width;
    m_windowHeight = height;

    glViewport(0, 0, width, height);
}