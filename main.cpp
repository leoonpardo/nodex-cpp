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
    Gtk::Fixed lienzo;
    nodo_suma a_suma;
    nodo_numero a_numero;
public:
    Escena() {
        set_title("Editor de Nodos - Manuel");
        set_default_size(600, 400);
        add(lienzo);
        lienzo.put(a_suma, 260, 50);
        lienzo.put(a_numero, 50, 50);       
        show_all_children();
    }
};

int main(int argc, char** argv) {
    auto app = Gtk::Application::create(argc, argv, "org.nodes.manu");
    Escena win;
    return app->run(win);
}
