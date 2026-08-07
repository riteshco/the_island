#include "include/glad/glad.h"
#include <GLFW/glfw3.h>
#include "shader.h"
#include <iostream>
#include <string>
#include <assert.h>

#define GLCALL(x) GLClearError();\
    x;\
    assert(GLLogCall());

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

const std::string SHADER_FILE_PATH = "./resources/shaders/basic.shader";

void GLClearError() {
    while(glGetError() != GL_NO_ERROR);
}

static bool GLLogCall() {
    while(GLenum error = glGetError()) {
        std::cout << "[OpenGL Error] : (" << error << ")" << std::endl;
        return false;
    }
    return true;
}

void frame_buffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Hello Ritesh!", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create window!" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    // calling viewport setter (canvas basically to render stuff on) each time window gets resized
    glfwSetFramebufferSizeCallback(window, frame_buffer_size_callback);

    // load all openGL function pointers
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD\n";
        return -1;
    }
    
    // fetching shaders from shader file and then compiling both vertex and fragment shaders.
    Shader shaderProgram(SHADER_FILE_PATH);
    
    float vertices[] = {
        0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.5f,-0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
        -0.5f, 0.5f, 0.0f, 1.0f, 1.0f, 1.0f,
    };
    
    unsigned int indices[] = {
        0, 1, 2,
    };
    
    unsigned int VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float)*6, 0);
    glEnableVertexAttribArray(0);
    
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*) (3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    
    // main loop
    while(!glfwWindowShouldClose(window)) {
        
        processInput(window);
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        // GL_COLOR_BUFFER_BIT specifies the glClear function to clear the screen buffer with the color set by glClearColor
        glClear(GL_COLOR_BUFFER_BIT);
        
        // main openGL loop content/renders goes here
        glUseProgram(shaderProgram.ID);

        glBindVertexArray(VAO);
        // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        GLCALL(glDrawElements(GL_TRIANGLES, 12, GL_UNSIGNED_INT, 0));

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteProgram(shaderProgram.ID);

    glfwTerminate();
    return 0;
}