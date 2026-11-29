#include <optional>
#include <memory>

#include <spdlog/spdlog.h>

#include "graphics/engine.hpp"
#include "basic/flycontroller.hpp"

class Program{
    public:

    inline static std::optional<FlyController> flyController;

    static int main(){
        spdlog::set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] %v");
        spdlog::set_level(spdlog::level::debug);

        Engine engine;
        engine.initE.hook(Program::init);
        engine.inputE.hook(Program::input);
        engine.run();

        return 0;
    }

    static void init(Engine& engine){
        
        // Setup a basic camera controller
        flyController.emplace(&engine.scene.camera, 3.0f);

        // Setup a basic cube
        std::vector<float> vertices = {
            // Front face (Z+)
            0.5f,  0.5f,  0.5f,  // 0
            0.5f, -0.5f,  0.5f,  // 1
            -0.5f, -0.5f,  0.5f,  // 2
            -0.5f,  0.5f,  0.5f,  // 3

            // Back face (Z-)
            0.5f,  0.5f, -0.5f,  // 4
            0.5f, -0.5f, -0.5f,  // 5
            -0.5f, -0.5f, -0.5f,  // 6
            -0.5f,  0.5f, -0.5f,  // 7

            // Left face (X-)
            -0.5f,  0.5f,  0.5f,  // 8
            -0.5f, -0.5f,  0.5f,  // 9
            -0.5f, -0.5f, -0.5f,  // 10
            -0.5f,  0.5f, -0.5f,  // 11

            // Right face (X+)
            0.5f,  0.5f,  0.5f,  // 12
            0.5f, -0.5f,  0.5f,  // 13
            0.5f, -0.5f, -0.5f,  // 14
            0.5f,  0.5f, -0.5f,  // 15

            // Top face (Y+)
            0.5f,  0.5f,  0.5f,  // 16
            0.5f,  0.5f, -0.5f,  // 17
            -0.5f,  0.5f, -0.5f,  // 18
            -0.5f,  0.5f,  0.5f,  // 19

            // Bottom face (Y-)
            0.5f, -0.5f,  0.5f,  // 20
            0.5f, -0.5f, -0.5f,  // 21
            -0.5f, -0.5f, -0.5f,  // 22
            -0.5f, -0.5f,  0.5f   // 23
        };

        std::vector<unsigned int> indices = {
            // Front
            0, 1, 3,
            1, 2, 3,

            // Back
            4, 7, 5,
            5, 7, 6,

            // Left
            8, 9, 11,
            9, 10, 11,

            // Right
            12, 15, 13,
            13, 15, 14,

            // Top
            16, 17, 19,
            17, 18, 19,

            // Bottom
            20, 23, 21,
            21, 23, 22
        };

        std::shared_ptr<Mesh> cubeMesh = std::make_shared<Mesh>(vertices, indices);
        std::shared_ptr<Shader> defaultShader = std::make_shared<Shader>(std::string("../../assets/vert.glsl"), std::string("../../assets/frag.glsl"));
        Transform transform1;

        // Create first cube
        Object cube(transform1,defaultShader,cubeMesh);
        engine.scene.objects.push_back(std::move(cube));

        // Let's create a second cube
        Transform transform2 = transform1;
        transform2.position += glm::vec3(2.0f, 0.0f, 0.0f);
        Object cube2(transform2,defaultShader,cubeMesh);
        engine.scene.objects.push_back(std::move(cube2));
    }

    static void input(Engine& engine,float dt){
        glm::vec2 mouseDelta = engine.window.getMouseDelta(); // Must be called once / frame
        if ( engine.window.getKeyStateDown(GLFW_KEY_W) ){ flyController->flyForward(dt); };
        if ( engine.window.getKeyStateDown(GLFW_KEY_A) ){ flyController->flyLeft(dt); };
        if ( engine.window.getKeyStateDown(GLFW_KEY_S) ){ flyController->flyBackward(dt); };
        if ( engine.window.getKeyStateDown(GLFW_KEY_D) ){ flyController->flyRight(dt); };
        if ( engine.window.getKeyStateDown(GLFW_KEY_SPACE) ){ flyController->flyUp(dt); };
        if ( engine.window.getKeyStateDown(GLFW_KEY_LEFT_SHIFT) ){ flyController->flyDown(dt); };
        if ( engine.window.getMouseDown(GLFW_MOUSE_BUTTON_RIGHT) ){ flyController->rotate(mouseDelta , dt ); }
    }

};

int main()
{
    Program program;
    program.main();
    return 0;
}
