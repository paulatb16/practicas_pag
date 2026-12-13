
#ifndef P1_RENDERER_H
#define P1_RENDERER_H

#include <glad/glad.h>
#include <string>
#include <vector>
#include "model.h"
#include "Luz.h"
#include "texturas.h"

namespace PAG {
    enum class ModoVisualizacion { ALAMBRE, SOLIDO, TEXTURA }; //ahora son 3 modos necesitamos el enum
    class Renderer {
    private:
        static Renderer* instancia;
        Renderer();
        ~Renderer();

        GLfloat _colorBorrado[4] = { 0.6f, 0.6f, 0.6f, 1.0f };
        std::vector<Model*> _modelos;
        std::vector<Luz> _luces;
        std::vector<Textura*> _texturas;
        ModoVisualizacion _modoVisualizacion = ModoVisualizacion::SOLIDO;


    public:
        static Renderer& getInstancia();
        static void destruirInstancia();

        void refrescar();
        void viewport(int x, int y, int width, int height);
        std::string getRendererInfo();
        std::string getVendorInfo();
        std::string getVersionInfo();
        std::string getShadingLanguageVersionInfo();
        void enable();
        void ClearColor(float r, float g, float b, float a);
        void inicializaOpenGL();

        void addModelo(Model* modelo) { _modelos.push_back(modelo); }
        std::vector<Model*>& getModelos() { return _modelos; }
        void removeModelo(size_t index);

        void addLuz(const Luz& luz) { _luces.push_back(luz); }
        std::vector<Luz>& getLuces() { return _luces; }
        void removeLuz(size_t index);

        void addTextura(Textura* tex) { _texturas.push_back(tex); }
        std::vector<Textura*>& getTexturas() { return _texturas; }
        void removeTextura(size_t index);

        ModoVisualizacion getModoVisualizacion() const { return _modoVisualizacion; }
        void setModoVisualizacion(ModoVisualizacion modo) { _modoVisualizacion = modo; }

    };
}

#endif // P1_RENDERER_H