#include "Renderer.hpp"

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

// Using this as a testbed for now. Will need to refactor this at some point to make this more modular.

Renderer::Renderer() {}

void fb_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

int Renderer::run()
{

    // ------- START OF INIT ------- //

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);

    if (window == NULL)
    {
        std::cout << "failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to init GLAD" << std::endl;
        return -1;
    }

    glViewport(0, 0, 800, 800);
    glfwSetFramebufferSizeCallback(window, fb_size_callback);

    // ------- END OF INIT ------- //

    // ------ START OF LOOP ------ //

    while (!glfwWindowShouldClose(window))
    {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glfwPollEvents();
        glfwSwapBuffers(window);
        
    }

    // ------ END OF LOOP ------ //

    glfwTerminate();
    return 0;
}



