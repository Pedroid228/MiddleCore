#version 330 core

out vec4 ourColor;
layout (location = 0) in vec3 Pos;

void main()
{
    gl_Position = vec4(Pos.x, Pos.y, Pos.z, 1.0);
    ourColor = vec4(1.0, 0.827, 0.933, 1.0);
}
