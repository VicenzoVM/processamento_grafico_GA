#include <iostream>
#include <cmath>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

constexpr GLuint WIDTH = 800, HEIGHT = 600;
constexpr float CX = 400.0f, CY = 300.0f, R = 100.0f;

// Vertex Shader
const GLchar *vertexShaderSource = R"(
 #version 400
 layout (location = 0) in vec3 position;
 uniform float u_width;
 uniform float u_height;
 void main() {
     float x_ndc = (position.x / u_width) * 2.0 - 1.0;
     float y_ndc = (position.y / u_height) * 2.0 - 1.0;
     gl_Position = vec4(x_ndc, y_ndc, position.z, 1.0);
 }
 )";

// Fragment Shader
const GLchar *fragmentShaderSource = R"(
 #version 400
 uniform vec4 inputColor;
 out vec4 color;
 void main() {
     color = inputColor;
 }
 )";

void key_callback(GLFWwindow *window, int key, int, int action, int)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);
}

GLuint setupShader()
{
    auto compileShader = [](GLenum type, const GLchar *src) -> GLuint {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &src, nullptr);
        glCompileShader(shader);
        GLint success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            GLchar infoLog[512];
            glGetShaderInfoLog(shader, 512, nullptr, infoLog);
            std::cerr << "Erro ao compilar shader: " << infoLog << std::endl;
        }
        return shader;
    };

    GLuint vs = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        GLchar infoLog[512];
        glGetProgramInfoLog(program, 512, nullptr, infoLog);
        std::cerr << "Erro ao linkar programa: " << infoLog << std::endl;
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
    return program;
}

// Substitui o círculo por triângulo
GLuint setupTriangleVAO()
{
    float vertices[] = {
        CX,     CY + R, 0.0f,   // topo
        CX - R, CY - R, 0.0f,   // canto inferior esquerdo
        CX + R, CY - R, 0.0f    // canto inferior direito
    };

    GLuint VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (GLvoid *)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    glDeleteBuffers(1, &VBO);
    return VAO;
}

// Função para desenhar linhas pontilhadas
void drawDashedLine(GLuint shaderID, GLint colorLoc, GLint widthLoc, GLint heightLoc,
                    float x1, float y1, float x2, float y2, float dash, float gap)
{
    float dx = x2 - x1, dy = y2 - y1;
    float length = std::sqrt(dx * dx + dy * dy);
    float vx = dx / length, vy = dy / length;
    for (float d = 0; d < length; d += dash + gap) {
        float segStart = d;
        float segEnd = std::min(d + dash, length);
        float sx = x1 + vx * segStart, sy = y1 + vy * segStart;
        float ex = x1 + vx * segEnd, ey = y1 + vy * segEnd;
        float line[] = {sx, sy, 0.0f, ex, ey, 0.0f};
        GLuint vao, vbo;
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(line), line, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (GLvoid *)0);
        glEnableVertexAttribArray(0);
        glUseProgram(shaderID);
        glUniform4f(colorLoc, 0.5f, 0.5f, 0.5f, 1.0f);
        glUniform1f(widthLoc, WIDTH);
        glUniform1f(heightLoc, HEIGHT);
        glDrawArrays(GL_LINES, 0, 2);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
        glDeleteBuffers(1, &vbo);
        glDeleteVertexArrays(1, &vao);
    }
}

// Função para desenhar o triângulo em um quadrante
void drawTriangleInQuadrant(GLuint shaderID, GLuint triangleVAO, GLint colorLoc, GLint widthLoc, GLint heightLoc,
                          int viewportX, int viewportY, int viewportW, int viewportH)
{
    glViewport(viewportX, viewportY, viewportW, viewportH);
    glUseProgram(shaderID);
    glUniform1f(widthLoc, WIDTH);
    glUniform1f(heightLoc, HEIGHT);
    glUniform4f(colorLoc, 0.2f, 0.8f, 1.0f, 1.0f);
    glBindVertexArray(triangleVAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
}

int main()
{
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(WIDTH, HEIGHT, "Triângulo em 4 quadrantes", nullptr, nullptr);
    if (!window) {
        std::cerr << "Falha ao criar a janela GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, key_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Falha ao inicializar GLAD" << std::endl;
        glfwTerminate();
        return -1;
    }

    GLuint shaderID = setupShader();
    GLuint triangleVAO = setupTriangleVAO();

    GLint colorLoc = glGetUniformLocation(shaderID, "inputColor");
    GLint widthLoc = glGetUniformLocation(shaderID, "u_width");
    GLint heightLoc = glGetUniformLocation(shaderID, "u_height");

    constexpr float dash = 10.0f, gap = 10.0f;

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        glViewport(0, 0, WIDTH, HEIGHT);
        glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Linhas pontilhadas dos quadrantes
        drawDashedLine(shaderID, colorLoc, widthLoc, heightLoc, WIDTH / 2, 0, WIDTH / 2, HEIGHT, dash, gap); // vertical
        drawDashedLine(shaderID, colorLoc, widthLoc, heightLoc, 0, HEIGHT / 2, WIDTH, HEIGHT / 2, dash, gap); // horizontal

        // Triângulo em cada quadrante
        drawTriangleInQuadrant(shaderID, triangleVAO, colorLoc, widthLoc, heightLoc, 0, HEIGHT / 2, WIDTH / 2, HEIGHT / 2); // sup. esq
        drawTriangleInQuadrant(shaderID, triangleVAO, colorLoc, widthLoc, heightLoc, WIDTH / 2, HEIGHT / 2, WIDTH / 2, HEIGHT / 2); // sup. dir
        drawTriangleInQuadrant(shaderID, triangleVAO, colorLoc, widthLoc, heightLoc, 0, 0, WIDTH / 2, HEIGHT / 2); // inf. esq
        drawTriangleInQuadrant(shaderID, triangleVAO, colorLoc, widthLoc, heightLoc, WIDTH / 2, 0, WIDTH / 2, HEIGHT / 2); // inf. dir

        glfwSwapBuffers(window);
    }

    glDeleteVertexArrays(1, &triangleVAO);
    glfwTerminate();
    return 0;
}
