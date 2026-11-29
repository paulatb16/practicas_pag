
#include <glad/glad.h>
#include "ShaderProgram.h"
#include <fstream>
#include <sstream>

namespace PAG {
    ShaderProgram* ShaderProgram::instancia = nullptr;

    ShaderProgram::ShaderProgram() = default;

    ShaderProgram& ShaderProgram::getInstancia() {
        if (!instancia) {
            instancia = new ShaderProgram();
        }
        return *instancia;
    }

    void ShaderProgram::destruirInstancia() {
        delete instancia;
        instancia = nullptr;
    }

    void ShaderProgram::liberarRecursos() {
        if (idVS != 0) {
            glDeleteShader(idVS);
            idVS = 0;
        }
        if (idFS != 0) {
            glDeleteShader(idFS);
            idFS = 0;
        }
        if (idSP != 0) {
            glDeleteProgram(idSP);
            idSP = 0;
        }
    }

    ShaderProgram::~ShaderProgram() {
        liberarRecursos();
    }

    bool ShaderProgram::creaShaderProgram(std::string prefijo, std::string& error) {
        std::string VS = prefijo + "-vs.glsl";
        std::string FS = prefijo + "-fs.glsl";
        error = "";

        std::string miVertexShader = leeArchivoTexto(VS);
        std::string miFragmentShader = leeArchivoTexto(FS);

        if (miVertexShader.empty()) {
            error = "No se puede abrir el archivo del vertex shader: " + VS;
            return false;
        }
        if (miFragmentShader.empty()) {
            error = "No se puede abrir el archivo del fragment shader: " + FS;
            return false;
        }

        liberarRecursos();

        // Vertex Shader
        idVS = glCreateShader(GL_VERTEX_SHADER);
        if (idVS == 0) {
            error = "Cannot create shader object (Vertex Shader).";
            return false;
        }

        const GLchar* fuenteVS = miVertexShader.c_str();
        glShaderSource(idVS, 1, &fuenteVS, nullptr);
        glCompileShader(idVS);

        GLint compileResultVS = 0;
        glGetShaderiv(idVS, GL_COMPILE_STATUS, &compileResultVS);
        if (compileResultVS == GL_FALSE) {
            GLint logLen = 0;
            glGetShaderiv(idVS, GL_INFO_LOG_LENGTH, &logLen);
            if (logLen > 0) {
                char* cLogString = new char[logLen];
                GLint written = 0;
                glGetShaderInfoLog(idVS, logLen, &written, cLogString);
                error = "Cannot compile GL_VERTEX_SHADER:\n" + std::string(cLogString);
                delete[] cLogString;
            }
            liberarRecursos();
            return false;
        }

        // Fragment Shader
        idFS = glCreateShader(GL_FRAGMENT_SHADER);
        if (idFS == 0) {
            error = "Cannot create shader object (Fragment Shader).";
            liberarRecursos();
            return false;
        }

        const GLchar* fuenteFS = miFragmentShader.c_str();
        glShaderSource(idFS, 1, &fuenteFS, nullptr);
        glCompileShader(idFS);

        GLint compileResultFS = 0;
        glGetShaderiv(idFS, GL_COMPILE_STATUS, &compileResultFS);
        if (compileResultFS == GL_FALSE) {
            GLint logLen = 0;
            glGetShaderiv(idFS, GL_INFO_LOG_LENGTH, &logLen);
            if (logLen > 0) {
                char* cLogString = new char[logLen];
                GLint written = 0;
                glGetShaderInfoLog(idFS, logLen, &written, cLogString);
                error = "Cannot compile GL_FRAGMENT_SHADER:\n" + std::string(cLogString);
                delete[] cLogString;
            }
            liberarRecursos();
            return false;
        }

        // Shader Program
        idSP = glCreateProgram();
        if (idSP == 0) {
            error = "Cannot create shader program.";
            liberarRecursos();
            return false;
        }

        glAttachShader(idSP, idVS);
        glAttachShader(idSP, idFS);
        glLinkProgram(idSP);

        GLint linkSuccess = 0;
        glGetProgramiv(idSP, GL_LINK_STATUS, &linkSuccess);
        if (linkSuccess == GL_FALSE) {
            GLint logLen = 0;
            glGetProgramiv(idSP, GL_INFO_LOG_LENGTH, &logLen);
            if (logLen > 0) {
                char* cLogString = new char[logLen];
                GLint written = 0;
                glGetProgramInfoLog(idSP, logLen, &written, cLogString);
                error = "Cannot link shader program:\n" + std::string(cLogString);
                delete[] cLogString;
            }
            liberarRecursos();
            return false;
        }

        return true;
    }

    std::string ShaderProgram::leeArchivoTexto(const std::string& doc) {
        std::ifstream archivo(doc);
        if (!archivo) {
            return "";
        }
        std::stringstream stream;
        stream << archivo.rdbuf();
        return stream.str();
    }
}