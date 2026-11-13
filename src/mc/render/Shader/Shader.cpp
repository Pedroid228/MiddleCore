#include "Shader.h"
#include "glad/glad.h"
#include "GLFW/glfw3.h"

namespace mc::render
{
	Shader::Shader(const mc::Path &vertexPath, const mc::Path &fragmentPath)
	{
		unsigned int vertexShader;
		vertexShader = glCreateShader(GL_VERTEX_SHADER);

		std::ifstream file("assets/shaders/basic.vert");
		std::stringstream buffer;
		buffer << file.rdbuf();
		std::string source_str = buffer.str();
		const char* source_chars = source_str.c_str();

		glShaderSource(vertexShader, 1, &source_chars, NULL);
		glCompileShader(vertexShader);

		const int infoLogBufferSize = 512;
		int success;
		char infoLog[infoLogBufferSize];
		glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

		if (success == false)
		{
			glGetShaderInfoLog(vertexShader, infoLogBufferSize, NULL, infoLog);
			// !!! Add log in engine
		}
	}
}