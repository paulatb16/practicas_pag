#include "texturas.h"
#include "lodepng.h"
#include <vector>
#include <stdexcept>

namespace PAG {

    Textura::Textura(const std::string& rutaFichero) : _ruta(rutaFichero) {
        std::vector<unsigned char> imagen;
        unsigned error = lodepng::decode(imagen, _ancho, _alto, rutaFichero);
        if (error) {
            throw std::runtime_error("Error al cargar textura '" + rutaFichero + "': " + lodepng_error_text(error));
        }

        unsigned char* imgPtr = imagen.data();
        int numComponentes = 4;
        int incrementoAncho = _ancho * numComponentes;

        //bucle para darle la vuelta a la foto de la textura
        for (unsigned i = 0; i < _alto / 2; ++i) {
            unsigned char* top = imgPtr + i * incrementoAncho;
            unsigned char* bot = imgPtr + (_alto - i - 1) * incrementoAncho;
            for (int j = 0; j < incrementoAncho; ++j) {
                std::swap(top[j], bot[j]);
            }
        }

        
        glGenTextures(1, &_idTextura);
        glBindTexture(GL_TEXTURE_2D, _idTextura);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, _ancho, _alto, 0, GL_RGBA, GL_UNSIGNED_BYTE, imagen.data());
        glGenerateMipmap(GL_TEXTURE_2D);

        glBindTexture(GL_TEXTURE_2D, 0);
    }

    Textura::~Textura() {
        if (_idTextura != 0) {
            glDeleteTextures(1, &_idTextura);
            _idTextura = 0;
        }
    }

    void Textura::activar(GLenum unidadTextura) const {
        glActiveTexture(unidadTextura);
        glBindTexture(GL_TEXTURE_2D, _idTextura);
    }

}