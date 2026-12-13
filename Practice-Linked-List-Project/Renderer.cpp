#define GLFW_INCLUDE_NONE

#include "Renderer.hpp"

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
//#include <tuple>
//#include <chrono>

// Using this as a testbed for now. Will need to refactor this at some point to make this more modular.
namespace Renderer
{


    void fb_size_callback(GLFWwindow* window, int width, int height)
    {
        glViewport(0, 0, width, height);
    }

#pragma region VARIABLES FOR TESTING

    float verts[] = {

        -0.75f,  -0.25f, 0.0f,
        -0.25f, -0.25f, 0.0f,
        -0.5f, 0.25f, 0.0f,

        0.75f,  -0.25f, 0.0f,
        0.25f, -0.25f, 0.0f,
        0.5f, 0.25f, 0.0f,

    };

    float vertsOne[] = {


        -0.25f,  -0.25f, 0.0f,
            0.0f, 0.25f, 0.0f,
        0.25f, -0.25f, 0.0f,


        /*
        -0.75f,  -0.25f, 0.0f,
        -0.25f, -0.25f, 0.0f,
        -0.5f, 0.25f, 0.0f
        */

    };

    float vertsTwo[] = {

        0.75f,  -0.25f, 0.0f,
        0.25f, -0.25f, 0.0f,
        0.5f, 0.25f, 0.0f,

    };

    unsigned int indices[] = {

        0, 1, 3,
        1, 2, 3

    };

    const char* VertShaderSrc =
        "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "void main()\n"
        "{\n"
        "gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
        "}\0";


    const char* FragShaderSrc =
        "#version 330 core\n"
        "out vec4 frag_color;\n"
        "void main()\n"
        "{\n"
        "frag_color = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
        "}\0";

#pragma endregion

    Renderer::Renderer()
    {
    
    }

    void Renderer::InitGraphicsBuffers()
    {

        for (int i = 0; i < std::size(VertexBufferObjects); i++)
        {

            glGenVertexArrays(1, &VertexArrayObjects[i]);
            glBindVertexArray(VertexArrayObjects[i]);

            glGenBuffers(1, &VertexBufferObjects[i]);
            glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObjects[i]);
            //glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW); //Load vertices into VBO

            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
            glEnableVertexAttribArray(0);

            glBindBuffer(GL_ARRAY_BUFFER, 0);
            glBindVertexArray(0);

        }

        glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObjects[0]);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertsOne), vertsOne, GL_DYNAMIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER, 0);

        glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObjects[1]);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertsTwo), vertsTwo, GL_STATIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        
        /*
        unsigned int EBO;
        glGenBuffers(1, &EBO);
        glBindVertexArray(VertexArrayObjects[1]);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO); // Do not unbind an EBO while a VAO is active, otherwise will error
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
        glBindVertexArray(0);
        */

    }

    std::tuple<GLFWwindow*, R_ERROR_t> Renderer::InitWindow()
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

    int Renderer::run()
    {

        if (!glfwInit()) return E_GLFW_INIT; //glfwInit could fail, return error code -3

        std::tuple<GLFWwindow*, int> res = InitWindow(); // Create main window and return errors 
        GLFWwindow* window = std::get<0>(res);
        if (window == NULL) return std::get<1>(res);

        InitGraphicsBuffers();

        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

        // Setup shaders, compile and link
        unsigned int VertShader;
        VertShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(VertShader, 1, &VertShaderSrc, NULL);
        glCompileShader(VertShader);

        int sucess;
        glGetShaderiv(VertShader, GL_COMPILE_STATUS, &sucess);
        if (!sucess) std::cout << "Vert shader compilation failed" << std::endl;

        unsigned int FragShader;
        FragShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(FragShader, 1, &FragShaderSrc, NULL);
        glCompileShader(FragShader);

        glGetShaderiv(FragShader, GL_COMPILE_STATUS, &sucess);
        if (!sucess) std::cout << "Frag shader compilation failed" << std::endl;

        unsigned int ShaderPrg;
        ShaderPrg = glCreateProgram();
        glAttachShader(ShaderPrg, VertShader);
        glAttachShader(ShaderPrg, FragShader);
        glLinkProgram(ShaderPrg);

        glGetProgramiv(ShaderPrg, GL_LINK_STATUS, &sucess);
        if (!sucess) std::cout << "shader link failed" << std::endl;

        glDeleteShader(VertShader);
        glDeleteShader(FragShader);


        // Setting up some clock stuff

        bool startTimer = false;

        // ------ START OF LOOP ------ //

        while (!glfwWindowShouldClose(window))
        {


            //#TODO - Make a function for getting elapsed time;
            int elapsedTime;

            if (!startTimer) {
                start = clock.now();
                startTimer = true;
                elapsedTime = 0;
            } 
            else 
            {
                end = clock.now();
                auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
                std::cout << elapsed.count() << std::endl;
                elapsedTime = elapsed.count();
                start = clock.now();
            }

            // Make triangle spin by rotating the vertices about origin
            for (int i = 0; i < std::size(vertsOne); i += 3)
            {
                
                auto tempX = (vertsOne[i] * (std::cos(2 * 3.14 * 10 * (elapsedTime * .0000001)))) +
                             (vertsOne[i + 1] * (-1 * std::sin(2 * 3.14 * 10 * (elapsedTime * .0000001))));

                auto tempY = (vertsOne[i] * (std::sin(2 * 3.14 * 10 * (elapsedTime * .0000001)))) +
                             (vertsOne[i + 1] * (std::cos(2 * 3.14 * 10 * (elapsedTime * .0000001))));

                vertsOne[i] = tempX;

                vertsOne[i + 1] = tempY;

            }
            

            glBindBuffer(GL_ARRAY_BUFFER, VertexBufferObjects[0]);
            glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertsOne), vertsOne);
            glBindBuffer(GL_ARRAY_BUFFER, 0);
            
            if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            {
                glfwSetWindowShouldClose(window, true);
            }

            glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            glUseProgram(ShaderPrg);

            // Draw rotating triangle here
            glBindVertexArray(VertexArrayObjects[0]);
            glDrawArrays(GL_TRIANGLES, 0, 3);

            // Draw static triangle here
            glBindVertexArray(VertexArrayObjects[1]);
            glDrawArrays(GL_TRIANGLES, 0, 3);

            glBindVertexArray(0);

            //glDrawArrays(GL_TRIANGLES, 0, 3);

            glfwSwapBuffers(window);
            glfwPollEvents();

            

        }

        // ------ END OF LOOP ------ //

        glfwTerminate();
        return 0;

    }
    
};






