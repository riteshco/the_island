#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;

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

    float vertices[] = {
        0.0f, 0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f,
        0.5f,-0.5f, 0.0f,
    };
    
    unsigned int VBO;
    glGenBuffers(1, &VBO);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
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

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}