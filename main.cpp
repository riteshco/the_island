// #include <glad/glad.h>
#include "include/glad/glad.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <assert.h>
#include <cmath>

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

struct ShaderProgramSource {
    std::string vertexSource;
    std::string fragmentSource;
};

static ShaderProgramSource ParseShader(const std::string& filePath) {
    std::ifstream stream(filePath);

    enum class ShaderType {
        NONE = -1,
        VERTEX = 0,
        FRAGMENT = 1,
    };

    std::string line;
    std::stringstream ss[2];
    ShaderType type = ShaderType::NONE;
    while(std::getline(stream, line)) {
        if(line.find("#shader") != std::string::npos) {
            if(line.find("vertex") != std::string::npos) {
                type = ShaderType::VERTEX;
            } else if(line.find("fragment") != std::string::npos) {
                type = ShaderType::FRAGMENT;
            }
        } else {
            ss[(size_t)type] << line << "\n";
        }
    }

    return { ss[0].str(), ss[1].str() };
}

static unsigned int CompileShader(unsigned int type, const std::string& source) {
    unsigned int id{glCreateShader(type)};

    const char* src = source.c_str();
    glShaderSource(id, 1, &src, NULL);
    glCompileShader(id);

    int success;
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    if(success == GL_FALSE) {
        int length;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
        char* message = new char[length];
        glGetShaderInfoLog(id, length, NULL, message);
        std::cout << "ERROR::SHADER::COMPILATION_FAILED to compile " << (type == GL_VERTEX_SHADER ? "vertex" : "fragment") << "shader\n";
        std::cout << message << "\n";
        glDeleteShader(id);
        return 0;
    }

    return id;
}

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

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
    ShaderProgramSource shaders = ParseShader(SHADER_FILE_PATH);
    unsigned int vertexShaderId = CompileShader(GL_VERTEX_SHADER, shaders.vertexSource);
    unsigned int fragmentShaderId = CompileShader(GL_FRAGMENT_SHADER, shaders.fragmentSource);
    
    // Creating the program object and linking both shaders to it.
    unsigned int shaderProgram{glCreateProgram()};
    glAttachShader(shaderProgram, vertexShaderId);
    glAttachShader(shaderProgram, fragmentShaderId);
    glLinkProgram(shaderProgram);
    
    int success;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if(success == GL_FALSE) {
        int length;
        glGetProgramiv(shaderProgram, GL_INFO_LOG_LENGTH, &length);
        char* message = new char[length];
        glGetProgramInfoLog(shaderProgram, length, NULL, message);
        std::cout << "ERROR::PROGRAM::LINKING failed!\n";
        std::cout << message << "\n";
        glDeleteProgram(shaderProgram);
        return 0;
    }
    
    glDeleteShader(vertexShaderId);
    glDeleteShader(fragmentShaderId);
    
    float vertices[] = {
        0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.5f,-0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
        -0.5f, 0.5f, 0.0f, 1.0f, 1.0f, 1.0f,

        // -0.75f, 0.25f, 0.0f,
        // -0.75f, -0.25f, 0.0f,
        // -0.25f, 0.25f, 0.0f,
        // -0.25f, -0.25f, 0.0f,

        // 0.75f, 0.25f, 0.0f,
        // 0.75f, -0.25f, 0.0f,
        // 0.25f, 0.25f, 0.0f,
        // 0.25f, -0.25f, 0.0f,

    };
    
    unsigned int indices[] = {
        0, 1, 2,
        // 0, 1, 3,

        // 0, 1, 2,
        // 1, 2, 3,

        // 4, 5, 6,
        // 5, 6, 7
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
    

    // const char* vertexShaderSource = "#version 330 core\n"
    //     "layout (location = 0) in vec3 aPos;\n"
    //     "void main() {\n"
    //     "    gl_Postion = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    //     "}\n";
    
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float)*6, 0);
    glEnableVertexAttribArray(0);
    
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*) (3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    
    // std::cout << glGetString(GL_VERSION) << std::endl;
    
    // main loop
    while(!glfwWindowShouldClose(window)) {
        /* legacy openGL stuff (doesn't need glad and core_profile opengl 3.3 version setup for this stuff)
        glBegin(GL_TRIANGLES);
        glVertex2d(0.0f, 0.5f);
        glVertex2d(-0.5f, -0.5f);
        glVertex2d(0.5f, -0.5f);
        glEnd();
        */
        
        processInput(window);
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        // GL_COLOR_BUFFER_BIT specifies the glClear function to clear the screen buffer with the color set by glClearColor
        glClear(GL_COLOR_BUFFER_BIT);
        
        
        // main openGL loop content/renders goes here
        glUseProgram(shaderProgram);

        // float timeValue = glfwGetTime();
        // float greenValue = (sin(timeValue)/ 2.0f) + 0.5f;
        // float redValue = (cos(timeValue) / 1.5f) + 0.2f;
        // float blueValue = (tan(timeValue) / 2.0f) + 0.3f;
        // int verColorLocation = glGetUniformLocation(shaderProgram, "ourColor");
        // glUniform4f(verColorLocation, redValue, greenValue, blueValue, 1.0f);
        glBindVertexArray(VAO);
        // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        GLCALL(glDrawElements(GL_TRIANGLES, 12, GL_UNSIGNED_INT, 0));


        // glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        // glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        // glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}