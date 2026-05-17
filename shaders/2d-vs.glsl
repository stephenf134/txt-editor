#version 330 core
layout(location = 0) in vec2 aPos;


uniform mat4 projection;
uniform float u_angle;
uniform mat4 model;


void main() {
   float c = cos(u_angle);
   float s = sin(u_angle);


   mat4 rot = mat4(
   c, -s, 0.0, 0.0,
   s,  c, 0.0, 0.0,
   0.0,0.0,1.0, 0.0,
   0.0,0.0,0.0, 1.0
   );


   gl_Position = projection * model * vec4(aPos, 0.0, 1.0);
}
