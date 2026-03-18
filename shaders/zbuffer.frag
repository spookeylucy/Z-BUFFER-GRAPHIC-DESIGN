#version 330 core
out vec4 FragColor;
in vec3 Color;
uniform bool uShowDepth;
void main() {
    if (uShowDepth) {
        float depth = gl_FragCoord.z; // This is the Z-Buffer value (0.0 to 1.0)
        FragColor = vec4(vec3(depth), 1.0);
    } else {
        FragColor = vec4(Color, 1.0);
    }
}