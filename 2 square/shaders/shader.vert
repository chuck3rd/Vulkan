#version 450

layout(location = 0) in vec2 positions;
layout(location = 1) in vec3 colors;

layout(location = 0) out vec3 fragment_colors;
	
void main()
{
	gl_Position = vec4(positions, 0.0, 1.0);
	fragment_colors = colors;
}