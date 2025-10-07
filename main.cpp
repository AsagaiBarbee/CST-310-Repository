#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <iostream>

// Simple matrix utilities
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Vertex and Fragment shaders
GLuint LoadShader(const char* vertex_code, const char* fragment_code) {
    GLuint vshader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vshader, 1, &vertex_code, NULL);
    glCompileShader(vshader);
    GLuint fshader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fshader, 1, &fragment_code, NULL);
    glCompileShader(fshader);
    GLuint program = glCreateProgram();
    glAttachShader(program, vshader);
    glAttachShader(program, fshader);
    glLinkProgram(program);
    glDeleteShader(vshader);
    glDeleteShader(fshader);
    return program;
}

const char* vertexShaderSrc = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
uniform mat4 uMVP;
void main(){
    gl_Position = uMVP * vec4(aPos, 1.0);
}
)";

const char* fragmentShaderSrc = R"(
#version 330 core
out vec4 FragColor;
uniform vec3 uColor;
void main(){
    FragColor = vec4(uColor, 1.0);
}
)";

float cubeVerts[] = {
    -0.5,-0.5,-0.5,  0.5,-0.5,-0.5,  0.5, 0.5,-0.5,
     0.5, 0.5,-0.5, -0.5, 0.5,-0.5, -0.5,-0.5,-0.5,
    -0.5,-0.5, 0.5,  0.5,-0.5, 0.5,  0.5, 0.5, 0.5,
     0.5, 0.5, 0.5, -0.5, 0.5, 0.5, -0.5,-0.5, 0.5,
    -0.5, 0.5, 0.5, -0.5, 0.5,-0.5, -0.5,-0.5,-0.5,
    -0.5,-0.5,-0.5, -0.5,-0.5, 0.5, -0.5, 0.5, 0.5,
     0.5, 0.5, 0.5,  0.5, 0.5,-0.5,  0.5,-0.5,-0.5,
     0.5,-0.5,-0.5,  0.5,-0.5, 0.5,  0.5, 0.5, 0.5,
    -0.5,-0.5,-0.5,  0.5,-0.5,-0.5,  0.5,-0.5, 0.5,
     0.5,-0.5, 0.5, -0.5,-0.5, 0.5, -0.5,-0.5,-0.5,
    -0.5, 0.5,-0.5,  0.5, 0.5,-0.5,  0.5, 0.5, 0.5,
     0.5, 0.5, 0.5, -0.5, 0.5, 0.5, -0.5, 0.5,-0.5
};

void drawCube(GLuint program, glm::mat4 mvp, glm::vec3 color) {
    GLuint VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVerts), cubeVerts, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glUseProgram(program);
    glUniformMatrix4fv(glGetUniformLocation(program, "uMVP"), 1, GL_FALSE, glm::value_ptr(mvp));
    glUniform3fv(glGetUniformLocation(program, "uColor"), 1, glm::value_ptr(color));
    glDrawArrays(GL_TRIANGLES, 0, 36);

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "GCU Block Scene", NULL, NULL);
    if (!window) { std::cout << "Failed to open window\\n"; glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    gladLoadGL(glfwGetProcAddress);
    glEnable(GL_DEPTH_TEST);

    GLuint program = LoadShader(vertexShaderSrc, fragmentShaderSrc);
    glm::mat4 proj = glm::perspective(glm::radians(45.0f), 800.0f/600.0f, 0.1f, 100.0f);
    glm::mat4 view = glm::lookAt(glm::vec3(0,5,20), glm::vec3(0,0,0), glm::vec3(0,1,0));

    while(!glfwWindowShouldClose(window)) {
        glClearColor(0.5f,0.8f,1.0f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Ground
        glm::mat4 ground = proj * view * glm::scale(glm::mat4(1.0f), glm::vec3(40,0.2,40));
        drawCube(program, ground, glm::vec3(0.2,0.8,0.3));

        // GCU letters made from cubes
        float baseY = 1.0;
        // G
        for(int x=-3;x<=-2;x++){
            for(int y=0;y<=2;y++){
                if(!(x==-2 && y==0)) {
                    glm::mat4 m = glm::translate(glm::mat4(1.0f), glm::vec3(x*1.2, y+baseY, 0));
                    m = glm::scale(m, glm::vec3(1,1,1));
                    drawCube(program, proj*view*m, glm::vec3(0.31,0.18,0.5));
                }
            }
        }
        // C
        for(int x=0;x<=1;x++){
            for(int y=0;y<=2;y++){
                if(!(x==1 && y==1)){
                    glm::mat4 m = glm::translate(glm::mat4(1.0f), glm::vec3(x*1.2+3, y+baseY, 0));
                    drawCube(program, proj*view*m, glm::vec3(0.31,0.18,0.5));
                }
            }
        }
        // U
        for(int x=3;x<=4;x++){
            for(int y=0;y<=2;y++){
                if(y==0 || x==3 || x==4){
                    glm::mat4 m = glm::translate(glm::mat4(1.0f), glm::vec3(x*1.2+8, y+baseY, 0));
                    drawCube(program, proj*view*m, glm::vec3(0.31,0.18,0.5));
                }
            }
        }

        // Tree trunk
        for(int y=0;y<3;y++){
            glm::mat4 m = glm::translate(glm::mat4(1.0f), glm::vec3(-10, y+1, -5));
            m = glm::scale(m, glm::vec3(1,1,1));
            drawCube(program, proj*view*m, glm::vec3(0.55,0.27,0.07));
        }
        // Tree leaves (3x3x3 cube)
        for(int x=-1;x<=1;x++)
            for(int y=0;y<=2;y++)
                for(int z=-1;z<=1;z++){
                    glm::mat4 m = glm::translate(glm::mat4(1.0f), glm::vec3(-10+x, 4+y, -5+z));
                    drawCube(program, proj*view*m, glm::vec3(0.0,0.6,0.0));
                }

        // Sun
        glm::mat4 sun = glm::translate(glm::mat4(1.0f), glm::vec3(12, 12, -10));
        sun = glm::scale(sun, glm::vec3(3,3,3));
        drawCube(program, proj*view*sun, glm::vec3(1.0,1.0,0.0));

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}
