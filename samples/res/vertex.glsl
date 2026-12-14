#version 330 core
layout (location = 0) in vec3 position;
layout (location = 1) in vec2 texCoord;
layout (location = 2) in vec3 normal;
layout (location = 3) in vec4 tangent;
layout (location = 4) in mat4 instanceMatrix;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;
uniform mat4 lightSpaceMatrix;
uniform mat3 normalMatrix;
uniform bool useInstancing;

out vec2 TexCoord;
out vec3 FragPos;
out vec3 Normal;
out vec4 FragPosLightSpace;
out vec4 Tangent;

void main() {
    mat4 activeModel = useInstancing ? instanceMatrix : model;
    mat3 activeNormalMatrix = useInstancing ? transpose(inverse(mat3(instanceMatrix))) : normalMatrix;
    vec4 worldPos = activeModel * vec4(position, 1.0);
    gl_Position = projection * view * worldPos;
    TexCoord = texCoord;
    FragPos = vec3(worldPos);
    FragPosLightSpace = lightSpaceMatrix * worldPos;
    Normal = activeNormalMatrix * normal;
    Tangent = vec4(normalize(activeNormalMatrix * tangent.xyz), tangent.w);
}