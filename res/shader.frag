#version 410 core

in Vertex {
    vec4 color;
} vertex;

out vec4 color;

void main() {
    color = vertex.color;
}
