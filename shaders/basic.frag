#version 330 core

in vec2 texCoord;

out vec4 fragColor;

uniform sampler2D texture1;
uniform sampler2D texture2;
uniform float mixValue;

void main()
{
	fragColor = vec4(mix(texture(texture1, texCoord).rgb, texture(texture2, texCoord).rgb, mixValue), 1.0);
}