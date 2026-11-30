
#include <glad/glad.h>
#include "Renderer.h"
#include "Camara.h"
#include "ShaderProgram.h"

namespace PAG {
    Renderer* Renderer::instancia = nullptr;

    Renderer::Renderer() {
        Luz luzAmb(TipoLuz::AMBIENTE);
        luzAmb.setIa(glm::vec3(0.2f, 0.2f, 0.2f));
        _luces.push_back(luzAmb);

        Luz luzPuntual(TipoLuz::PUNTUAL);
        luzPuntual.setPosicion(glm::vec3(3.0f, 3.0f, 3.0f));
        luzPuntual.setId(glm::vec3(0.8f, 0.8f, 0.8f));
        luzPuntual.setIs(glm::vec3(1.0f, 1.0f, 1.0f));
        _luces.push_back(luzPuntual);
    }

    Renderer::~Renderer() {
        for (Model* modelo : _modelos) {
            delete modelo;
        }
        _modelos.clear();
    }

    Renderer& Renderer::getInstancia() {
        if (!instancia) {
            instancia = new Renderer();
        }
        return *instancia;
    }

    void Renderer::destruirInstancia() {
        delete instancia;
        instancia = nullptr;
    }

    void Renderer::refrescar() {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 matrizVista = Camara::getInstancia().getViewMatrix();
        glm::mat4 matrizProyeccion = Camara::getInstancia().getProjectionMatrix();
        ShaderProgram& shader = ShaderProgram::getInstancia();

        if (shader.get_id_sp() != 0) {
            shader.usar();
            if (_modoAlambre) {
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                shader.setSubrutina(GL_FRAGMENT_SHADER, "colorAlambre");
                for (Model* modelo : _modelos) {
                    modelo->render(shader, matrizVista, matrizProyeccion);
                }
            } else {
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                bool primeraLuz = true;
                for (const Luz& luz : _luces) {
                    if (!luz.isActiva()) continue;

                    if (primeraLuz) {
                        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                        primeraLuz = false;
                    } else {
                        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
                    }

                    luz.aplicarLuz(shader, matrizVista);

                    for (Model* modelo : _modelos) {
                        modelo->render(shader, matrizVista, matrizProyeccion);
                    }
                }
            }
        }
    }

    void Renderer::viewport(int x, int y, int width, int height) {
        glViewport(x, y, width, height);
        if (height > 0) {
            Camara::getInstancia().setAspect(static_cast<float>(width) / static_cast<float>(height));
        }
    }

    std::string Renderer::getRendererInfo() {
        return reinterpret_cast<const char*>(glGetString(GL_RENDERER));
    }
    std::string Renderer::getVendorInfo() {
        return reinterpret_cast<const char*>(glGetString(GL_VENDOR));
    }
    std::string Renderer::getVersionInfo() {
        return reinterpret_cast<const char*>(glGetString(GL_VERSION));
    }
    std::string Renderer::getShadingLanguageVersionInfo() {
        return reinterpret_cast<const char*>(glGetString(GL_SHADING_LANGUAGE_VERSION));
    }

    void Renderer::enable() {
        glEnable(GL_DEPTH_TEST);
    }

    void Renderer::ClearColor(float r, float g, float b, float a) {
        glClearColor(r, g, b, a);
    }

    void Renderer::inicializaOpenGL() {
        glClearColor(_colorBorrado[0], _colorBorrado[1], _colorBorrado[2], _colorBorrado[3]);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glEnable(GL_BLEND);
        glEnable(GL_MULTISAMPLE);
    }

    void Renderer::removeModelo(size_t index) {
        if (index < _modelos.size()) {
            delete _modelos[index];
            _modelos.erase(_modelos.begin() + index);
        }
    }

    void Renderer::removeLuz(size_t index) {
        if (index < _luces.size()) {
            _luces.erase(_luces.begin() + index);
        }
    }
}