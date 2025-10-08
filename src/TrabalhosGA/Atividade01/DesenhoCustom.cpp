#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

const char* vertexShaderSource = R"glsl(
#version 330 core
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec3 aColor;
out vec3 ourColor;
void main() {
    gl_Position = vec4(aPos, 0.0, 1.0);
    ourColor = aColor;
}
)glsl";

const char* fragmentShaderSource = R"glsl(
#version 330 core
in vec3 ourColor;
out vec4 FragColor;
void main() {
    FragColor = vec4(ourColor, 1.0);
}
)glsl";

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "Casinha", NULL, NULL);
    if (!window) {
        std::cerr << "Erro ao criar janela GLFW\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Erro ao inicializar GLAD\n";
        return -1;
    }

    glViewport(0, 0, 800, 600);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // === Shaders ===
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // === Vértices ===
    float vertices[] = {
        // Telhado (vermelho)
        0.0f,  0.8f,   0.8f, 0.0f, 0.0f,
       -0.4f,  0.3f,   0.8f, 0.0f, 0.0f,
        0.4f,  0.3f,   0.8f, 0.0f, 0.0f,

        // Corpo (branco)
       -0.4f,  0.3f,   1.0f, 1.0f, 1.0f,
        0.4f,  0.3f,   1.0f, 1.0f, 1.0f,
        0.4f, -0.5f,   1.0f, 1.0f, 1.0f,
       -0.4f, -0.5f,   1.0f, 1.0f, 1.0f,

        // Porta (marrom)
       -0.1f, -0.5f,   0.4f, 0.2f, 0.2f,
        0.1f, -0.5f,   0.4f, 0.2f, 0.2f,
        0.1f, -0.2f,   0.4f, 0.2f, 0.2f,
       -0.1f, -0.2f,   0.4f, 0.2f, 0.2f,

        // Janela (amarela)
       -0.25f, 0.05f,  1.0f, 1.0f, 0.0f,
       -0.05f, 0.05f,  1.0f, 1.0f, 0.0f,
       -0.05f, 0.25f,  1.0f, 1.0f, 0.0f,
       -0.25f, 0.25f,  1.0f, 1.0f, 0.0f,

        // Chão (laranja)
       -1.0f, -0.5f,   1.0f, 0.5f, 0.0f,
        1.0f, -0.5f,   1.0f, 0.5f, 0.0f,
        1.0f, -0.6f,   1.0f, 0.5f, 0.0f,
       -1.0f, -0.6f,   1.0f, 0.5f, 0.0f,
    };

    unsigned int indices[] = {
        // Telhado
        0, 1, 2,
        // Corpo
        3, 4, 5,
        3, 5, 6,
        // Porta
        7, 8, 9,
        7, 9, 10,
        // Janela
        11, 12, 13,
        11, 13, 14,
        // Chão
        15, 16, 17,
        15, 17, 18
    };

    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glUseProgram(shaderProgram);

    while (!glfwWindowShouldClose(window)) {
        processInput(window);

        glClearColor(0.8f, 0.9f, 1.0f, 1.0f); // Céu claro
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(unsigned int), GL_UNSIGNED_INT, 0);

        // ===== Desenha contornos =====
        glLineWidth(6.0f);
        glBegin(GL_LINE_LOOP); glColor3f(0,0,0);
        glVertex2f(-0.4f, 0.3f); glVertex2f(0.4f, 0.3f);
        glVertex2f(0.4f, -0.5f); glVertex2f(-0.4f, -0.5f);
        glEnd(); // corpo
        glBegin(GL_LINE_LOOP);
        glVertex2f(0.0f, 0.8f); glVertex2f(-0.4f, 0.3f); glVertex2f(0.4f, 0.3f);
        glEnd(); // telhado

        // Moldura da janela
        glBegin(GL_LINE_LOOP);
        glVertex2f(-0.25f, 0.05f); glVertex2f(-0.05f, 0.05f);
        glVertex2f(-0.05f, 0.25f); glVertex2f(-0.25f, 0.25f);
        glEnd();

        // Cruz na janela
        glBegin(GL_LINES);
        glVertex2f(-0.15f, 0.05f); glVertex2f(-0.15f, 0.25f);
        glVertex2f(-0.25f, 0.15f); glVertex2f(-0.05f, 0.15f);
        glEnd();

        // Porta
        glBegin(GL_LINE_LOOP);
        glVertex2f(-0.1f, -0.5f); glVertex2f(0.1f, -0.5f);
        glVertex2f(0.1f, -0.2f); glVertex2f(-0.1f, -0.2f);
        glEnd();

        // Pilares laterais
        glBegin(GL_LINES);
        glVertex2f(-0.4f, -0.5f); glVertex2f(-0.4f, 0.3f);
        glVertex2f(0.4f, -0.5f); glVertex2f(0.4f, 0.3f);
        glEnd();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}
