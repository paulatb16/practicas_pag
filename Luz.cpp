#include "Luz.h"

namespace PAG {

    Luz::Luz(TipoLuz tipo_) : tipo(tipo_) {}

    void Luz::aplicarLuz(ShaderProgram& sp, const glm::mat4& matrizVision) const {
        glm::vec3 posVista = glm::vec3(matrizVision * glm::vec4(posicion, 1.0f));
        glm::vec3 dirRaw = glm::vec3(matrizVision * glm::vec4(direccion, 0.0f));
        glm::vec3 dirVista = (glm::length(dirRaw) > 0.0001f) ? glm::normalize(dirRaw) : glm::vec3(0.0f, -1.0f, 0.0f);

        switch (tipo) {
            case TipoLuz::AMBIENTE:
                sp.setSubrutina(GL_FRAGMENT_SHADER, "luzAmbiente");
                sp.setUniform("uLuz.Ia", Ia);
                break;

            case TipoLuz::PUNTUAL:
                sp.setSubrutina(GL_FRAGMENT_SHADER, "luzPuntual");
                sp.setUniform("uLuz.posicion", posVista);
                sp.setUniform("uLuz.Id", Id);
                sp.setUniform("uLuz.Is", Is);
                break;

            case TipoLuz::DIRECCIONAL:
                sp.setSubrutina(GL_FRAGMENT_SHADER, "luzDireccional");
                sp.setUniform("uLuz.direccion", dirVista);
                sp.setUniform("uLuz.Id", Id);
                sp.setUniform("uLuz.Is", Is);
                break;

            case TipoLuz::FOCO:
                sp.setSubrutina(GL_FRAGMENT_SHADER, "luzFoco");
                sp.setUniform("uLuz.posicion", posVista);
                sp.setUniform("uLuz.direccion", dirVista);
                sp.setUniform("uLuz.Id", Id);
                sp.setUniform("uLuz.Is", Is);
                sp.setUniform("uLuz.gamma", glm::radians(gamma));
                sp.setUniform("uLuz.s", s);
                break;
        }
    }

}