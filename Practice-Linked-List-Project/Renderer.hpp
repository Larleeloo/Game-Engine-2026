#ifndef RENDERER_H
#define RENDERER_H

#include <GLFW/glfw3.h>
#include <tuple>
#include <chrono>

enum RENDER_ERROR
{
	E_SUCCESS = 0,
	E_WINDOW_CREATION = -1,
	E_GLAD_INIT = -2,
	E_GLFW_INIT = -3
};

typedef enum RENDER_ERROR R_ERROR_t;

namespace Renderer
{

	class Renderer
	{

	private:

		unsigned int VertexArrayObjects[5];
		unsigned int VertexBufferObjects[5] = {}; //Reserve 5 VBOs

		std::chrono::high_resolution_clock clock;
		std::chrono::time_point<std::chrono::high_resolution_clock> start;
		std::chrono::time_point<std::chrono::high_resolution_clock> end;

		std::tuple<GLFWwindow*, R_ERROR_t> InitWindow();
		void InitGraphicsBuffers();
		

	public:

		Renderer();
		int run();
		

	};

};

#endif // !RENDERER_H
