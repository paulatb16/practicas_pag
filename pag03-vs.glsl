#version 410 core

layout (location = 0) in vec3 posicion;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 texCoord;

uniform mat4 u_matrizModel;
uniform mat4 u_matrizView;
uniform mat4 u_matrizProjection;

out salidaVS {
    vec3 posicionV;
    vec3 normalV;
    vec2 texCoordV;
} salida;

void main() {
    mat4 matrizMV = u_matrizView * u_matrizModel;
    salida.posicionV = vec3(matrizMV * vec4(posicion, 1.0));
    salida.normalV = normalize(mat3(transpose(inverse(matrizMV))) * normal);
    salida.texCoordV = texCoord;
    gl_Position = u_matrizProjection * matrizMV * vec4(posicion, 1.0);
}