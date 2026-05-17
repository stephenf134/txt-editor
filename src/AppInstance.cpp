#define __LNX_X11

#include "AppInstance.hpp"
#include "Shader.hpp"
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

#ifdef __LNX_X11
#include <X11/XKBlib.h>
#endif

#ifdef __linux__
const auto FONT = std::string("/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Oblique.ttf");
#elifdef _WIN32
const auto FONT = std::string("C:\\Windows\\Fonts\\arial.ttf")
#endif
AppInstance::AppInstance(const char *title) {
   init_caps_lock_();
   std::cout << "Initialized caps lock" << std::endl;
   if (!glfwInit()) {
      glfwTerminate();
      throw std::runtime_error("Failed to initialize GLFW");
      std::exit(EXIT_FAILURE);
      return;
   }
   WindowTitle = title;
   glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
   glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
   glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
   Window = glfwCreateWindow(800, 600, WindowTitle.c_str(), nullptr, nullptr);
   if (!Window) {
      glfwTerminate();
      throw std::runtime_error("Failed to create GLFW window");
      std::exit(EXIT_FAILURE);
      return;
   }
   glfwMakeContextCurrent(Window);
   glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);


   if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
      throw std::runtime_error("Failed to initialize GLAD");
      std::exit(EXIT_FAILURE);
      return;
   }
   glViewport(0, 0, 800, 600);
   glEnable(GL_DEPTH_TEST);
   glEnable(GL_BLEND);
   glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


   if (FT_Init_FreeType(&Library)) {
      throw std::runtime_error("Failed to initialize FreeType");
      std::exit(EXIT_FAILURE);
      return;
   }
   std::cout << "Initialized FreeType" << std::endl;


   if (FT_New_Face(Library, FONT.c_str(), 0, &Face)) {
      throw std::runtime_error("Failed to load font");
      std::exit(EXIT_FAILURE);
      return;
   };


   FT_Set_Pixel_Sizes(Face, 0, 48);


   if (FT_Load_Char(Face, 'A', FT_LOAD_RENDER)) {
      throw std::runtime_error("Failed to load character");
      std::exit(EXIT_FAILURE);
      return;
   }


   glPixelStorei(GL_UNPACK_ALIGNMENT, 1);


   for (u_char c = 0; c < 128; c++) {
      if (FT_Load_Char(Face, c, FT_LOAD_RENDER)) {
         throw std::runtime_error("Failed to load character");
         std::exit(EXIT_FAILURE);
      }
      GLuint tex;
      glGenTextures(1, &tex);
      glBindTexture(GL_TEXTURE_2D, tex);
      glTexImage2D(
         GL_TEXTURE_2D, 0, GL_RED,
         Face->glyph->bitmap.width,
         Face->glyph->bitmap.rows,
         0,
         GL_RED,
         GL_UNSIGNED_BYTE,
         Face->glyph->bitmap.buffer);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
      // now store character for later use
      FTChar character = {
         tex,
         glm::ivec2(Face->glyph->bitmap.width, Face->glyph->bitmap.rows),
         glm::ivec2(Face->glyph->bitmap_left, Face->glyph->bitmap_top),
         (GLuint)Face->glyph->advance.x
      };
      Chars.insert(std::pair<char, FTChar>(c, character));
   }
   FT_Done_Face(Face);
   FT_Done_FreeType(Library);


   //buffer objects
   glGenVertexArrays(1, &VAO);
   glGenBuffers(1, &VBO);
   glBindVertexArray(VAO);
   glBindBuffer(GL_ARRAY_BUFFER, VBO);
   glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
   glEnableVertexAttribArray(0);
   glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
   glBindBuffer(GL_ARRAY_BUFFER, 0);
   glBindVertexArray(0);
}


bool AppInstance::ShouldClose() const {
   return glfwWindowShouldClose(Window);
}


void AppInstance::RenderText(Shader &s, std::string text, float x, float y, float scale, glm::vec3 color)
{
   // activate the corresponding render state
   s.use();
   glUniform3f(glGetUniformLocation(s.ID, "textColor"), color.x, color.y, color.z);
   glActiveTexture(GL_TEXTURE0);
   glBindVertexArray(VAO);


   // iterate through all characters
   std::string::const_iterator c;
   for (c = text.begin(); c != text.end(); c++)
   {
      FTChar ch = Chars[*c];


      float xpos = x + ch.Bearing.x * scale;
      float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;


      float w = ch.Size.x * scale;
      float h = ch.Size.y * scale;
      // update VBO for each character
      float vertices[6][4] = {
         { xpos,     ypos + h,   0.0f, 0.0f },
         { xpos,     ypos,       0.0f, 1.0f },
         { xpos + w, ypos,       1.0f, 1.0f },


         { xpos,     ypos + h,   0.0f, 0.0f },
         { xpos + w, ypos,       1.0f, 1.0f },
         { xpos + w, ypos + h,   1.0f, 0.0f }
      };
      // render glyph texture over quad
      glBindTexture(GL_TEXTURE_2D, ch.TextureID);
      // update content of VBO memory
      glBindBuffer(GL_ARRAY_BUFFER, VBO);
      glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
      glBindBuffer(GL_ARRAY_BUFFER, 0);
      // render quad
      glDrawArrays(GL_TRIANGLES, 0, 6);
      // now advance cursors for the next glyph (note that advance is number of 1/64 pixels)
      x += (ch.Advance >> 6) * scale; // bitshift by 6 to get value in pixels (2^6 = 64)
   }
   glBindVertexArray(0);
   glBindTexture(GL_TEXTURE_2D, 0);
}


void AppInstance::RenderTextWithWidth(Shader &s, std::string text, float x, float y, float width, glm::vec3 color) {
   float scale = width / GetTextWidth(text, 1.0f);
   RenderText(s, text, x, y, scale, color);
}


float AppInstance::GetTextWidth(const std::string& text, float scale)
{
   float x = 0.0f;


   float minX = 0.0f;
   float maxX = 0.0f;


   for (char c : text)
   {
      const FTChar& ch = Chars[c];


      float xpos = x + ch.Bearing.x * scale;
      float w = ch.Size.x * scale;


      minX = std::min(minX, xpos);
      maxX = std::max(maxX, xpos + w);


      x += (ch.Advance >> 6) * scale;
   }


   return maxX - minX;
}

void AppInstance::RenderLikeTerm(Shader &text_shader, const std::string &text, glm::ivec2 cursor, glm::ivec2 char_res) {
   constexpr float screen_w = 800.0f;
   constexpr float screen_h = 600.0f;
   int rows = char_res.x;
   int cols = char_res.y;
   int row = cursor.x;
   int col = cursor.y;
   float cell_w = screen_w / static_cast<float>(cols);
   float cell_h = screen_h / static_cast<float>(rows);
   const FTChar& ftch_ref = Chars['M'];
   float glyph_w = static_cast<float>(ftch_ref.Advance >> 6);
   float glyph_h = 48.0f;
   float scale = std::min(cell_w / glyph_w, cell_h / glyph_h);
   for (char c : text) {
      if (c == '\n') {
         row++;
         col = 0;
         continue;
      }

      if (col >= cols) {
         row++;
         col = 0;
      }

      if (row >= rows) {
         break;
      }

      float x = col * cell_w;
      float cell_top = screen_h - static_cast<float>(row + 1) * cell_h;
      float baseline = cell_top + ftch_ref.Bearing.y * scale - 2.0f;

      RenderText(text_shader, std::string(1, c), x, baseline, scale, glm::vec3(0.1f, 0.99f, 0.1f));
      col++;
   }
}

void AppInstance::init_caps_lock_() {
#ifdef   _WIN32
   if (GetKeyState(VK_CAPITAL) & 0x1) {
      caps_lock_ = true;
      return;
   }
   caps_lock_ = false;
#elifdef __linux__
#ifdef __LNX_X11
   Display* display = XOpenDisplay(nullptr);
   if (!display) {
      throw std::runtime_error("Failed to open display thru x11");
      return;
   }
   unsigned int state;
   XkbGetIndicatorState(display, XkbUseCoreKbd, &state);
   bool is_caps_on = (state & 0x01);
   std::cout << "DEBUG: iscapson: " << int(is_caps_on) << std::endl;

   if (is_caps_on) {
      caps_lock_ = true;
      return;
   }

   caps_lock_ = false;
   return;
#elifndef __LNX_X11
   throw std::runtime_error("Unsupported windowing system");
#endif
#elifndef __linux__
   throw std::runtime_error("Unsupported operating system");
#endif
}

void AppInstance::set_caps_lock(bool _bval) {
   this->caps_lock_ = _bval;
}

[[nodiscard]] bool AppInstance::caps_lock() const {
   return caps_lock_;
}
