#include "Mesh2D.hpp"


#include <iostream>
#include <ostream>


Mesh2D::Mesh2D(std::vector<glm::vec2>& vertices, std::vector<GLuint>& indices) {
   Vertices = vertices;
   Indices = indices;
   BufObjectSetup();
}


Mesh2D Mesh2D::Make2DRect(glm::vec2 origin, glm::vec2 dim) {
   std::vector<glm::vec2> v = {
      {origin.x, origin.y},
      {origin.x + dim.x, origin.y},
       {origin.x + dim.x, origin.y + dim.y},
       {origin.x, origin.y + dim.y}
   };
   std::vector<GLuint> i = {
       0,1,2, 2,3,0
   };
   return Mesh2D(v, i);
}


void Mesh2D::BufObjectSetup() {
   glGenVertexArrays(1, &VAO);
   glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);


   glBindVertexArray(VAO);


   glBindBuffer(GL_ARRAY_BUFFER, VBO);
   glBufferData(GL_ARRAY_BUFFER, 2 * sizeof(float) * Vertices.size(), Vertices.data(), GL_STATIC_DRAW);


   glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
   glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * Indices.size(), Indices.data(), GL_STATIC_DRAW);


   glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), 0);
   glEnableVertexAttribArray(0);


   glBindVertexArray(0);
}


void Mesh2D::UpdateBufObjs() {
   glDeleteVertexArrays(1, &VAO);
   glDeleteBuffers(1, &VBO);
   glDeleteBuffers(1, &EBO);
   BufObjectSetup();
}
void Mesh2D::DeleteBufObjs() {
   glDeleteVertexArrays(1, &VAO);
   glDeleteBuffers(1, &VBO);
   glDeleteBuffers(1, &EBO);
}


void Mesh2D::draw() {
   glBindVertexArray(VAO);
   // std::cout << "vao" << VAO << std::endl;
   glDrawElements(GL_TRIANGLES, (GLsizei)Indices.size(), GL_UNSIGNED_INT, 0);
   glBindVertexArray(0);
}


void Mesh2D::Translate(glm::vec2 diff) {
   for (auto& v : Vertices) {
      v.x += diff.x;
      v.y += diff.y;
   }
   UpdateBufObjs();
}


void Mesh2D::ScaleAsQuad(float factor) {
   glm::vec2 dim = Vertices[2] - Vertices[0];
   DeleteBufObjs();
   *this = Mesh2D::Make2DRect(Vertices[0], dim * factor);
}
