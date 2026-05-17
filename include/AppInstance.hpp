#pragma once

#include <iostream>
#include <string>
#include <map>
#include <cstdlib>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>


#include "Shader.hpp"


#include <ft2build.h>
#include FT_FREETYPE_H


struct FTChar {
   unsigned int TextureID;
   glm::ivec2 Size;
   glm::ivec2 Bearing;
   unsigned int Advance;
};


class AppInstance {
   bool caps_lock_;
public:
   FT_Library Library;
   FT_Face Face;
   GLFWwindow* Window;
   std::string WindowTitle;
   std::map<char, FTChar> Chars;
      GLuint VAO, VBO;


   AppInstance(const char* title);

private:
   void init_caps_lock_();
public:
   void set_caps_lock(bool);
   [[nodiscard]] bool caps_lock() const;


   [[nodiscard]] bool ShouldClose() const;
   // Text Rendering
   void RenderText(Shader &s, std::string text, float x, float y, float scale, glm::vec3 color);
   float GetTextWidth(const std::string& text, float scale);
   void RenderTextWithWidth(Shader &s, std::string text, float x, float y, float width, glm::vec3 color);
   void RenderLikeTerm(Shader& text_shader, const std::string& text,
    glm::ivec2 cursor, glm::ivec2 char_res);
};
