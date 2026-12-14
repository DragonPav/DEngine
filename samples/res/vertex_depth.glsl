#version 330 core
layout (location = 0) in vec3 position;
layout (location = 4) in mat4 instanceMatrix;
uniform mat4 lightSpaceMatrix;
uniform mat4 model;
uniform bool useInstancing;
void main() {
    mat4 activeModel = useInstancing ? instanceMatrix : model;
    gl_Position = lightSpaceMatrix * activeModel * vec4(position, 1.0f);
}