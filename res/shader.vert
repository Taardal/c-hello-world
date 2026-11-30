#version 410 core

in vec4 position;
in vec2 texture_coordinate;

out Vertex {
    vec2 texture_coordinate;
} vertex;

void main() {
    vertex.texture_coordinate = texture_coordinate;
    gl_Position = position;
}
