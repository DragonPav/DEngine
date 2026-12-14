#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <memory>
#include "Program.h"
#include "Object3D.h"
#include "ObjectInstance.h"
#include "Camera.h"
#include "ObjectCreator.h"
#include "Input.h"
#include "CameraControlOrbital.h"
GLFWwindow* window = nullptr;
int main() {
	//--GLFW INIT--
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
	window = glfwCreateWindow(1080, 720, "obj_loading", nullptr, nullptr);
	if (window == nullptr) {
		std::cout << "Failed to create window" << std::endl;
		glfwTerminate();
		return 1;
	}
	glfwMakeContextCurrent(window);
	glewExperimental = GL_TRUE;
	if (glewInit() != GLEW_OK) {
		std::cout << "Failed to initialize GLEW" << std::endl;
		return 2;
	}
	//--SHADERS--
	//-Main
	std::ifstream vertex("res\\vertex.glsl");
	std::ifstream fragment("res\\fragment.glsl");
	Shader vert(&vertex, Shader::Type::Vertex);
	vert.compile();
	Shader frag(&fragment, Shader::Type::Fragment);
	frag.compile();
	Program program(&vert, &frag);
	if (!program.link()) {
		return 3;
	}
	glUseProgram(program.getId());
	//--LIGHT--
	Lighting li(Vector3(0.5f, 2, 2), &program);
	Vector3 dir = li.dirLight.getDirection();
	dir.setX(1.0f);
	dir.setY(-2.0f);
	dir.setZ(-1.0f);
	//--CAMERA--
	RenderUtils re(&program, &li, window);
	int width, height;
	glfwGetFramebufferSize(window, &width, &height);
	glViewport(0, 0, width, height);
	Camera cam(&re);
	cam.setCameraPos(Vector3(0.5f, 2, 2));
	cam.lookAt(Vector3(0, 0, 0));
	//--OBJECTS--
	Texture tex({0, 0xff, 0, 0xff}, &program, Texture::Config());
	std::ifstream monkey_file("res\\monkey.obj");
	std::unique_ptr<Object3D> box = ObjectCreator::createFromOBJ(&monkey_file, Vector3(0, 0, 0), &cam, &tex);
	std::unique_ptr<ObjectInstance> instance = std::make_unique<ObjectInstance>(&cam, &re, &tex);
	instance->initFrom(std::move(box), 10, true);
	int j = 0;
	for (int i = 0; i < 10; ++i) {
		j++;
		glm::mat4 mat = glm::translate(glm::mat4(1.0f), glm::vec3(i * 2.0f, 0.0f, j));
		instance->addInstance(mat);
	}
	cam.perspective(80, (float) width / (float) height, 0.1f, 100.0f);
	//--INPUT--
	Input input(window);
	input.addKeyboardCallback([](int key, int action) {
		if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
			glfwSetWindowShouldClose(window, GLFW_TRUE);
		}
	});
	CameraControlOrbital cc(&input);
	cam.setCameraControl(&cc);
	glEnable(GL_DEPTH_TEST);
	while (!glfwWindowShouldClose(window)) {
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		instance->begin();
		instance->render(&program, false);

		cam.updateFrustum();
		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	return 0;
}