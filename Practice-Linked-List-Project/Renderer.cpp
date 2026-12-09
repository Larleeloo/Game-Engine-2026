#define GLFW_INCLUDE_NONE

#include "Renderer.hpp"

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <tuple>

// Using this as a testbed for now. Will need to refactor this at some point to make this more modular.
namespace Renderer
{
    void fb_size_callback(GLFWwindow* window, int width, int height)
    {
        glViewport(0, 0, width, height);
    }

    std::tuple<GLFWwindow*, R_ERROR_t> init_window()
    {

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        GLFWwindow* window = glfwCreateWindow(1280, 720, "LearnOpenGL", NULL, NULL);

        if (window == NULL)
        {
            std::cout << "failed to create GLFW window" << std::endl;
            glfwTerminate();
            return { NULL, E_WINDOW_CREATION};
        }
        glfwMakeContextCurrent(window);

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            std::cout << "Failed to init GLAD" << std::endl;
            return { NULL, E_GLAD_INIT};
        }

        glViewport(0, 0, 1280, 720);
        glfwSetFramebufferSizeCallback(window, fb_size_callback);
        return { window, E_SUCCESS };
    }

    int run()
    {

        if(!glfwInit()) return E_GLFW_INIT; //glfwInit could fail, return error code -3

        std::tuple<GLFWwindow*, int> res = init_window(); // Create main window and return errors 
        GLFWwindow* window = std::get<0>(res);
        if (window == NULL) return std::get<1>(res);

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
}





