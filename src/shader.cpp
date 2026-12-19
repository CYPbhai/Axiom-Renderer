#include <glad/glad.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include "shader.h"

Shader::Shader(const std::string& vertexFilePath, const std::string& fragmentFilePath)
	:programID{ 0 }, vertexPath{ vertexFilePath }, fragmentPath{ fragmentFilePath }
{
	programID = LoadShaderProgram(vertexFilePath, fragmentFilePath);
}

Shader::~Shader()
{
	glDeleteProgram(programID);
}

std::string Shader::ReadTextFile(const std::string& path)
{
	std::ifstream infStream{ path, std::ios::in };
	if (!infStream)
	{
		std::cerr << "Could not open the file at: " << path << "\n";
		return {};
	}
	std::stringstream buffer{};
	buffer << infStream.rdbuf();
	return buffer.str();
}

unsigned int Shader::CreateShaderProgram(const char* vertexSource, const char* fragmentSource)
{
	unsigned int vertexShader, fragmentShader;
	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexSource, NULL);
	glCompileShader(vertexShader);

	int success;
	char infoLog[512];
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cerr << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
	glCompileShader(fragmentShader);

	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
		std::cerr << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	unsigned int shaderProgram;
	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
		std::cerr << "ERROR::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
	}

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	return shaderProgram;
}

unsigned int Shader::LoadShaderProgram(const std::string& vertexShaderPath, const std::string& fragmentShaderPath)
{
	std::string vertexSource = ReadTextFile(vertexShaderPath);
	std::string fragmentSource = ReadTextFile(fragmentShaderPath);
	return CreateShaderProgram(vertexSource.c_str(), fragmentSource.c_str());
}

void Shader::use() const
{
	glUseProgram(programID);
}

void Shader::setFloat(const std::string& name, float value) const
{
	glUniform1f(glGetUniformLocation(programID, name.c_str()), value);
}

void Shader::setInt(const std::string& name, int value) const
{
	glUniform1i(glGetUniformLocation(programID, name.c_str()), value);
}

void Shader::setVec3(const std::string& name, float x, float y, float z) const
{
	glUniform3f(glGetUniformLocation(programID, name.c_str()), x, y, z);
}
