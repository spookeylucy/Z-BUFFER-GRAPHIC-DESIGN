// GLAD must be included before any other OpenGL header
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <array>
#include <vector>     // Added missing header
#include <cmath>      // Added for std::cos, std::sin
#include <cstdlib>
#include <iostream>
#include <cstddef>    // Added for offsetof

#include "Shader.h"
#include "Camera.h"

// ── Window configuration ────────────────────────────────────────────────────
constexpr int   SCR_WIDTH   = 900;
constexpr int   SCR_HEIGHT  = 700;
constexpr char  WINDOW_TITLE[] = "Z-Buffer Demo — OpenGL 3.3";

constexpr float NEAR_PLANE = 0.1f;
constexpr float FAR_PLANE  = 50.0f;

// ── Lighting ─────────────────────────────────────────────────────────────────
constexpr glm::vec3 LIGHT_POS    = { 4.0f, 6.0f, 5.0f };
constexpr float     AMBIENT_STR  = 0.25f;
constexpr float     SPECULAR_POW = 32.0f;

static Camera g_camera;
static bool   g_showDepth = false; 

struct Vertex {
    glm::vec3 position;
    glm::vec3 color;
};

static std::vector<Vertex> buildScene()
{
    constexpr std::array<glm::vec3, 9> COLORS = {{
        { 0.87f, 0.20f, 0.18f }, { 0.95f, 0.50f, 0.10f }, { 0.98f, 0.80f, 0.10f },
        { 0.30f, 0.72f, 0.32f }, { 0.13f, 0.63f, 0.70f }, { 0.18f, 0.42f, 0.85f },
        { 0.47f, 0.25f, 0.80f }, { 0.82f, 0.22f, 0.60f }, { 0.50f, 0.50f, 0.50f },
    }};

    constexpr int   N        = 9;
    constexpr float RADIUS   = 1.4f;
    constexpr float Z_NEAR   = -1.0f;
    constexpr float Z_STEP   = -0.5f;
    constexpr float ROT_STEP = 20.0f;

    std::vector<Vertex> verts;
    verts.reserve(static_cast<size_t>(N * 3));

    for (int i = N - 1; i >= 0; --i) {
        const float z   = Z_NEAR + static_cast<float>(i) * Z_STEP;
        const float rot = glm::radians(static_cast<float>(i) * ROT_STEP);

        for (int v = 0; v < 3; ++v) {
            const float angle = rot + glm::radians(120.0f * static_cast<float>(v));
            verts.push_back({
                { RADIUS * std::cos(angle), RADIUS * std::sin(angle), z },
                COLORS[static_cast<size_t>(i)]
            });
        }
    }
    return verts;
}

static GLuint g_VAO = 0;
static GLuint g_VBO = 0;

static void setupGeometry(const std::vector<Vertex>& vertices)
{
    glGenVertexArrays(1, &g_VAO);
    glGenBuffers(1, &g_VBO);
    glBindVertexArray(g_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, g_VBO);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)), vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

static void cleanupGeometry() { glDeleteVertexArrays(1, &g_VAO); glDeleteBuffers(1, &g_VBO); }

// Callbacks
static void framebufferSizeCallback(GLFWwindow*, int w, int h) { glViewport(0, 0, w, h); }
static void mouseButtonCallback(GLFWwindow*, int b, int a, int) { if (b == GLFW_MOUSE_BUTTON_LEFT) g_camera.onMouseButton(a == GLFW_PRESS); }
static void cursorPosCallback(GLFWwindow*, double x, double y) { g_camera.onMouseMove((float)x, (float)y); }
static void scrollCallback(GLFWwindow*, double, double dy) { g_camera.onScroll((float)dy); }
static void keyCallback(GLFWwindow* window, int key, int, int action, int) {
    if (action != GLFW_PRESS && action != GLFW_REPEAT) return;
    switch (key) {
        case GLFW_KEY_ESCAPE: glfwSetWindowShouldClose(window, GLFW_TRUE); break;
        case GLFW_KEY_W: g_camera.adjustRadius(-0.3f); break;
        case GLFW_KEY_S: g_camera.adjustRadius( 0.3f); break;
        case GLFW_KEY_R: g_camera.reset(); break;
        case GLFW_KEY_D: g_showDepth = !g_showDepth; break;
    }
}

static GLFWwindow* initWindow()
{
    if (!glfwInit()) return nullptr;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, WINDOW_TITLE, nullptr, nullptr);
    if (!window) { glfwTerminate(); return nullptr; }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return nullptr;

    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetKeyCallback(window, keyCallback);
    return window;
}

int main()
{
    GLFWwindow* window = initWindow();
    if (!window) return EXIT_FAILURE;

    Shader shader("shaders/zbuffer.vert", "shaders/zbuffer.frag");
    const auto scene = buildScene();
    setupGeometry(scene);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_MULTISAMPLE);

    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.06f, 0.06f, 0.10f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        int fbWidth, fbHeight;
        glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
        float aspect = (fbHeight > 0) ? (float)fbWidth / (float)fbHeight : 1.0f;

        shader.use();
        shader.setMat4("uModel", glm::mat4(1.0f));
        shader.setMat4("uView", g_camera.viewMatrix());
        shader.setMat4("uProjection", g_camera.projMatrix(aspect, NEAR_PLANE, FAR_PLANE));
        shader.setVec3("uLightPos", LIGHT_POS);
        shader.setVec3("uCameraPos", g_camera.position());
        shader.setFloat("uAmbient", AMBIENT_STR);
        shader.setFloat("uSpecularPow", SPECULAR_POW);
        shader.setBool("uShowDepth", g_showDepth);

        glBindVertexArray(g_VAO);
        glDrawArrays(GL_TRIANGLES, 0, (GLsizei)scene.size());
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    cleanupGeometry();
    glfwTerminate();
    return EXIT_SUCCESS;
}