#ifndef RENDERER_H
#define RENDERER_H

#include <GLFW/glfw3.h>
#include <tuple>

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
	int run();
	std::tuple<GLFWwindow*, R_ERROR_t> init_window();
};

#endif // !RENDERER_H
