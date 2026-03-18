#ifndef CAMERA_H
#define CAMERA_H
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
    glm::vec3 pos = {0.0f, 0.0f, 5.0f};
    float radius = 5.0f, theta = 0.0f, phi = 0.0f;
    bool mousePressed = false;
    float lastX, lastY;

    glm::mat4 viewMatrix() {
        pos = glm::vec3(radius * cos(phi) * sin(theta), radius * sin(phi), radius * cos(phi) * cos(theta));
        return glm::lookAt(pos, glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    }
    glm::mat4 projMatrix(float a, float n, float f) { return glm::perspective(glm::radians(45.0f), a, n, f); }
    glm::vec3 position() { return pos; }
    void reset() { radius = 5.0f; theta = 0.0f; phi = 0.0f; }
    void adjustRadius(float delta) { radius = std::max(1.0f, radius + delta); }
    void onMouseButton(bool pressed) { mousePressed = pressed; }
    void onScroll(float y) { adjustRadius(-y * 0.5f); }
    void onMouseMove(float x, float y) {
        if (mousePressed) {
            theta -= (x - lastX) * 0.01f;
            phi += (y - lastY) * 0.01f;
            phi = glm::clamp(phi, -1.5f, 1.5f);
        }
        lastX = x; lastY = y;
    }
};
#endif