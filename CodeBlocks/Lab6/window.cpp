#include "window.h"

#include <iostream>
#include <cstdlib>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "glerror.h"

const char* kVertexShader="SimpleShader.vertex.glsl";
const char* kFragmentShader="SimpleShader.fragment.glsl";

const float kFieldOfView = 60.0f;
const float kOrthoHalfHeight = 1.155f;
const float kNearPlane = 0.1f;
const float kFarPlane = 100.0f;
const float kCameraStep = 0.1f;


Window::Window(const char * title, int width, int height){
    title_ = title;
    width_ = width;
    height_ = height;
    last_time_ = 0;
    perspective_ = true;
    model_ = &kdron_;
}

void Window::Initialize(int major_gl_version, int minor_gl_version){

    InitGlfwOrDie(major_gl_version, minor_gl_version);
    InitGlewOrDie();


    std::cout << "OpenGL initialized: OpenGL version: " << glGetString(GL_VERSION) << " GLSL version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;

    InitModels();
    InitPrograms();

    view_matrix_.Translate(0, 0, -2);
    SetViewMatrix();

    UpdateProjectionMatrix();

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

}

void Window::InitGlfwOrDie(int major_gl_version, int minor_gl_version){
    if ( !glfwInit() ) {
        std::cerr << "ERROR: Could not initialize GLFW" << std::endl;
        exit(EXIT_FAILURE);
    }


    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, major_gl_version);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, minor_gl_version);
#ifdef DEBUG
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
#endif
    window_ = glfwCreateWindow(width_, height_, title_, nullptr, nullptr);
    if (!window_){
        std::cerr << "ERROR: Could not create a new rendering window" << std::endl;
        glfwTerminate();
        exit(EXIT_FAILURE);
    }
    glfwMakeContextCurrent(window_);
}

void Window::InitGlewOrDie(){
    GLenum glew_init_result;
    glewExperimental = GL_TRUE;
    glew_init_result = glewInit();
    if (GLEW_OK != glew_init_result) {
        if (GLEW_ERROR_NO_GLX_DISPLAY!=glew_init_result || GLFW_PLATFORM_WAYLAND != glfwGetPlatform() ){
            std::cerr << "Glew ERROR: " << glewGetErrorString(glew_init_result) << std::endl;
            glfwTerminate();
            exit(EXIT_FAILURE);
        }
    }
#ifdef DEBUG
    if(glDebugMessageCallback){
        std::cout << "Register OpenGL debug callback " << std::endl;
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        glDebugMessageCallback((GLDEBUGPROC) OpenglCallbackFunction, NULL);
        GLuint unused_ids = 0;
        glDebugMessageControl(GL_DONT_CARE,
            GL_DONT_CARE,
            GL_DONT_CARE,
            0,
            &unused_ids,
            GL_FALSE);
    }
    else
        std::cout << "glDebugMessageCallback not available" << std::endl;
#endif

}

void Window::InitModels(){
    cube_.Initialize();
    kdron_.Initialize();
}

void Window::InitPrograms(){
    program_.Initialize(kVertexShader, kFragmentShader);
}

void Window::SetViewMatrix() const{
    glUseProgram(program_);
    program_.SetViewMatrix(view_matrix_);
}

void Window::SetProjectionMatrix() const{
    glUseProgram(program_);
    program_.SetProjectionMatrix(projection_matrix_);
}



void Window::UpdateProjectionMatrix(){
    float aspect_ratio = (float)width_/(float)height_;
    if (perspective_)
        projection_matrix_ = Mat4::CreatePerspectiveProjectionMatrix(
            kFieldOfView, aspect_ratio, kNearPlane, kFarPlane);
    else
        projection_matrix_ = Mat4::CreateOrthoProjectionMatrix(
            -kOrthoHalfHeight * aspect_ratio, kOrthoHalfHeight * aspect_ratio,
            -kOrthoHalfHeight, kOrthoHalfHeight, kNearPlane, kFarPlane);
    SetProjectionMatrix();
}

void Window::MoveCamera(float delta_z){
    view_matrix_.Translate(0, 0, delta_z);
    SetViewMatrix();
}

void Window::Resize(int new_width, int new_height){
    if (new_width == 0 || new_height == 0) return;
    width_ = new_width;
    height_ = new_height;
    UpdateProjectionMatrix();
    glViewport(0, 0, width_, height_);
}

void Window::KeyEvent(int key, int /*scancode*/, int action, int /*mods*/){
    if(action == GLFW_PRESS){
        switch (key){
            case GLFW_KEY_ESCAPE:
                glfwSetWindowShouldClose(window_, GLFW_TRUE);
            break;
            case GLFW_KEY_LEFT:
                if(model_->IsAnimated()){
                    model_->SlowDownY();
                }
                else {
                    model_->Left();
                }
            break;
            case GLFW_KEY_RIGHT:
                if(model_->IsAnimated()){
                    model_->SpeedUpY();
                }
                else {
                    model_->Right();
                }
            break;
            case GLFW_KEY_DOWN:
                if(model_->IsAnimated()){
                    model_->SlowDownX();
                }
                else {
                    model_->Down();
                }
            break;
            case GLFW_KEY_UP:
                if(model_->IsAnimated()){
                    model_->SpeedUpX();
                }
                else {
                    model_->Up();
                }
            break;
            case GLFW_KEY_PAGE_UP:
            case GLFW_KEY_KP_9:
                MoveCamera(kCameraStep);
            break;
            case GLFW_KEY_PAGE_DOWN:
            case GLFW_KEY_KP_3:
                MoveCamera(-kCameraStep);
            break;
            case GLFW_KEY_HOME:
            case GLFW_KEY_KP_7:
                perspective_ = true;
                UpdateProjectionMatrix();
            break;
            case GLFW_KEY_END:
            case GLFW_KEY_KP_1:
                perspective_ = false;
                UpdateProjectionMatrix();
            break;
            case GLFW_KEY_ENTER:
            case GLFW_KEY_KP_ENTER:
                if (model_ == &kdron_) model_ = &cube_;
                else model_ = &kdron_;
            break;
            case GLFW_KEY_SPACE:
              cube_.ToggleAnimated();
              kdron_.ToggleAnimated();
            break;
            default:
            break;
        }
    }
    else if(action == GLFW_REPEAT){
        switch (key){
            case GLFW_KEY_LEFT:
                if(model_->IsAnimated()){
                    model_->SlowDownY();
                }
                else {
                    model_->Left();
                }
            break;
            case GLFW_KEY_RIGHT:
                if(model_->IsAnimated()){
                    model_->SpeedUpY();
                }
                else {
                    model_->Right();
                }
            break;
            case GLFW_KEY_DOWN:
                if(model_->IsAnimated()){
                    model_->SlowDownX();
                }
                else {
                    model_->Down();
                }
            break;
            case GLFW_KEY_UP:
                if(model_->IsAnimated()){
                    model_->SpeedUpX();
                }
                else {
                    model_->Up();
                }
            break;
            case GLFW_KEY_PAGE_UP:
            case GLFW_KEY_KP_9:
                MoveCamera(kCameraStep);
            break;
            case GLFW_KEY_PAGE_DOWN:
            case GLFW_KEY_KP_3:
                MoveCamera(-kCameraStep);
            break;
            default:
            break;
        }
    }
}

void Window::Run(void){
    while (!glfwWindowShouldClose(window_)){
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        clock_t now = clock();
        if (last_time_ == 0) last_time_ = now;
        model_->Move((float)(now - last_time_) / CLOCKS_PER_SEC);
        last_time_ = now;

        model_->Draw(program_);
        glfwSwapBuffers(window_);
        glfwPollEvents();
    }

}
