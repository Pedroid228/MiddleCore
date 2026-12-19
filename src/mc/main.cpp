#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include <cstdlib>
#include <stdio.h>
#include "mc/render/Shader/Shader.h"

void OnFrameBufferSizeChanged(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void ProcessInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(window, true);
	}
}

int main()
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_SAMPLES, 4);

	GLFWwindow* window = glfwCreateWindow(1280, 720, "MiddleCore", nullptr, nullptr);
	if (window == nullptr)
	{
		printf("window was nullptr");
		glfwTerminate();
		return EXIT_FAILURE;
	}

	glfwMakeContextCurrent(window);

	//glEnable(GL_MULTISAMPLE);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		printf("GLAD initialization failed");
		glfwTerminate();
		return EXIT_FAILURE;
	}

	glfwSetFramebufferSizeCallback(window, OnFrameBufferSizeChanged);

	float vertices[] =
	{
		-0.5f, 0.5f, 0.0f, // Left Top
		0.5f, -0.5f, 0.0f, // Right Bottom
		0.5f, 0.5f, 0.0f, // Right Top
		-0.5f,  -0.5f, 0.0f // Left Bottom
	};

	unsigned int indices[] =
	{
		0, 1, 2, // First Triangle
		0, 1, 3 // Second Triangle
	};

	mc::render::Shader shader("assets/shaders/basic.vert", "assets/shaders/basic.frag");

	// 1. VAO - Vertex Array Object
	unsigned int VAO;
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	// 2. VBO - Vertex Buffer Object
	unsigned int VBO;
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	// 3. EBO - Element Buffer Object
	unsigned int EBO;
	glGenBuffers(1, &EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	// 4. Set attribute pointer
	const int attributeSize = 3;
	glVertexAttribPointer(0, attributeSize, GL_FLOAT, GL_FALSE, attributeSize * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	while (!glfwWindowShouldClose(window))
	{
		ProcessInput(window);

		glClearColor(0.051f, 0.067f, 0.090f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shader.ID);

		const int colorLocation = glGetUniformLocation(shader.ID, "ourColor");
		const double t = glfwGetTime();
		const float greenValue = (float)sin(t) / 2.0f + 0.5f;
		glUniform4f(colorLocation, 0.0f, greenValue, 0.0f, 1.0f);

		glBindVertexArray(VAO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return EXIT_SUCCESS;
}
