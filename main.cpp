#include <gtkmm.h>
#include <iostream>
#include <string>

class Puerto : public Gtk::EventBox {
public:
    Puerto(std::string color) {
        set_size_request(25, 25);
        set_visible_window(true); 

        auto context = get_style_context();
        auto provider = Gtk::CssProvider::create();
        
        // border-radius: 3px para que sean rectangulares con esquinas suaves
        std::string css = 
            "* {" 
            "  background-color: " + color + ";" +
            "  border-radius: 3px;" + 
            "  min-width: 25px;" +
            "  min-height: 25px;" +
            "  border: 1px solid #000;" +
            "}";

        try {
            provider->load_from_data(css);
            context->add_provider(provider, GTK_STYLE_PROVIDER_PRIORITY_USER);
        } catch (const Gtk::CssProviderError& ex) { // Corregido: catch
            std::cerr << "Error CSS: " << ex.what() << std::endl;
        }
    }
};

class nodo_suma : public Gtk::Frame {
private:
    Gtk::Grid layout; 
    Gtk::Label lbl_titulo{"SUMA"};
    Gtk::Label lbl_res{"0.0"};
    Puerto port_in_a{"#452222"}; 
    Puerto port_in_b{"#152412"}; 
    Puerto port_out{"#304c5c"}; 

public:
    nodo_suma() {
        auto context = get_style_context();
        auto provider = Gtk::CssProvider::create();
        
        std::string css = 
            "frame { "
            "  border: 3px solid #555;" 
            "  border-radius: 10px;"
            "  background-color: #090d0f;" 
            "}";
        
        provider->load_from_data(css);
        context->add_provider(provider, GTK_STYLE_PROVIDER_PRIORITY_USER);
        set_shadow_type(Gtk::SHADOW_NONE); // Mejor NONE si usas CSS para el borde

        layout.set_column_spacing(15);
        layout.set_row_spacing(10);
        layout.set_border_width(10); // Margen interno general

        layout.attach(lbl_titulo, 1, 0, 1, 1);
        layout.attach(port_in_a, 0, 1, 1, 1);
        layout.attach(*Gtk::make_managed<Gtk::Label>("A"), 1, 1, 1, 1);
        layout.attach(port_in_b, 0, 2, 1, 1);
        layout.attach(*Gtk::make_managed<Gtk::Label>("B"), 1, 2, 1, 1);
        layout.attach(*Gtk::make_managed<Gtk::Label>("Out"), 2, 1, 1, 1);
        layout.attach(port_out, 3, 1, 1, 1);
        layout.attach(lbl_res, 1, 3, 1, 1);

        add(layout); // Corregido: falta ;
        show_all_children();
    }
};

class nodo_numero : public Gtk::Frame {
private:
    Gtk::Grid layout;
    Gtk::Label lbl_titulo{"Numero"};
    Gtk::Label lbl_res{"10.5"};
    Puerto port_out{"#304c5c"}; // Corregido: Puerto con P mayúscula
public: 
    nodo_numero() {
        auto context = get_style_context();
        auto provider = Gtk::CssProvider::create();
        std::string css =          
            "frame { "
            "  border: 3px solid #555;"
            "  border-radius: 10px;"
            "  background-color: #090d0f;"
            "}";
        provider->load_from_data(css);
        context->add_provider(provider, GTK_STYLE_PROVIDER_PRIORITY_USER);
        set_shadow_type(Gtk::SHADOW_NONE); 
        
        layout.set_column_spacing(15);
        layout.set_row_spacing(10);
        layout.set_border_width(10);
            
        layout.attach(lbl_titulo, 1, 0, 1, 1);
        layout.attach(*Gtk::make_managed<Gtk::Label>("Out"), 2, 1, 1, 1); // Corregido: falta ;
        layout.attach(port_out, 3, 1, 1, 1);
        layout.attach(lbl_res, 1, 3, 1, 1); 
        
        add(layout); // Corregido: falta ;
        show_all_children();
    }
};
class Escena : public Gtk::Window {
    Gtk::Box h_box{Gtk::ORIENTATION_HORIZONTAL};
    Gtk::Fixed lienzo;
    Gtk::TextView area_texto; 
    Gtk::ScrolledWindow scroll_texto;
    
    nodo_suma a_suma;
    nodo_numero a_numero;

    public:
        Escena() {
            set_title("Editor de Nodos - Manuel");
            set_default_size(900, 600);

            // --- 1. CONFIGURACIÓN DEL ÁREA DE TEXTO (EDITOR) ---
            scroll_texto.add(area_texto);
            scroll_texto.set_policy(Gtk::POLICY_AUTOMATIC, Gtk::POLICY_AUTOMATIC);
            scroll_texto.set_size_request(250, -1); // Ancho del panel lateral

            // Estilo CSS para el editor
            auto context = area_texto.get_style_context();
            auto provider = Gtk::CssProvider::create();
            
            // Explicación del CSS:
            // textview: El contenedor
            // text: El área donde se escribe
            // border: El borde lateral izquierdo para separar del lienzo
            std::string css = 
                "textview text {"
                "  background-color: #090d0f;" 
                "  color: #d4d4d4;"            // Texto gris claro
                "  font-size: 11pt;"
                "  padding: 10px;"
                "}"
                "textview {"
                "  border-left: 2px solid #333;" // Borde sutil para separar
                "}";

            provider->load_from_data(css);
            context->add_provider(provider, GTK_STYLE_PROVIDER_PRIORITY_USER);

            // --- 2. ORGANIZACIÓN DEL LAYOUT ---
            // lienzo (izquierda, expandible), scroll_texto (derecha, fijo)
            h_box.pack_start(lienzo, true, true); 
            h_box.pack_end(scroll_texto, false, false);
            add(h_box);

            // --- 3. ELEMENTOS DEL LIENZO ---

            show_all_children();
            this->signal_key_press_event().connect(sigc::mem_fun(*this, &Escena::on_key_pressed), false);
        }
    protected:
        bool on_key_pressed(GdkEventKey* key_event) {
            // Verificar si se presionó la tecla F2
            if (key_event->keyval == GDK_KEY_F2) {
                ejecutar_comandos();
                return true; // Evento manejado
            }
            return false;
        }

        void ejecutar_comandos() {
            // Obtener todo el texto del buffer
            std::string contenido = area_texto.get_buffer()->get_text();
            std::stringstream ss(contenido);
            std::string linea;

            int y_offset = 50; // Para no encimar los nodos creados

            // Leer línea por línea
            while (std::getline(ss, linea)) {
                // Limpiar espacios en blanco al inicio/final si fuera necesario
                
                if (linea == "createNode('suma')") {
                    // Crear un nuevo nodo dinámicamente
                    // Usamos Gtk::make_managed para que GTK maneje la memoria
                    auto nuevo_nodo = Gtk::make_managed<nodo_suma>();
                    
                    // Lo ponemos en una posición arbitraria o calculada
                    lienzo.put(*nuevo_nodo, 400, y_offset);
                    y_offset += 150; // Bajar la posición para el siguiente
                    
                    std::cout << "Comando detectado: Creando nodo suma..." << std::endl;
                }
                // Puedes agregar más comandos aquí: else if (linea == "...")
            }

            // Forzar a la escena a mostrar los nuevos hijos
            lienzo.show_all();
        }
};

int main(int argc, char** argv) {
    auto app = Gtk::Application::create(argc, argv, "org.nodes.manu");
    Escena win;
    return app->run(win);
}
