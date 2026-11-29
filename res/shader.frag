#version 410 core

in Vertex {
    vec2 texture_coordinate;
} vertex;

uniform sampler2D texture_sampler;

out vec4 color;

void main() {
    color = texture(texture_sampler, vertex.texture_coordinate);
}
