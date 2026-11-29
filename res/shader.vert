#version 410 core

layout(location = 0) in vec4 position;
layout(location = 2) in vec2 texture_coordinate;

out Vertex {
    vec2 texture_coordinate;
} vertex;

void main() {
    vertex.texture_coordinate = texture_coordinate;
    gl_Position = position;
}
