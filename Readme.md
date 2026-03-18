# 3D Z-Buffer (Depth Buffer) Demonstration
**Course: Computer Graphics** **Topic: Hidden Surface Removal and Depth Testing**

---

## 1. Project Overview
This project is a real-time C++ application demonstrating the **Z-Buffer Algorithm** using OpenGL 3.3. It serves as a visual proof of how GPUs handle overlapping geometry to determine which pixels should be visible to the viewer.

The scene consists of nine overlapping triangles arranged in a fan. They are intentionally rendered in **reverse order** (farthest first) to prove that the Z-buffer—not the drawing order—correctly resolves visibility.

---

## 2. The Algorithm: How it Works
The Z-buffer is a 2D array that stores the depth ($z$-coordinate) of every pixel on the screen.

1. **Initialization:** At the start of every frame, the Depth Buffer is cleared to `1.0` (representing the Far Clipping Plane).
2. **The Depth Test:** For every fragment (pixel) of a triangle:
   - Calculate its distance ($z$) from the camera.
   - Compare it to the value already in the Z-buffer at that $(x, y)$ position.
   - **If $z_{new} < z_{stored}$:** The new pixel is closer. Update the Color Buffer with the triangle's color and the Z-buffer with the new $z$.
   - **Else:** Discard the pixel.



---

## 3. Features & Controls
| Action | Control |
| :--- | :--- |
| **Orbit Camera** | Left-Click + Drag Mouse |
| **Zoom In/Out** | Scroll Wheel or **W / S** Keys |
| **Toggle Depth Map** | **D** Key |
| **Reset Camera** | **R** Key |
| **Exit** | **ESC** Key |

> **Note:** Pressing **'D'** switches to "Depth Visualization Mode," where the scene is rendered in grayscale based on the Z-buffer values (Darker = Closer, Lighter = Further).

---

## 4. Setup & Installation

### Requirements
- **Compiler:** MinGW-w64 (g++)
- **Libraries:** GLFW, GLAD, GLM (included in `/include` and `/lib`)

### Project Structure
```text
/Assignment
├── shaders/           # GLSL shader files
├── include/           # GLAD, GLFW, and GLM headers
├── lib/               # GLFW library files
├── main.cpp           # Core logic
├── glad.c             # OpenGL loader
├── Camera.h           # Camera math
└── Shader.h           # Shader loading utility



## To Compile
g++ main.cpp glad.c -o zbuffer.exe -I./include -L./lib -lglfw3 -lopengl32 -lgdi32



to run

./zbuffer.exe