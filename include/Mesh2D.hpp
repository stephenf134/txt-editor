#pragma once


#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>


#include <vector>


class Mesh2D {
public:
   std::vector<glm::vec2> Vertices;
   std::vector<GLuint> Indices;
   GLuint VAO, VBO, EBO;
   Mesh2D(std::vector<glm::vec2>& vertices, std::vector<GLuint>& indices);
   void BufObjectSetup();
   void draw();
   void UpdateBufObjs();
   void DeleteBufObjs();
   void Translate(glm::vec2 diff);
   void ScaleAsQuad(float factor);


   static Mesh2D Make2DRect(glm::vec2 origin, glm::vec2 dim);
};
