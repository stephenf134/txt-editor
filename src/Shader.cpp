#include "Shader.hpp"
#include <iostream>


Shader::Shader(const std::string& vertexSrc, const std::string& fragmentSrc) {
   unsigned int vs = compileShader(GL_VERTEX_SHADER, vertexSrc);
   unsigned int fs = compileShader(GL_FRAGMENT_SHADER, fragmentSrc);
   ID = linkProgram(vs, fs);


   glDeleteShader(vs);
   glDeleteShader(fs);
}


void Shader::use() const {
   glUseProgram(ID);
}


unsigned int Shader::compileShader(unsigned int type, const std::string& source) {
   unsigned int shader = glCreateShader(type);
   const char* src = source.c_str();
   glShaderSource(shader, 1, &src, nullptr);
   glCompileShader(shader);


   int success;
   glGetShaderiv(shader, GL_COMPILE_STATUS, &success);


   if (!success) {
      char info[1024];
      glGetShaderInfoLog(shader, 1024, nullptr, info);
      std::cerr << "Shader compile error:\n" << info << "\n";
   }


   return shader;
}


unsigned int Shader::linkProgram(unsigned int vs, unsigned int fs) {
   unsigned int program = glCreateProgram();
   glAttachShader(program, vs);
   glAttachShader(program, fs);
   glLinkProgram(program);


   int success;
   glGetProgramiv(program, GL_LINK_STATUS, &success);


   if (!success) {
      char info[1024];
      glGetProgramInfoLog(program, 1024, nullptr, info);
      std::cerr << "Program link error:\n" << info << "\n";
   }


   return program;
}


void Shader::setBool(const std::string& name, bool value) const {
   glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
}


void Shader::setInt(const std::string& name, int value) const {
   glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}


void Shader::setFloat(const std::string& name, float value) const {
   glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}
