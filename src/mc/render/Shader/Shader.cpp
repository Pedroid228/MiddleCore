#include "Shader.h"
#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include <fstream>

namespace mc::render
{
// Shader
//------------------------------------------------------------------------------------------------------------
Shader::Shader(const mc::Path &vertexPath, const mc::Path &fragmentPath)
{
	unsigned int vertexShader = CreateShader(true, vertexPath);
	unsigned int fragmentShader = CreateShader(false, fragmentPath);
	ID = CreateProgram(vertexShader, fragmentShader);

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}
//------------------------------------------------------------------------------------------------------------
int Shader::CreateShader(bool isVertex, const mc::Path &sourcePath)
{
	// Create Shader
	unsigned int shader;
	GLenum shaderType;
	if (isVertex)
	{
		shaderType = GL_VERTEX_SHADER;
	}
	else
	{
		shaderType = GL_FRAGMENT_SHADER;
	}

	shader = glCreateShader(shaderType);

	// Shader Source
	std::ifstream file(sourcePath.ToNative());
	std::stringstream buffer;
	buffer << file.rdbuf();
	std::string sourceStr = buffer.str();
	const char* shaderSource = sourceStr.c_str();

	glShaderSource(shader, 1, &shaderSource, NULL);
	glCompileShader(shader);

	// Log
	const int infoLogBufferSize = 512;
	int success;
	char infoLog[infoLogBufferSize];
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

	if (success == false)
	{
		glGetShaderInfoLog(shader, infoLogBufferSize, NULL, infoLog);
		// !!! Log
	}

	return shader;
}
//------------------------------------------------------------------------------------------------------------
int Shader::CreateProgram(unsigned int vertexShader, unsigned int fragmentShader)
{
	unsigned int shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	// Log
	const int infoLogBufferSize = 512;
	int success;
	char infoLog[infoLogBufferSize];

	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

	if (success == false)
	{
		glGetProgramInfoLog(shaderProgram, infoLogBufferSize, NULL, infoLog);
		// !!! Log
	}

	return shaderProgram;
}
//------------------------------------------------------------------------------------------------------------
} // namespace mc::render