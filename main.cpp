#include <iostream>
#include <GLFW/glfw3.h>
#include <math.h>

GLFWwindow* StartGLFW();


float screenWidth = 800.0f;
float screenHeight = 600.0f;

int main() {

	GLFWwindow* window = StartGLFW();

	float centerX = screenWidth / 2.0f;
	float centerY = screenHeight / 2.0f;

	float radius = 50.0f;

	int res = 100;

	while (!glfwWindowShouldClose(window)) {
		glClear(GL_COLOR_BUFFER_BIT);


		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
			if (centerY < screenHeight){
				centerY = centerY + 1.0f;
			}
		}
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
			if (centerX > 0) {
				centerX = centerX - 1.0f;
			}
		}
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
			if (centerY > 0) {
				centerY = centerY - 1.0f;
			}
		}
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
			if (centerX < screenWidth) {
				centerX = centerX + 1.0f;
			}
		}



		glBegin(GL_TRIANGLE_FAN);
		glVertex2d(centerX, centerY);

		for (int i = 0; i <= res; ++i) {
			float angle = 2.0f * 3.14159273 * (static_cast<float>(i) / res);
			
			float x = centerX + cos(angle) * radius;
			float y = centerY + sin(angle) * radius;

			glVertex2d(x, y);
		}

		glEnd();


		glfwSwapBuffers(window);
		glfwPollEvents();
	}

}


GLFWwindow* StartGLFW() {
	if (!glfwInit()) {
		std::cerr << "Impossible de lancer GLFW, panic !!!" << std::endl;
		return nullptr;
	}

	GLFWwindow* window = glfwCreateWindow(800, 600, "Test", NULL, NULL);
	glfwMakeContextCurrent(window);

	glViewport(0, 0, 800, 600);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, 800, 0, 600, -1, 1);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	return window;
}