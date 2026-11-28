#version 410 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec4 color;

out Vertex {
    vec4 color;
} vertex;

void main() {
    vertex.color = color;
    gl_Position = position;
}
