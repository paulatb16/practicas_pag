#include <glad/glad.h>
#include "gui.h"
#include "Renderer.h"
#include "ShaderProgram.h"
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <random>
#include "texturas.h"

namespace PAG {
    gui* gui::instancia = nullptr;

    gui::gui() {}
    gui::~gui() {}

    gui& gui::getInstancia() {
        if (!instancia) {
            instancia = new gui();
        }
        return *instancia;
    }

    void gui::destruirInstancia() {
        delete instancia;
        instancia = nullptr;
    }

    void gui::inicializar(GLFWwindow* window) {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.IniFilename = nullptr;
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init("#version 430");
        fileDialog.SetTitle("Seleccionar modelo 3D");
        fileDialog.SetTypeFilters({ ".obj", ".OBJ" });
        textureDialog.SetTitle("Seleccionar textura PNG");
        textureDialog.SetTypeFilters({ ".png", ".PNG" });
    }

    void gui::render() {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        const float margen = 10.0f;
        const float anchoColumna = 310.0f;
        const float espacioVertical = 6.0f;
        const ImGuiWindowFlags flagsAuto = ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove;


        float yIzq = margen;

        ImGui::SetNextWindowPos(ImVec2(margen, yIzq), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(anchoColumna, 200.0f), ImGuiCond_Once);
        ImGui::SetNextWindowCollapsed(true, ImGuiCond_Once);
        if (ImGui::Begin("Mensajes", nullptr, ImGuiWindowFlags_NoMove)) {
            ImGui::Text("%s", Renderer::getInstancia().getRendererInfo().c_str());
            ImGui::Text("%s", Renderer::getInstancia().getVendorInfo().c_str());
            ImGui::Text("%s", Renderer::getInstancia().getVersionInfo().c_str());
            ImGui::Text("%s", Renderer::getInstancia().getShadingLanguageVersionInfo().c_str());

            ImGui::BeginChild("Scroll mensajes", ImVec2(0, 0), false, ImGuiWindowFlags_HorizontalScrollbar);
            for (const auto& msg : mensajes) {
                ImGui::TextUnformatted(msg.c_str());
            }

            if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
                ImGui::SetScrollHereY(1.0f);
            }
            ImGui::EndChild();
        }
        yIzq += ImGui::GetWindowSize().y + espacioVertical;
        ImGui::End();

        ImGui::SetNextWindowPos(ImVec2(margen, yIzq), ImGuiCond_Always);
        ImGui::SetNextWindowSizeConstraints(ImVec2(anchoColumna, 0.0f), ImVec2(anchoColumna, 600.0f));
        ImGui::SetNextWindowCollapsed(true, ImGuiCond_Once);
        if (ImGui::Begin("Shader Program", nullptr, flagsAuto)) {
            ImGui::InputText("##", nombreShader, sizeof(nombreShader), ImGuiInputTextFlags_AutoSelectAll);

            if (ImGui::Button("Load")) {
                std::string error = "";
                std::string nombreStr(nombreShader);

                bool exito = ShaderProgram::getInstancia().creaShaderProgram(nombreStr, error);

                if (exito) {
                    addMensaje("EXITO: Shaders '" + nombreStr + "' compilados y enlazados.");
                } else {
                    addMensaje("ERROR: Fallo al cargar '" + nombreStr + "':\n" + error);
                }
            }
        }
        yIzq += ImGui::GetWindowSize().y + espacioVertical;
        ImGui::End();

        ImGui::SetNextWindowPos(ImVec2(margen, yIzq), ImGuiCond_Always);
        ImGui::SetNextWindowSizeConstraints(ImVec2(anchoColumna, 0.0f), ImVec2(anchoColumna, 600.0f));
        ImGui::SetNextWindowCollapsed(true, ImGuiCond_Once);
        if (ImGui::Begin("Modelos", nullptr, flagsAuto)) {
            if (ImGui::Button("Cargar modelo")) {
                fileDialog.Open();
            }

            fileDialog.Display();

            if (fileDialog.HasSelected()) {
                static std::mt19937 gen(std::random_device{}());
                std::uniform_real_distribution<float> dist(-1.5f, 1.5f);

                std::string ruta = fileDialog.GetSelected().string();

                try {
                    PAG::Model* nuevoModelo = new PAG::Model(ruta, "modelo");
                    float posX = dist(gen);
                    float posZ = dist(gen);

                    nuevoModelo->setPosition(glm::vec3(posX, 0.0f, posZ));
                    PAG::Renderer::getInstancia().addModelo(nuevoModelo);

                    addMensaje("Modelo cargado desde " + ruta);
                } catch (const std::exception& e) {
                    addMensaje("ERROR al cargar modelo: " + std::string(e.what()));
                }

                fileDialog.ClearSelected();
            }

            ImGui::Separator();

            ImGui::Text("Modelos:");
            auto& modelos = PAG::Renderer::getInstancia().getModelos();

            if (modelos.empty()) {
                ImGui::Text("No hay modelos");
            } else {
                for (size_t i = 0; i < modelos.size(); ++i) {
                    ImGui::PushID(static_cast<int>(i));

                    ImGui::BulletText("Modelo %zu: %s", i, modelos[i]->getName().c_str());
                    ImGui::SameLine();

                    if (ImGui::Button("Eliminar")) {
                        PAG::Renderer::getInstancia().removeModelo(i);
                        ImGui::PopID();
                        break;
                    }

                    ImGui::PopID();
                }
            }
        }
        yIzq += ImGui::GetWindowSize().y + espacioVertical;
        ImGui::End();

        ImGui::SetNextWindowPos(ImVec2(margen, yIzq), ImGuiCond_Always);
        ImGui::SetNextWindowSizeConstraints(ImVec2(anchoColumna, 0.0f), ImVec2(anchoColumna, 600.0f));
        ImGui::SetNextWindowCollapsed(true, ImGuiCond_Once);
        if (ImGui::Begin("Transformaciones", nullptr, flagsAuto)) {
            auto& modelos = PAG::Renderer::getInstancia().getModelos();

            if (modelos.empty()) {
                ImGui::Text("Elige un modelo para modificar");
            } else {
                static int modeloSeleccionado = 0;

                if (modeloSeleccionado >= static_cast<int>(modelos.size())) {
                    modeloSeleccionado = static_cast<int>(modelos.size()) - 1;
                }
                std::vector<std::string> nombresModelos;
                std::vector<const char*> itemsCombo;
                for (size_t i = 0; i < modelos.size(); ++i) {
                    nombresModelos.push_back("Modelo " + std::to_string(i) + ": " + modelos[i]->getName());
                }
                for (const auto& nombre : nombresModelos) {
                    itemsCombo.push_back(nombre.c_str());
                }

                ImGui::Combo("Modelo activo", &modeloSeleccionado, itemsCombo.data(), static_cast<int>(itemsCombo.size()));
                ImGui::Separator();

                PAG::Model* modeloActivo = modelos[modeloSeleccionado];

                ImGui::Text("Traslacion:");
                ImGui::DragFloat3("##Pos", &modeloActivo->getPosition().x, 0.05f);

                ImGui::Text("Rotacion:");
                ImGui::SliderFloat3("##Rot", &modeloActivo->getRotation().x, -180.0f, 180.0f);

                ImGui::Text("Escala:");
                ImGui::DragFloat3("##Esc", &modeloActivo->getScale().x, 0.01f, 0.01f, 10.0f);

                ImGui::Separator();

                ImGui::Text("Asignar material al modelo:");
                if (!_listaMateriales.empty()) {
                    std::vector<std::string> nombresMatAsig;
                    std::vector<const char*> itemsMatAsig;
                    for (size_t i = 0; i < _listaMateriales.size(); ++i) {
                        nombresMatAsig.push_back("Material " + std::to_string(i));
                    }
                    for (const auto& nombre : nombresMatAsig) {
                        itemsMatAsig.push_back(nombre.c_str());
                    }

                    ImGui::Combo("Elegir", &_matSeleccionadoAsignar, itemsMatAsig.data(), static_cast<int>(itemsMatAsig.size()));

                    if (_matSeleccionadoAsignar >= static_cast<int>(_listaMateriales.size())) _matSeleccionadoAsignar = 0;

                    if (ImGui::Button("Aplicar al Modelo Activo")) {
                        modeloActivo->setMaterial(_listaMateriales[_matSeleccionadoAsignar]);
                        addMensaje("Material asignado al modelo.");
                    }
                } else {
                    ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), "Crea un material en el Gestor primero.");
                }
            }
        }
        yIzq += ImGui::GetWindowSize().y + espacioVertical;
        ImGui::End();

        ImGui::SetNextWindowPos(ImVec2(margen, yIzq), ImGuiCond_Always);
        ImGui::SetNextWindowSizeConstraints(ImVec2(anchoColumna, 0.0f), ImVec2(anchoColumna, 600.0f));
        ImGui::SetNextWindowCollapsed(true, ImGuiCond_Once);
        if (ImGui::Begin("Gestor de Materiales", nullptr, flagsAuto)) {
            if (ImGui::Button("Crear Nuevo Material")) {
                PAG::Material nuevoMat;
                _listaMateriales.push_back(nuevoMat);
            }

            if (!_listaMateriales.empty()) {
                ImGui::Separator();

                std::vector<std::string> nombresMat;
                std::vector<const char*> itemsMat;
                for (size_t i = 0; i < _listaMateriales.size(); ++i) {
                    nombresMat.push_back("Material " + std::to_string(i));
                }
                for (const auto& nombre : nombresMat) {
                    itemsMat.push_back(nombre.c_str());
                }

                ImGui::Combo("Material a editar", &_matSeleccionadoEditor, itemsMat.data(), static_cast<int>(itemsMat.size()));

                if (_matSeleccionadoEditor >= static_cast<int>(_listaMateriales.size())) _matSeleccionadoEditor = 0;

                PAG::Material& matEditando = _listaMateriales[_matSeleccionadoEditor];

                glm::vec4 ambiente = matEditando.getAmbiente();
                glm::vec4 difuso = matEditando.getDifuso();
                glm::vec4 especular = matEditando.getEspecular();
                float brillo = matEditando.getbrillo();

                if (ImGui::ColorEdit4("Ambiente", &ambiente[0])) matEditando.setAmbiente(ambiente);
                if (ImGui::ColorEdit4("Difuso", &difuso[0])) matEditando.setDifuso(difuso);
                if (ImGui::ColorEdit4("Especular", &especular[0])) matEditando.setEspecular(especular);
                if (ImGui::SliderFloat("Brillo", &brillo, 1.0f, 128.0f)) matEditando.setbrillo(brillo);
                ImGui::Separator();
                auto& texturas = PAG::Renderer::getInstancia().getTexturas();

                std::vector<std::string> nombresTex = { "Ninguna" };
                int texActual = 0;

                for (size_t i = 0; i < texturas.size(); ++i) {
                    nombresTex.push_back("Textura " + std::to_string(i));
                    if (matEditando.getTextura() == texturas[i]) {
                        texActual = static_cast<int>(i + 1);
                    }
                }

                std::vector<const char*> itemsTex;
                for (const auto& n : nombresTex) itemsTex.push_back(n.c_str());

                if (ImGui::Combo("Textura", &texActual, itemsTex.data(), static_cast<int>(itemsTex.size()))) {
                    if (texActual == 0) {
                        matEditando.setTextura(nullptr);
                    } else {
                        matEditando.setTextura(texturas[texActual - 1]);
                    }
                }
            } else {
                ImGui::Text("Aun no hay materiales creados.");
            }
        }
        yIzq += ImGui::GetWindowSize().y + espacioVertical;
        ImGui::End();



        float xDer = ImGui::GetIO().DisplaySize.x - anchoColumna - margen;
        float yDer = margen;

        ImGui::SetNextWindowPos(ImVec2(xDer, yDer), ImGuiCond_Always);
        ImGui::SetNextWindowSizeConstraints(ImVec2(anchoColumna, 0.0f), ImVec2(anchoColumna, 600.0f));
        ImGui::SetNextWindowCollapsed(true, ImGuiCond_Once);
        if (ImGui::Begin("Fondo", nullptr, flagsAuto)) {
            static float color[4] = { 0.6f, 0.6f, 0.6f, 1.0f };
            ImGuiColorEditFlags flags = ImGuiColorEditFlags_PickerHueWheel | ImGuiColorEditFlags_AlphaBar;
            if (ImGui::ColorPicker4("Color para el fondo", color, flags)) {
                Renderer::getInstancia().ClearColor(color[0], color[1], color[2], color[3]);
            }
        }
        yDer += ImGui::GetWindowSize().y + espacioVertical;
        ImGui::End();

        ImGui::SetNextWindowPos(ImVec2(xDer, yDer), ImGuiCond_Always);
        ImGui::SetNextWindowSizeConstraints(ImVec2(anchoColumna, 0.0f), ImVec2(anchoColumna, 600.0f));
        ImGui::SetNextWindowCollapsed(true, ImGuiCond_Once);
        if (ImGui::Begin("Camera", nullptr, flagsAuto)) {
            ImGui::Checkbox("Activar controles de camara", &camaraActiva);

            if (camaraActiva) {
                const char* items[] = { "Zoom", "Pan", "Tilt", "Dolly", "Crane", "Orbit" };
                int current_item = static_cast<int>(movimientoActual);

                if (ImGui::Combo("Movimiento", &current_item, items, IM_ARRAYSIZE(items))) {
                    movimientoActual = static_cast<TipoMovimientoCamara>(current_item);
                }

                if (movimientoActual == TipoMovimientoCamara::ZOOM) {
                    static float anguloZoom = 45.0f;
                    if (ImGui::SliderFloat("Angulo", &anguloZoom, 1.0f, 179.0f)) {
                        Camara::getInstancia().aplicarZoom(glm::radians(anguloZoom));
                    }
                } else if (movimientoActual == TipoMovimientoCamara::PAN) {
                    if (ImGui::Button("izq")) { Camara::getInstancia().aplicarPan(0.05f); }
                    ImGui::SameLine();
                    if (ImGui::Button("der")) { Camara::getInstancia().aplicarPan(-0.05f); }
                } else if (movimientoActual == TipoMovimientoCamara::TILT) {
                    if (ImGui::Button("arriba")) { Camara::getInstancia().aplicarTilt(0.05f); }
                    ImGui::SameLine();
                    if (ImGui::Button("abajo")) { Camara::getInstancia().aplicarTilt(-0.05f); }
                } else if (movimientoActual == TipoMovimientoCamara::DOLLY) {
                    if (ImGui::Button("atras")) { Camara::getInstancia().aplicarDolly(0.1f, 0.0); }
                    if (ImGui::Button("izq")) { Camara::getInstancia().aplicarDolly(0.0f, 0.1f); }
                    ImGui::SameLine();
                    if (ImGui::Button("derecha")) { Camara::getInstancia().aplicarDolly(0.0f, -0.1f); }
                    if (ImGui::Button("frente")) { Camara::getInstancia().aplicarDolly(-0.1f, 0.0f); }
                } else if (movimientoActual == TipoMovimientoCamara::CRANE) {
                    if (ImGui::Button("arriba")) { Camara::getInstancia().aplicarCrane(0.1f); }
                    if (ImGui::Button("abajo")) { Camara::getInstancia().aplicarCrane(-0.1f); }
                } else if (movimientoActual == TipoMovimientoCamara::ORBIT) {
                    ImGui::Text("Latitud");
                    if (ImGui::Button("norte")) { Camara::getInstancia().aplicarOrbit(0.05f, 0.0f); }
                    ImGui::SameLine();
                    if (ImGui::Button("sur")) { Camara::getInstancia().aplicarOrbit(-0.05f, 0.0f); }
                    ImGui::Text("Longitud");
                    if (ImGui::Button("oeste")) { Camara::getInstancia().aplicarOrbit(0.0f, 0.05f); }
                    ImGui::SameLine();
                    if (ImGui::Button("este")) { Camara::getInstancia().aplicarOrbit(0.0f, -0.05f); }
                }
            }
        }
        yDer += ImGui::GetWindowSize().y + espacioVertical;
        ImGui::End();

        ImGui::SetNextWindowPos(ImVec2(xDer, yDer), ImGuiCond_Always);
        ImGui::SetNextWindowSizeConstraints(ImVec2(anchoColumna, 0.0f), ImVec2(anchoColumna, 600.0f));
        ImGui::SetNextWindowCollapsed(true, ImGuiCond_Once);
        if (ImGui::Begin("Visualizacion", nullptr, flagsAuto)) {
                const char* modos[] = { "Alambre", "Solido", "Textura" };
                int modoActual = static_cast<int>(PAG::Renderer::getInstancia().getModoVisualizacion());

                if (ImGui::Combo("Modo", &modoActual, modos, IM_ARRAYSIZE(modos))) {
                    PAG::Renderer::getInstancia().setModoVisualizacion(static_cast<PAG::ModoVisualizacion>(modoActual));
                }
            }

        yDer += ImGui::GetWindowSize().y + espacioVertical;
        ImGui::End();

        ImGui::SetNextWindowPos(ImVec2(xDer, yDer), ImGuiCond_Always);
        ImGui::SetNextWindowSizeConstraints(ImVec2(anchoColumna, 0.0f), ImVec2(anchoColumna, 600.0f));
        ImGui::SetNextWindowCollapsed(true, ImGuiCond_Once);
        if (ImGui::Begin("Luces", nullptr, flagsAuto)) {
            if (ImGui::Button("Crear Nueva Luz")) {
                PAG::Renderer::getInstancia().addLuz(PAG::Luz());
            }

            auto& luces = PAG::Renderer::getInstancia().getLuces();

            if (luces.empty()) {
                ImGui::Text("No hay luces creadas.");
            } else {
                ImGui::Separator();

                static int luzSeleccionada = 0;
                if (luzSeleccionada >= static_cast<int>(luces.size())) {
                    luzSeleccionada = static_cast<int>(luces.size()) - 1;
                }

                std::vector<std::string> nombresLuces;
                std::vector<const char*> itemsLuces;
                for (size_t i = 0; i < luces.size(); ++i) {
                    nombresLuces.push_back("Luz " + std::to_string(i));
                }
                for (const auto& nombre : nombresLuces) {
                    itemsLuces.push_back(nombre.c_str());
                }

                ImGui::Combo("Luz activa", &luzSeleccionada, itemsLuces.data(), static_cast<int>(itemsLuces.size()));

                if (ImGui::Button("Eliminar Luz")) {
                    PAG::Renderer::getInstancia().removeLuz(luzSeleccionada);
                    if (luzSeleccionada > 0) luzSeleccionada--;
                } else {
                    ImGui::Separator();

                    PAG::Luz& luzActiva = luces[luzSeleccionada];

                    bool activa = luzActiva.isActiva();
                    if (ImGui::Checkbox("Encendida", &activa)) {
                        luzActiva.setActiva(activa);
                    }

                    const char* tipos[] = { "Ambiente", "Puntual", "Direccional", "Foco" };
                    int tipoActual = static_cast<int>(luzActiva.getTipo());
                    if (ImGui::Combo("Tipo", &tipoActual, tipos, IM_ARRAYSIZE(tipos))) {
                        luzActiva.setTipo(static_cast<PAG::TipoLuz>(tipoActual));
                    }

                    PAG::TipoLuz tipo = luzActiva.getTipo();

                    if (tipo == PAG::TipoLuz::AMBIENTE) {
                        glm::vec3 Ia = luzActiva.getIa();
                        if (ImGui::ColorEdit3("Ia", &Ia[0])) luzActiva.setIa(Ia);
                    } else {
                        glm::vec3 Id = luzActiva.getId();
                        glm::vec3 Is = luzActiva.getIs();
                        if (ImGui::ColorEdit3("Id", &Id[0])) luzActiva.setId(Id);
                        if (ImGui::ColorEdit3("Is", &Is[0])) luzActiva.setIs(Is);
                    }

                    if (tipo == PAG::TipoLuz::PUNTUAL || tipo == PAG::TipoLuz::FOCO) {
                        glm::vec3 pos = luzActiva.getPosicion();
                        if (ImGui::DragFloat3("Posicion", &pos[0], 0.1f)) luzActiva.setPosicion(pos);
                    }

                    if (tipo == PAG::TipoLuz::DIRECCIONAL || tipo == PAG::TipoLuz::FOCO) {
                        glm::vec3 dir = luzActiva.getDireccion();
                        if (ImGui::DragFloat3("Direccion", &dir[0], 0.05f)) luzActiva.setDireccion(dir);
                    }

                    if (tipo == PAG::TipoLuz::FOCO) {
                        float gamma = luzActiva.getGamma();
                        float s = luzActiva.getS();
                        if (ImGui::SliderFloat("Gamma", &gamma, 0.0f, 90.0f)) luzActiva.setGamma(gamma);
                        if (ImGui::SliderFloat("Suavizado", &s, 1.0f, 128.0f)) luzActiva.setS(s);
                    }
                }
            }
        }
        ImGui::End();


        ImGui::SetNextWindowPos(ImVec2(margen, yIzq), ImGuiCond_Always);
ImGui::SetNextWindowSizeConstraints(ImVec2(anchoColumna, 0.0f), ImVec2(anchoColumna, 600.0f));
ImGui::SetNextWindowCollapsed(true, ImGuiCond_Once);
if (ImGui::Begin("Texturas", nullptr, flagsAuto)) {
    if (ImGui::Button("Cargar textura PNG")) {
        textureDialog.Open();
    }

    textureDialog.Display();

    if (textureDialog.HasSelected()) {
        std::string ruta = textureDialog.GetSelected().string();
        try {
            PAG::Textura* nuevaTex = new PAG::Textura(ruta);
            PAG::Renderer::getInstancia().addTextura(nuevaTex);
            addMensaje("Textura cargada desde " + ruta);
        } catch (const std::exception& e) {
            addMensaje("ERROR al cargar textura: " + std::string(e.what()));
        }
        textureDialog.ClearSelected();
    }

    ImGui::Separator();
    auto& texturas = PAG::Renderer::getInstancia().getTexturas();

    if (texturas.empty()) {
        ImGui::Text("No hay texturas cargadas.");
    } else {
        for (size_t i = 0; i < texturas.size(); ++i) {
            ImGui::PushID(static_cast<int>(i));
            ImGui::BulletText("Textura %zu", i);
            ImGui::SameLine();
            if (ImGui::Button("Eliminar")) {
                PAG::Textura* texAEliminar = texturas[i];

                for (auto& mat : _listaMateriales) {
                    if (mat.getTextura() == texAEliminar) mat.setTextura(nullptr);
                }
                for (auto* mod : PAG::Renderer::getInstancia().getModelos()) {
                    if (mod->getMaterial().getTextura() == texAEliminar) {
                        PAG::Material matCopia = mod->getMaterial();
                        matCopia.setTextura(nullptr);
                        mod->setMaterial(matCopia);
                    }
                }
                PAG::Renderer::getInstancia().removeTextura(i);
                ImGui::PopID();
                break;
            }
            ImGui::PopID();
        }
    }
}
ImGui::End();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    void gui::finalizar() {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }

    bool gui::capturaRaton() {
        return ImGui::GetIO().WantCaptureMouse;
    }

    bool gui::capturaTeclado() {
        return ImGui::GetIO().WantCaptureKeyboard;
    }

    void gui::addMensaje(const std::string& texto) {
        mensajes.push_back(texto);
    }
}