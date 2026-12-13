#define GLFW_INCLUDE_NONE

#include "Renderer.hpp"

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <tuple>

// Using this as a testbed for now. Will need to refactor this at some point to make this more modular.
namespace Renderer
{

    const char* vert_shader_src =
        "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "void main()\n"
        "{\n"
        "gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
        "}\0";


    const char* frag_shader_src =
        "#version 330 core\n"
        "out vec4 frag_color;\n"
        "void main()\n"
        "{\n"
        "frag_color = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
        "}\0";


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
            std::cout << "Failed to create GLFW window" << std::endl;
            glfwTerminate();
            return { NULL, E_WINDOW_CREATION };
        }
        glfwMakeContextCurrent(window);

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            std::cout << "Failed to init GLAD" << std::endl;
            return { NULL, E_GLAD_INIT };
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


        float verts[] = {

            0.5f,  0.5f, 0.0f,
            0.5f, -0.5f, 0.0f,
           -0.5f, -0.5f, 0.0f,
           -0.5f,  0.5f, 0.0f



        };

        unsigned int indices[] = {

            0, 1, 3,
            1, 2, 3

        };

        // Setup shaders, compile and link
        unsigned int vert_shader;
        vert_shader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vert_shader, 1, &vert_shader_src, NULL);
        glCompileShader(vert_shader);

        int sucess;
        glGetShaderiv(vert_shader, GL_COMPILE_STATUS, &sucess);
        if (!sucess) std::cout << "Vert shader compilation failed" << std::endl;

        unsigned int frag_shader;
        frag_shader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(frag_shader, 1, &frag_shader_src, NULL);
        glCompileShader(frag_shader);

        glGetShaderiv(frag_shader, GL_COMPILE_STATUS, &sucess);
        if (!sucess) std::cout << "Frag shader compilation failed" << std::endl;

        unsigned int shader_prg;
        shader_prg = glCreateProgram();
        glAttachShader(shader_prg, vert_shader);
        glAttachShader(shader_prg, frag_shader);
        glLinkProgram(shader_prg);

        glGetProgramiv(shader_prg, GL_LINK_STATUS, &sucess);
        if (!sucess) std::cout << "shader link failed" << std::endl;

        glDeleteShader(vert_shader);
        glDeleteShader(frag_shader);

        GLenum err;
        unsigned int VAO, VBO, EBO;
        glGenVertexArrays(1, &VAO); 
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW); //Load vertices into VBO
        
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO); // Do not unbind an EBO while a VAO is active, otherwise will error
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

        // ------ START OF LOOP ------ //

        while (!glfwWindowShouldClose(window))
        {
            if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            {
                glfwSetWindowShouldClose(window, true);
            }

            glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            glUseProgram(shader_prg);
            glBindVertexArray(VAO);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
            glBindVertexArray(0);

            // glDrawArrays(GL_TRIANGLES, 0, 3);

            glfwSwapBuffers(window);
            glfwPollEvents();
            
        }

        // ------ END OF LOOP ------ //

        glfwTerminate();
        return 0;

    }


}





