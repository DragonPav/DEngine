#version 330 core
layout (location = 0) in vec3 position;
layout (location = 1) in vec2 texCoord;
layout (location = 4) in mat4 instanceMatrix;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;
uniform bool useInstancing;

out vec2 TexCoord;
out vec3 FragPos;
void main() {
    mat4 activeModel = useInstancing ? instanceMatrix : model;
    mat3 activeNormalMat = useInstancing ? transpose(inverse(mat3(instanceMatrix))) : normalMatrix;
    vec4 worldPos = activeModel * vec4(position, 1.0);
    gl_Position = projection * view * worldPos;
    TexCoord = texCoord;
}