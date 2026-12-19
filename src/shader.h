#pragma once
#include <string>

class Shader
{
private:
	unsigned int programID;

	std::string vertexPath;
	std::string fragmentPath;

	std::string ReadTextFile(const std::string& path);
	unsigned int CreateShaderProgram(const char* vertexSource, const char* fragmentSource);
	unsigned int LoadShaderProgram(const std::string& vertexShaderPath, const std::string& fragmentShaderPath);
public:
	Shader(const std::string& vertexFilePath, const std::string& fragmentFilePath);
	~Shader();
	Shader(const Shader&) = delete;
	Shader& operator=(const Shader&) = delete;
	void use() const;
	void setFloat(const std::string& name, float value) const;
	void setInt(const std::string& name, int value) const;
	void setVec3(const std::string& name, float x, float y, float z) const;
};