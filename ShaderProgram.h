
#ifndef P1_SHADERPROGRAM_H
#define P1_SHADERPROGRAM_H

#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <stdexcept>

namespace PAG {
    class ShaderProgram {
    private:
        ShaderProgram();
        ~ShaderProgram();
        static ShaderProgram* instancia;

        GLuint idVS = 0;
        GLuint idFS = 0;
        GLuint idSP = 0;

        void liberarRecursos();

    public:
        static ShaderProgram& getInstancia();
        static void destruirInstancia();

        GLuint get_id_vs() const { return idVS; }
        GLuint get_id_fs() const { return idFS; }
        GLuint get_id_sp() const { return idSP; }

        std::string leeArchivoTexto(const std::string& archivo);
        bool creaShaderProgram(std::string prefijo, std::string& error);

        void usar() const {
            if (idSP != 0) glUseProgram(idSP);
        }

        void setUniform(const std::string& nombre, const glm::mat4& matriz) const {
            GLint loc = glGetUniformLocation(idSP, nombre.c_str());
            if (loc != -1) {
                glUniformMatrix4fv(loc, 1, GL_FALSE, &matriz[0][0]);
            }
        }

        void setUniform(const std::string& nombre, const glm::vec4& vector) const {
            GLint loc = glGetUniformLocation(idSP, nombre.c_str());
            if (loc != -1) {
                glUniform4fv(loc, 1, &vector[0]);
            }
        }

        void setUniform(const std::string& nombre, const glm::vec3& vector) const {
            GLint loc = glGetUniformLocation(idSP, nombre.c_str());
            if (loc != -1) {
                glUniform3fv(loc, 1, &vector[0]);
            }
        }

        void setUniform(const std::string& nombre, float valor) const {
            GLint loc = glGetUniformLocation(idSP, nombre.c_str());
            if (loc != -1) {
                glUniform1f(loc, valor);
            }
        }

        void setUniform(const std::string& nombre, int valor) const {
            GLint loc = glGetUniformLocation(idSP, nombre.c_str());
            if (loc != -1) {
                glUniform1i(loc, valor);
            }
        }

        void setSubrutina(GLenum tipoShader, const std::string& nombreImplementacion) const {
            GLuint indice = glGetSubroutineIndex(idSP, tipoShader, nombreImplementacion.c_str());
            if (indice != GL_INVALID_INDEX) {
                glUniformSubroutinesuiv(tipoShader, 1, &indice);
            }
        }

        void setSubrutinas(GLenum tipoShader, const std::vector<std::pair<std::string, std::string>>& subrutinas) const {
            GLint tam = 0;
            glGetProgramStageiv(idSP, tipoShader, GL_ACTIVE_SUBROUTINE_UNIFORMS, &tam);
            if (tam <= 0) return;

            std::vector<GLuint> indices(tam, 0);

            for (const auto& [nombreUniform, nombreImpl] : subrutinas) {
                GLint posUniform = glGetSubroutineUniformLocation(idSP, tipoShader, nombreUniform.c_str());
                if (posUniform == -1) {
                    throw std::runtime_error("No se ha podido localizar el uniform: " + nombreUniform);
                }

                GLuint indice = glGetSubroutineIndex(idSP, tipoShader, nombreImpl.c_str());
                if (indice == GL_INVALID_INDEX) {
                    throw std::runtime_error("No se ha podido localizar la implementacion de: " + nombreImpl);
                }

                indices[posUniform] = indice;
            }

            glUniformSubroutinesuiv(tipoShader, static_cast<GLsizei>(indices.size()), indices.data());
        }
    };
}
#endif // P1_SHADERPROGRAM_H