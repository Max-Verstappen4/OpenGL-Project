#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <math.h>
#include <cmath>
#include <vector>

#define COTE_CERCLE 100
#define RADIUS 0.15f
#define MASSE 50

GLFWwindow* StartGLFW();
class rond;



float screenWidth = 800.0f;
float screenHeight = 800.0f;

// Vertex Shader source code
const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec2 aPos;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x, aPos.y, 0.0, 1.0);\n"
"}\0";
//Fragment Shader source code
const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(1.0f, 1.0f, 1.0f, 1.0f);\n"
"}\n\0";




int main() {
	
	
	GLFWwindow* window = StartGLFW();
	
	gladLoadGL();

	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertexShader);

	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);


	GLuint shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	GLfloat vertices[(COTE_CERCLE + 1) * 2];
	GLuint indices[COTE_CERCLE * 3];
	//1 gauche 2 droite
	int dernierPresser = 0;



	

	vertices[0] = 0.0f;
	vertices[1] = 0.0f;

	for (int i = 0; i < COTE_CERCLE; i++) {
		float angle = 2.0f * 3.14159273 * (static_cast<float>(i) / COTE_CERCLE);

		vertices[(i + 1) * 2 + 0] = vertices[0] + cos(angle) * RADIUS;
		vertices[(i + 1) * 2 + 1] = vertices[1] + sin(angle) * RADIUS;
		std::cout << vertices[(i + 1) * 2 + 0] << " " << vertices[(i + 1) * 2 + 1] << std::endl;
	}

	

	for (int i = 0; i < COTE_CERCLE; i++) {
		indices[i * 3] = 0;
		indices[i * 3 + 1] = i + 1;
		indices[i * 3 + 2] = (i + 1) % COTE_CERCLE + 1;
	}

	GLuint VBO, VAO, EBO;

	
	float comptSaut = 0.0f;

	std::vector<float> velocite = {0.0f, 0.0f};

	glGenVertexArrays(1, &VAO);
	

	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glVertexAttribPointer(0,2,GL_FLOAT, GL_FALSE, 2*sizeof(GLfloat),(void*)0);

	glEnableVertexAttribArray(0);


	while (!glfwWindowShouldClose(window)) {
		glClear(GL_COLOR_BUFFER_BIT);

		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS && comptSaut == 0.0) {
			velocite[1] = 0.003;
			vertices[1] += velocite[1];
			comptSaut += 0.1;
				
			for (int i = 0; i < COTE_CERCLE; i++) {
				float angle = 2.0f * 3.14159273 * (static_cast<float>(i) / COTE_CERCLE);

				vertices[(i + 1) * 2 + 0] = vertices[0] + cos(angle) * RADIUS;
				vertices[(i + 1) * 2 + 1] = vertices[1] + sin(angle) * RADIUS;
			}
			velocite[1] = 0;
		}
		
		else {

			//descente avec velocite
			if (vertices[151] > -1 && comptSaut > 0.24) {
				velocite[1] -= 0.00000981;
				vertices[1] += velocite[1];
				for (int i = 0; i < COTE_CERCLE; i++) {
					float angle = 2.0f * 3.14159273 * (static_cast<float>(i) / COTE_CERCLE);

					vertices[(i + 1) * 2 + 0] = vertices[0] + cos(angle) * RADIUS;
					vertices[(i + 1) * 2 + 1] = vertices[1] + sin(angle) * RADIUS;
				}
			}

			//montee avec velocite
			else if (vertices[151] > -1 && comptSaut > 0.0) {
				velocite[1] += 0.002;
				comptSaut += 0.1;
				
				vertices[1] += velocite[1];
				for (int i = 0; i < COTE_CERCLE; i++) {
					float angle = 2.0f * 3.14159273 * (static_cast<float>(i) / COTE_CERCLE);

					vertices[(i + 1) * 2 + 0] = vertices[0] + cos(angle) * RADIUS;
					vertices[(i + 1) * 2 + 1] = vertices[1] + sin(angle) * RADIUS;
				}
			}

			//cas de base
			else if (vertices[151] > -1 && comptSaut == 0.0) {
				velocite[1] += 0.00000981;
				vertices[1] -= velocite[1];
				for (int i = 0; i < COTE_CERCLE; i++) {
					float angle = 2.0f * 3.14159273 * (static_cast<float>(i) / COTE_CERCLE);

					vertices[(i + 1) * 2 + 0] = vertices[0] + cos(angle) * RADIUS;
					vertices[(i + 1) * 2 + 1] = vertices[1] + sin(angle) * RADIUS;
				}
			}

			//reset de saut
			else if(comptSaut > 0.0){
				comptSaut = 0.0;
				velocite[1] = 0.0;
			}

			
		}
		
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
			if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
				if (vertices[100] > -1) {

					if (velocite[0] >= -0.0009f || velocite[0] == 0.0) {
						if (dernierPresser == 1) {
							velocite[0] = 0.0f;
						}
						else {
							velocite[0] -= 0.000001f;
						}
						dernierPresser = 2;
					}
					vertices[0] += velocite[0];
					for (int i = 0; i < COTE_CERCLE; i++) {
						float angle = 2.0f * 3.14159273 * (static_cast<float>(i) / COTE_CERCLE);

						vertices[(i + 1) * 2 + 0] = vertices[0] + cos(angle) * RADIUS;
						vertices[(i + 1) * 2 + 1] = vertices[1] + sin(angle) * RADIUS;
					}

				}
			}
			if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
				if (vertices[2] < 1) {

					if (velocite[0] <= 0.0009f || velocite[0] == 0.0) {
						if (dernierPresser == 2) {
							velocite[0] = 0.0f;
						}
						else {
							velocite[0] += 0.000001f;
						}
						dernierPresser = 1;
					}
					vertices[0] += velocite[0];
					for (int i = 0; i < COTE_CERCLE; i++) {
						float angle = 2.0f * 3.14159273 * (static_cast<float>(i) / COTE_CERCLE);

						vertices[(i + 1) * 2 + 0] = vertices[0] + cos(angle) * RADIUS;
						vertices[(i + 1) * 2 + 1] = vertices[1] + sin(angle) * RADIUS;
					}

				}
			}
		}
		else if(velocite[0] != 0.0f && vertices[2] < 1 && vertices[100] > -1) {
			if (velocite[0] < 0.0f) {
				velocite[0] += 0.000001f;
			}
			else {
				velocite[0] -= 0.000001f;
			}
			vertices[0] += velocite[0];
			for (int i = 0; i < COTE_CERCLE; i++) {
				float angle = 2.0f * 3.14159273 * (static_cast<float>(i) / COTE_CERCLE);

				vertices[(i + 1) * 2 + 0] = vertices[0] + cos(angle) * RADIUS;
				vertices[(i + 1) * 2 + 1] = vertices[1] + sin(angle) * RADIUS;
			}
		}
		
		 
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shaderProgram);
		
		glBindVertexArray(VAO);

		glDrawElements(GL_TRIANGLES, COTE_CERCLE * 3, GL_UNSIGNED_INT, 0);

		

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

}


GLFWwindow* StartGLFW() {
	if (!glfwInit()) {
		std::cerr << "Fentre pas ouverte Erreur : PANIC ! " << std::endl;
		glfwTerminate();
		exit(EXIT_FAILURE);
	}
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window;
	window = glfwCreateWindow(screenWidth,screenHeight,"Test", NULL, NULL);

	if (!window) {
		std::cerr << "Fenetre pas ouverte Erreur : PANIC ! " << std::endl;
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	glfwMakeContextCurrent(window);
	return window;

}

class rond {

public:
	GLfloat vertices[(COTE_CERCLE + 1) * 2];
	GLuint indices[COTE_CERCLE * 3];
	std::vector<float> momentum = { 0.0f, 0.0f };
	int dernierPresser = 0;
	float compteSaut = 0.0f;

	void initVert(float x, float y) {
		vertices[0] = x;
		vertices[1] = y;
		for (int i = 0; i < COTE_CERCLE; i++) {
			float angle = 2.0f * 3.14159273 * (static_cast<float>(i) / COTE_CERCLE);

			vertices[(i + 1) * 2 + 0] = vertices[0] + cos(angle) * RADIUS;
			vertices[(i + 1) * 2 + 1] = vertices[1] + sin(angle) * RADIUS;
			std::cout << vertices[(i + 1) * 2 + 0] << " " << vertices[(i + 1) * 2 + 1] << std::endl;
		}
	}

	void initInd() {
		for (int i = 0; i < COTE_CERCLE; i++) {
			indices[i * 3] = 0;
			indices[i * 3 + 1] = i + 1;
			indices[i * 3 + 2] = (i + 1) % COTE_CERCLE + 1;
		}
	}

	void genVert() {

		for (int i = 0; i < COTE_CERCLE; i++) {
			float angle = 2.0f * 3.14159273 * (static_cast<float>(i) / COTE_CERCLE);

			vertices[(i + 1) * 2 + 0] = vertices[0] + cos(angle) * RADIUS;
			vertices[(i + 1) * 2 + 1] = vertices[1] + sin(angle) * RADIUS;
			std::cout << vertices[(i + 1) * 2 + 0] << " " << vertices[(i + 1) * 2 + 1] << std::endl;
		}
	}

	void deplacementDroit() {
		if (momentum[0] <= 0.0009f || momentum[0] == 0.0) {
			if (dernierPresser == 2) {
				momentum[0] = 0.0f;
			}
			else {
				momentum[0] += 0.000001f;
			}
			dernierPresser = 1;
		}
		vertices[0] += momentum[0];
		this->genVert();
	}
	void deplacmentGauche() {
		if (momentum[0] <= 0.0009f || momentum[0] == 0.0) {
			if (dernierPresser == 1) {
				momentum[0] = 0.0f;
			}
			else {
				momentum[0] -= 0.000001f;
			}
			dernierPresser = 2;
		}
		vertices[0] += momentum[0];
		this->genVert();
	}

	void deplacmentHaut() {
		momentum[1] = 0.003;
		vertices[1] += momentum[1];
		compteSaut += 0.1;
		genVert();
	}

	void desente() {
		if (vertices[151] > -1 && compteSaut > 0.24) {
			momentum[1] -= 0.00000981;
			vertices[1] += momentum[1];
			this->genVert();
		}

		//montee avec velocite
		else if (vertices[151] > -1 && compteSaut > 0.0) {
			momentum[1] += 0.002;
			compteSaut += 0.1;

			vertices[1] += momentum[1];
			this->genVert();
		}

		//cas de base
		else if (vertices[151] > -1 && compteSaut == 0.0) {
			momentum[1] += 0.00000981;
			vertices[1] -= momentum[1];
			this->genVert();
		}

		//reset de saut
		else if (compteSaut > 0.0) {
			compteSaut = 0.0;
			momentum[1] = 0.0;
		}
		
	}

	GLfloat* getVert() {
		return vertices;
	}

	GLuint* getInd() {
		return indices;
	}

};
