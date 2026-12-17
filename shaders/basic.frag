#version 330 core

in vec3 vertexColor;

out vec4 FragColor;

uniform vec3 uniformColor;
uniform float mixValue;

void main()
{
	FragColor = vec4(mix(vertexColor, uniformColor, mixValue), 1);
}