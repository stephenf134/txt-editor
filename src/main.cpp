#include <iostream>
#include <random>
#include <cstdlib>
#include "AppInstance.hpp"
#include "Shader.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include "Mesh2D.hpp"
#include <cmath>
#include <numbers>
#include <iomanip>
#include <array>
#include <unistd.h>
#include <cstdio>
#include <filesystem>
#include <unistd.h>
#include <pwd.h>

auto app_root_dir = std::filesystem::path();
std::filesystem::path find_root_dir(int argc, char** _argv);
glm::mat4 projection = glm::ortho(0.0f, 800.0f, 0.0f, 600.0f);
auto toggle_cursor = true;

std::vector<std::string> inp{std::string()};
int inp_index = 0;

std::string load_file(const char* path);
static bool key_is_pressed_subcallback(int key, int action, int desired_key);
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
;
AppInstance* app;
float txt_scale = 1.0f;
glm::ivec2 txt_res = { 6, 20 };
glm::vec2 txt_pos = glm::vec2(50, 100);
int main(int argc, char** argv) {
    std::string thisfilename = "Untitled.txt";
    find_root_dir(argc, argv);
    app = new AppInstance("stephenf134/txt-editor");
    glfwSetInputMode(app->Window, GLFW_LOCK_KEY_MODS, GLFW_TRUE);
    glfwSetKeyCallback(app->Window, key_callback);
    glfwSetMouseButtonCallback(app->Window, mouse_button_callback);
    glDisable(GL_DEPTH_TEST);

    std::cout << "loading text shader..." << std::endl;
    Shader txt_shader(load_file("/home/stephen/.local/share/stef477/IntVars/shaders/txt-vs.glsl"), load_file("/home/stephen/.local/share/stef477/IntVars/shaders/txt-fs.glsl")); 
    txt_shader.use();
    glUniformMatrix4fv(glGetUniformLocation(txt_shader.ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

    while (!app->ShouldClose()) {
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        std::stringstream ss;
        ss << "file: " << thisfilename;
        app->RenderTextWithWidth(txt_shader, ss.str(), 549.0f, 574.0f, 250.0f, glm::vec3(0.1f, 0.8f, 0.1f));
        // app->RenderText(txt_shader, inp[inp_index], txt_pos.x + 50.0f, txt_pos.y + 50.0f, txt_scale, glm::vec3(0.1f, 0.8f, 0.1f));

        auto line = 0;
        for (auto i = 0; i < inp.size(); i++) {
            std::stringstream ss_tmp1;
            ss_tmp1 << i+1 << ": " << inp[i];
            app->RenderLikeTerm(txt_shader, ss_tmp1.str(), glm::ivec2{line, 0}, txt_res);
            line++;
            line += inp[i].size() / txt_res.y;
        }
        std::stringstream debug_sstream;
        debug_sstream << "line: " << line << ". inpsz: " << inp[inp_index].size();
        app->RenderText(txt_shader, debug_sstream.str(), 50.0f, 50.0f, 1.0f, glm::vec3(0.1f, 0.8f, 0.1f));

        // app->RenderLikeTerm(txt_shader, inp[inp_index], glm::ivec2{1, 0}, txt_res);
        if (glfwGetKey(app->Window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
            txt_pos.x += 1.0f;
        }
        if (glfwGetKey(app->Window, GLFW_KEY_LEFT) == GLFW_PRESS) {
            txt_pos.x -= 1.0f;
        }
        if (glfwGetKey(app->Window, GLFW_KEY_UP) == GLFW_PRESS) {
            txt_pos.y += 1.0f;
        }
        if (glfwGetKey(app->Window, GLFW_KEY_DOWN) == GLFW_PRESS) {
            txt_pos.y -= 1.0f;
        }

        if (glfwGetKey(app->Window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS && glfwGetKey(app->Window, GLFW_KEY_LEFT_ALT)) {
            if (glfwGetKey(app->Window, GLFW_KEY_UP) == GLFW_PRESS) {
                if (inp_index > 0)
                    inp_index--;
            }
            if (glfwGetKey(app->Window, GLFW_KEY_SPACE) == GLFW_PRESS) {
                inp[inp_index] += ' ';
            }
            if (glfwGetKey(app->Window, GLFW_KEY_BACKSPACE) == GLFW_PRESS) {
                if (!inp.empty())
                    inp.pop_back();
            }
            for (int i = GLFW_KEY_A; i < GLFW_KEY_Z; i++) {
                if (glfwGetKey(app->Window, i) == GLFW_PRESS)
                {
                    if (glfwGetKey(app->Window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
                        inp[inp_index] += 'A' + i - GLFW_KEY_A;
                    else
                        inp[inp_index] += 'a' + i - GLFW_KEY_A;
                }
            }

            if (glfwGetKey(app->Window, GLFW_KEY_EQUAL) == GLFW_PRESS) {
                if (txt_scale < 10.0f)
                    txt_scale += 0.05f;
            }
            if (glfwGetKey(app->Window, GLFW_KEY_MINUS) == GLFW_PRESS) {
                if (txt_scale > 0.1f)
                    txt_scale -= 0.05f;
            }
        }

        glfwSwapBuffers(app->Window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}

void ask_user_for_save_path(std::string& path) {
#ifdef __linux__

    char pathcstr[PATH_MAX];

    std::FILE* pipe = popen("zenity --file-selection --save --confirm-overwrite --title='Save As'", "r");
    if (!pipe) {
        std::cerr << "Failed to open pipe" << std::endl;
        throw std::runtime_error("Could not open pipe via `zenity`. Maybe double check if u have it installed?");
        std::exit(EXIT_FAILURE);
    }

    if (std::fgets(pathcstr, sizeof(pathcstr), pipe) != nullptr) {
        path = std::string(pathcstr);
        pclose(pipe);
    }
    else {
        std::cerr << "Failed to get save path" << std::endl;
        std::exit(EXIT_FAILURE);
    }
    if (path.empty()) {
        std::cerr << "Failed to get save path" << std::endl;
        std::exit(EXIT_FAILURE);
    }
    if (path.back() == '\n') {
        path.pop_back();
    }
    return;

#elifdef __WIN32



#endif
}

void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods) {
    bool do_caps = false;
    if (app->caps_lock()) {
        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS)
            do_caps = false;
        else
            do_caps = true;
    }
    else {
        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS) {
            do_caps = true;
        }
        else {
            do_caps = false;
        }
    }


    if (key_is_pressed_subcallback(key, action, GLFW_KEY_ESCAPE)) {
        glfwSetWindowShouldClose(window, true);
    }
    if (key_is_pressed_subcallback(key, action, GLFW_KEY_ENTER)) {
        inp.push_back(std::string());
        inp_index++;
    }

    if (key_is_pressed_subcallback(key, action, GLFW_KEY_MINUS)) {
        if (txt_res.x < 24) {
            txt_res.x *= 2;
            txt_res.y *= 2;
        }
    }
    if (key_is_pressed_subcallback(key, action, GLFW_KEY_EQUAL)) {
        if (txt_res.x > 3) {
            txt_res.x /= 2;
            txt_res.y /= 2;
        }
    }

    if (key_is_pressed_subcallback(key, action, GLFW_KEY_BACKSPACE)) {
        if (!inp[inp_index].empty())
            inp[inp_index].pop_back();
    }
    if (key_is_pressed_subcallback(key, action, GLFW_KEY_SPACE)) {
        inp[inp_index] += ' ';
    }

    for (int i = GLFW_KEY_A; i < GLFW_KEY_Z; i++) {
        if (key_is_pressed_subcallback(key, action, i)) {
            if (do_caps) {
                inp[inp_index] += (char)'A' + i - GLFW_KEY_A;
            }
            else {
                inp[inp_index] += (char)'a' + i - GLFW_KEY_A;
            }
        }
    }

    if (key_is_pressed_subcallback(key, action, GLFW_KEY_CAPS_LOCK)) {
        if (mods & GLFW_MOD_CAPS_LOCK) {
            app->set_caps_lock(false);
        }
        else {
            app->set_caps_lock(true);
        }
    }
    if ((glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS) && key_is_pressed_subcallback(key, action, GLFW_KEY_S)) {
        std::string fsave_path;
        ask_user_for_save_path(fsave_path);
        std::ofstream file(fsave_path);
        std::cout << "inp: " << inp[inp_index] << std::endl;
        for (auto& s : inp) {
            file << s << std::endl;
        }
    }
}

std::string load_file(const char* path) {
    std::ifstream file(path);
    std::stringstream ss;


    if (!file) {
        glfwSetWindowShouldClose(app->Window, true);
        std::cout << "Failed to open " << path << ", exiting now." << std::endl;
        std::exit(EXIT_FAILURE);
    }


    ss << file.rdbuf();
    return ss.str();
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) {
        toggle_cursor = !toggle_cursor;
        glfwSetInputMode(window, GLFW_CURSOR, toggle_cursor ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    }
}

std::filesystem::path find_root_dir(int argc, char** _argv) {
    char execpath_buf[PATH_MAX];
    ssize_t len = readlink("/proc/self/exe", execpath_buf, sizeof(execpath_buf) - 1);
    if (len < 0) {
        std::cerr << "Failed to read link" << std::endl;
        std::exit(EXIT_FAILURE);
    }
    execpath_buf[len] = '\0';
    std::filesystem::path execpath(execpath_buf);
    std::cout << "parent: " << execpath.parent_path() << std::endl;
    uid_t uid = getuid();
    struct passwd* pw = getpwuid(uid);
    if (!uid) {
        std::cerr << "Failed to get user id" << std::endl;
        std::exit(EXIT_FAILURE);
    }
    return execpath.parent_path();

}

static bool key_is_pressed_subcallback(int key, int action, int desired_key) {
    if (key == desired_key && action == GLFW_PRESS) {
        return true;
    }
    else
        return false;
}