#include <optional>
#include <memory>

#include <spdlog/spdlog.h>

#include "renderer/engine.hpp"
#include "basic/flycontroller.hpp"
#include "basic/objreader.hpp"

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

        // Setup basic scene
        std::shared_ptr<Mesh> model = std::make_shared<Mesh>( ObjReader::readObj("monkey") );
        std::shared_ptr<Shader> defaultShader = std::make_shared<Shader>(std::string("simplePos"));
        Transform transform;
        Object object(transform,defaultShader,model);
        engine.scene.objects.push_back(std::move(object));

        // Add a light
        Light light( glm::vec4(0.0f, 3.0f, 0.0f, 1.0f), glm::vec4(1.0f), 1.0 );
        engine.lights.lights.push_back(light);
        engine.lights.uploadBuffer();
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
