#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>

void framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

std::string ReadTextFile(const std::string& path)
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

unsigned int CreateShaderProgram(const char* vertexSource, const char* fragmentSource)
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

unsigned int LoadShaderProgram(const std::string& vertexShaderPath, const std::string& fragmentShaderPath)
{
	std::string vertexSource = ReadTextFile(vertexShaderPath);
	std::string fragmentSource = ReadTextFile(fragmentShaderPath);
	return CreateShaderProgram(vertexSource.c_str(), fragmentSource.c_str());
}

int main()
{
	if (!glfwInit())
	{
		std::cerr << "Failed to initialize GLFW.\n";
		return -1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(1280, 720, "AxiomRenderer", nullptr, nullptr);

	if (!window)
	{
		std::cerr << "Failed to create window.\n";
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cerr << "Failed to load GLAD.\n";
		return -1;
	}

	float vertices[] =
	{
		// position			// color
		-0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom - left
		-0.5f,  0.5f, 0.0f, 0.0f, 1.0f, 0.0f, // top - left
		 0.5f,  0.5f, 0.0f,	0.0f, 0.0f, 1.0f, // top - right
		 0.5f, -0.5f, 0.0f,	0.0f, 1.0f, 1.0f// bottom - right
	};

	unsigned int indices[] =
	{
		0, 1, 2, // first triangle
		3, 0, 2 // second triangle
	};

	unsigned int VAO, VBO, EBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(0));
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);

	unsigned int shaderProgram = LoadShaderProgram("shaders/basic.vert", "shaders/basic.frag");

	// Wireframe mode
	// glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	int uniformColorLocation = glGetUniformLocation(shaderProgram, "uniformColor");
	int mixValueLocation = glGetUniformLocation(shaderProgram, "mixValue");

	while (!glfwWindowShouldClose(window))
	{
		glClearColor(0.1f, 0.12f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		float timeValue = glfwGetTime();
		float r = (sin(timeValue) / 2.0f) + 0.5f;
		float g = (cos(timeValue) / 2.0f) + 0.5f;
		float b = (sin(timeValue + 2.0f) / 2) + 0.5f;

		float mixValue = (cos(timeValue + 2.0f) / 2) + 0.5f;
		
		glUseProgram(shaderProgram);
		glUniform3f(uniformColorLocation, r, g, b);
		glUniform1f(mixValueLocation, mixValue);
		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glDeleteProgram(shaderProgram);
	glDeleteBuffers(1, &EBO);
	glDeleteBuffers(1, &VBO);
	glDeleteVertexArrays(1, &VAO);
	glfwTerminate();
	return 0;
}