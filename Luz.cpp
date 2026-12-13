#include "Luz.h"

namespace PAG {

    Luz::Luz(TipoLuz tipo_) : tipo(tipo_) {}

    void Luz::aplicarLuz(ShaderProgram& sp, const glm::mat4& matrizVision) const {
        glm::vec3 posVista = glm::vec3(matrizVision * glm::vec4(posicion, 1.0f));
        glm::vec3 dirRaw = glm::vec3(matrizVision * glm::vec4(direccion, 0.0f));
        glm::vec3 dirVista = (glm::length(dirRaw) > 0.0001f) ? glm::normalize(dirRaw) : glm::vec3(0.0f, -1.0f, 0.0f);

        switch (tipo) {
            case TipoLuz::AMBIENTE:
                sp.setUniform("uLuz.Ia", Ia);
                break;

            case TipoLuz::PUNTUAL:
                sp.setUniform("uLuz.posicion", posVista);
                sp.setUniform("uLuz.Id", Id);
                sp.setUniform("uLuz.Is", Is);
                break;

            case TipoLuz::DIRECCIONAL:
                sp.setUniform("uLuz.direccion", dirVista);
                sp.setUniform("uLuz.Id", Id);
                sp.setUniform("uLuz.Is", Is);
                break;

            case TipoLuz::FOCO:
                sp.setUniform("uLuz.posicion", posVista);
                sp.setUniform("uLuz.direccion", dirVista);
                sp.setUniform("uLuz.Id", Id);
                sp.setUniform("uLuz.Is", Is);
                sp.setUniform("uLuz.gamma", glm::radians(gamma));
                sp.setUniform("uLuz.s", s);
                break;
        }
    }
    //en vez de que cada case ponga un uniform, lo hacemos con esta funcion para solo pasar la luz que es
    //al renderer y no activar la subrutina desde aqui
    std::string Luz::getNombreSubrutina() const {
        switch (tipo) {
            case TipoLuz::AMBIENTE:    return "luzAmbiente";
            case TipoLuz::PUNTUAL:     return "luzPuntual";
            case TipoLuz::DIRECCIONAL: return "luzDireccional";
            case TipoLuz::FOCO:        return "luzFoco";
        }
        return "luzAmbiente";
    }

}