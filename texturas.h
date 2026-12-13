#ifndef P1_TEXTURA_H
#define P1_TEXTURA_H

#include <glad/glad.h>
#include <string>

namespace PAG {
    class Textura {
    private:
        GLuint _idTextura = 0;
        std::string _ruta;
        unsigned _ancho = 0;
        unsigned _alto = 0;

    public:
        Textura(const std::string& rutaFichero);
        ~Textura();

        Textura(const Textura&) = delete;
        Textura& operator=(const Textura&) = delete;

        void activar(GLenum unidadTextura = GL_TEXTURE0) const;

        GLuint getId() const { return _idTextura; }
        const std::string& getRuta() const { return _ruta; }
    };
}

#endif // P1_TEXTURA_H