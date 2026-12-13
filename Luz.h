#ifndef LUZ_H
#define LUZ_H

#include <glm/glm.hpp>
#include "ShaderProgram.h"

namespace PAG {

    enum class TipoLuz {
        AMBIENTE = 0,
        PUNTUAL,
        DIRECCIONAL,
        FOCO
    };

    class Luz {
    private:
        TipoLuz tipo = TipoLuz::PUNTUAL;
        bool activa = true;

      //intensidades
        glm::vec3 Ia = glm::vec3(0.2f, 0.2f, 0.2f);
        glm::vec3 Id = glm::vec3(0.8f, 0.8f, 0.8f);
        glm::vec3 Is = glm::vec3(1.0f, 1.0f, 1.0f);

        //atributos luz
        glm::vec3 posicion  = glm::vec3(2.0f, 2.0f, 2.0f);
        glm::vec3 direccion = glm::vec3(-1.0f, -1.0f, -1.0f);
        float gamma = 25.0f;
        float s     = 10.0f;

    public:
        Luz() = default;
        explicit Luz(TipoLuz tipo);
        Luz(const Luz& orig) = default;
        Luz& operator=(const Luz& orig) = default;
        virtual ~Luz() = default;


        void aplicarLuz(ShaderProgram& sp, const glm::mat4& matrizVision) const;

        TipoLuz getTipo() const { return tipo; }
        void setTipo(TipoLuz tipo_) { tipo = tipo_; }

        bool isActiva() const { return activa; }
        void setActiva(bool activa_) { activa = activa_; }
        void toggle() { activa = !activa; }

        const glm::vec3& getIa() const { return Ia; }
        void setIa(const glm::vec3& Ia_) { Ia = Ia_; }

        const glm::vec3& getId() const { return Id; }
        void setId(const glm::vec3& Id_) { Id = Id_; }

        const glm::vec3& getIs() const { return Is; }
        void setIs(const glm::vec3& Is_) { Is = Is_; }

        const glm::vec3& getPosicion() const { return posicion; }
        void setPosicion(const glm::vec3& posicion_) { posicion = posicion_; }

        const glm::vec3& getDireccion() const { return direccion; }
        void setDireccion(const glm::vec3& direccion_) { direccion = direccion_; }

        float getGamma() const { return gamma; }
        void setGamma(float gamma_) { gamma = gamma_; }

        float getS() const { return s; }
        void setS(float s_) { s = s_; }
        std::string getNombreSubrutina() const;
    };

}

#endif // LUZ_H