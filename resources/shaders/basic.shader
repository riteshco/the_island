#shader vertex
#version 330 core

layout (location = 0) in vec3 aPos;
// layout (location = 1) in vec3 aColor;
layout (location = 1) in vec2 aTexCoord;

out vec3 ourColor;
out vec2 TexCoord;

// uniform mat4 transform;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    // ourColor = aColor;
    TexCoord = aTexCoord;
}

#shader fragment
#version 330 core

out vec4 Fragcolor;
in vec3 ourColor;
in vec2 TexCoord;
// uniform vec4 ourColor;
uniform sampler2D texture1;



void main() {
    // Fragcolor = vec4(ourColor, 1.0f);
    Fragcolor = texture(texture1, TexCoord);
}