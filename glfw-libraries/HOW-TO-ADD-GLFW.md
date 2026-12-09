# glfw-libraries

Drop your own copy of GLFW in this folder. The project reads GLFW from here
(the settings are in `glfw-libraries.props`, next to the solution file), and
Git ignores everything in this folder except this file, so each of you adds
GLFW once on your own computer.

## Add GLFW

1. Download the **64-bit Windows** binaries from <https://www.glfw.org/download>
   (for GLFW 3.5.1 that's `glfw-3.5.1.bin.WIN64.zip`).
2. Open the zip, then the `glfw-3.5.1.bin.WIN64` folder inside it.
3. Drag the `include` and `lib-vc2026` folders into this `glfw-libraries`
   folder. Dragging everything in there works too: the project only uses those
   two folders. (GLFW 3.4 and older have no `lib-vc2026`; use `lib-vc2022`.)

You should end up with:

```
glfw-libraries/
    HOW-TO-ADD-GLFW.md
    include/GLFW/glfw3.h
    lib-vc2026/glfw3.lib
```

### Dragging and dropping in Visual Studio

Solution Explorer's normal view only shows files that belong to the C++
project, so this folder isn't listed there. Don't drop the GLFW files on the
project in that view: that adds them to the project file instead of putting
them in this folder. Instead, either:

- click the **Switch Views** button at the top of Solution Explorer, pick
  **Folder View**, and drop the folders onto `glfw-libraries` (switch back the
  same way), or
- right-click the solution, choose **Open Folder in File Explorer**, and drop
  them into `glfw-libraries` there.

## Use it

```cpp
#include <GLFW/glfw3.h>
```

The project already links `glfw3.lib` (GLFW, built into the .exe, so there's
no DLL to copy) and `opengl32.lib` (OpenGL), so there's nothing else to set up.
To check that it works, this opens a window and clears it to teal:

```cpp
#include <GLFW/glfw3.h>

int main()
{
    if (!glfwInit())
        return -1;

    GLFWwindow* window = glfwCreateWindow(800, 600, "GLFW works", nullptr, nullptr);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.0f, 0.5f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
```

## If the build fails

- **"GLFW headers not found"** or **"GLFW library not found"**: the files
  aren't where the project looks. The message shows the full path it checked;
  compare this folder with the layout above.
- **"GLFW is in a subfolder of glfw-libraries"**: the whole download folder
  (for example `glfw-3.5.1.bin.WIN64`) got dropped in. Move the `include` and
  `lib-vc2026` folders from inside it up into `glfw-libraries`.
- **"library machine type 'x64' conflicts with target machine type 'x86'"**
  followed by unresolved externals: set the platform to **x64** (the dropdown
  next to Debug/Release). The 64-bit download only works for x64 builds.
- Building with **Visual Studio 2022** (toolset v143) instead of 2026? Drag in
  `lib-vc2022` instead of `lib-vc2026`; the project looks there automatically.
