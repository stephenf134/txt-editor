#pragma once
#include <string>
#include <glad/glad.h>


class Shader {
public:
   unsigned int ID;


   Shader(const std::string& vertexSrc, const std::string& fragmentSrc);


   void use() const;


   void setBool(const std::string& name, bool value) const;
   void setInt(const std::string& name, int value) const;
   void setFloat(const std::string& name, float value) const;


private:
   static unsigned int compileShader(unsigned int type, const std::string& source);
   static unsigned int linkProgram(unsigned int vs, unsigned int fs);
};
