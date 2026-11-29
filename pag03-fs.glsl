#version 410 core

in salidaVS {
    vec3 posicionV;
    vec3 normalV;
    vec2 texCoordV;
} entrada;

struct Material {
    vec4 ambiente;
    vec4 difuso;
    vec4 especular;
    float brillo;
};
uniform Material uMaterial;

struct Luz {
    vec3 Ia;
    vec3 Id;
    vec3 Is;
    vec3 posicion;
    vec3 direccion;
    float gamma;
    float s;
};
uniform Luz uLuz;

subroutine vec4 fCalcularColor();
subroutine uniform fCalcularColor uMetodoColorElegido;


subroutine (fCalcularColor)
vec4 colorAlambre() {
    return vec4(1.0, 0.0, 0.0, 1.0);
}

subroutine (fCalcularColor)
vec4 colorSolido() {
    return uMaterial.difuso;
}



subroutine (fCalcularColor)
vec4 luzAmbiente() {
    vec3 ambiente = uLuz.Ia * uMaterial.ambiente.rgb;
    return vec4(ambiente, uMaterial.difuso.a);
}


subroutine (fCalcularColor)
vec4 luzPuntual() {
    vec3 n = normalize(entrada.normalV);
    vec3 l = normalize(uLuz.posicion - entrada.posicionV);
    vec3 v = normalize(-entrada.posicionV);
    vec3 r = reflect(-l, n);

    float ndotl = max(dot(n, l), 0.0);
    vec3 difuso = uLuz.Id * uMaterial.difuso.rgb * ndotl;

    vec3 especular = vec3(0.0);
    if (ndotl > 0.0) {
        especular = uLuz.Is * uMaterial.especular.rgb * pow(max(dot(r, v), 0.0), uMaterial.brillo);
    }

    return vec4(difuso + especular, uMaterial.difuso.a);
}

subroutine (fCalcularColor)
vec4 luzDireccional() {
    vec3 n = normalize(entrada.normalV);
    vec3 l = normalize(-uLuz.direccion);
    vec3 v = normalize(-entrada.posicionV);
    vec3 r = reflect(-l, n);

    float ndotl = max(dot(n, l), 0.0);
    vec3 difuso = uLuz.Id * uMaterial.difuso.rgb * ndotl;

    vec3 especular = vec3(0.0);
    if (ndotl > 0.0) {
        especular = uLuz.Is * uMaterial.especular.rgb * pow(max(dot(r, v), 0.0), uMaterial.brillo);
    }

    return vec4(difuso + especular, uMaterial.difuso.a);
}

subroutine (fCalcularColor)
vec4 luzFoco() {
    vec3 n = normalize(entrada.normalV);
    vec3 l = normalize(uLuz.posicion - entrada.posicionV);
    vec3 d = normalize(uLuz.direccion);

    float cosGamma = cos(uLuz.gamma);
    float cosTheta = dot(-l, d);


    if (cosTheta < cosGamma) {
        return vec4(0.0, 0.0, 0.0, uMaterial.difuso.a);
    }
    float factorFoco = pow(cosTheta, uLuz.s); //para los bordes suaves

    vec3 v = normalize(-entrada.posicionV);
    vec3 r = reflect(-l, n);

    float ndotl = max(dot(n, l), 0.0);
    vec3 difuso = uLuz.Id * uMaterial.difuso.rgb * ndotl;

    vec3 especular = vec3(0.0);
    if (ndotl > 0.0) {
        especular = uLuz.Is * uMaterial.especular.rgb * pow(max(dot(r, v), 0.0), uMaterial.brillo);
    }

    return vec4(factorFoco * (difuso + especular), uMaterial.difuso.a);
}

out vec4 colorFragmento;

void main() {
    colorFragmento = uMetodoColorElegido();
}