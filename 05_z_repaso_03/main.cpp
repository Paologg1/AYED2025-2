// Estás trabajando en un videojuego de aventura y necesitas un sistema de inventario que pueda manejar diferentes 
// tipos de objetos. Para asegurar que los datos estén bien organizados y evitar errores, usarás un enum para 
// clasificar los ítems. Tu tarea es:
// Crear una enum llamada TipoItem que defina las siguientes categorías de ítems: Arma, Armadura, Pocion, y Gema. 💎
// Crear una clase base llamada Item que contenga un nombre (std::string), un precio (double), y el TipoItem del 
// objeto.
// Implementar dos clases hijas que hereden de Item:
// - Arma: Un arma tiene un daño (int). Su constructor debe inicializar el tipo de ítem a TipoItem::Arma.
// - Pocion: Una poción tiene una cantidad de curación (int). Su constructor debe inicializar el tipo de ítem a
// TipoItem::Pocion.
// Crea un método virtual en la clase base Item llamado mostrarInformacion() que imprima los datos básicos del 
// ítem (nombre, precio y tipo).
// Sobrescribe este método en las clases hijas para que impriman su información específica (el daño en Arma o 
// la curación en Pocion) además de la información básica.
// En main, utiliza punteros a la clase base para instanciar objetos de las clases derivadas y luego llama 
// al método mostrarInformacion() a través de los punteros para demostrar el polimorfismo.
#include <iostream>
using namespace std;

enum class TipoItem{
    Arma,
    Armadura,
    Pocion,
    Gema
};
string TipoItemToString (TipoItem TipoItem){
    switch (TipoItem)
    {
    case TipoItem::Arma:
        return "Arma";
        break;
    case TipoItem::Armadura:
        return "Armadura";
        break;
    case TipoItem::Pocion:
        return "Pocion";
        break;
    case TipoItem::Gema:
        return "Gema";
        break;
    default:
        return "Tipo de item desconocido.";
        break;
    }
};

class Item {
    protected:
        string nombre;
        double precio;
        TipoItem tipo;
    public:
        Item (string nombre, double precio, TipoItem tipo): nombre(nombre), precio(precio), tipo(tipo){};
        virtual ~Item(){}

        virtual void mostrarInformacion(){
            cout << "Nombre: " << nombre;
            cout << "Precio: " << precio;
            cout << "Tipo: " << TipoItemToString(tipo) << endl;
    }
};

class Arma: public Item {
    int danio;
    public: 
        Arma(const string& nombre,  double precio, int danio): Item(nombre, precio, TipoItem::Arma), danio(danio) {};
        void mostrarInformacion() override {
            Item::mostrarInformacion();
            cout << "Danio: "<< danio << endl;
        };
};

class Pocion: public Item {
    int curacion;
    public:
        Pocion(const string& nombre, double precio,int curacion): Item(nombre, precio, TipoItem::Pocion), curacion(curacion){};
        void mostrarInformacion() override{
            cout << "Curacion: " << curacion << endl;
        };
};

int main(){
    
};