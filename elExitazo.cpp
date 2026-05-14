// =======================================
// Sistema realizado por: Fredwil Márquez
// =======================================

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

static void limpiarCinSiFallo() {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Texto legal: modifica anio y titulo si hace falta.
static void mostrarDerechosDeAutor() {
    const char* anio = "2026";
    const char* tituloPrograma = "El Exitazo";
    const char* autor = "Fredwil Márquez";

    cout << "\n----------------------------------------" << endl;
    cout << "Derechos de autor (c) " << anio << " " << autor << "." << endl;
    cout << "Programa: \"" << tituloPrograma << "\"." << endl;
    cout << "Prohibida su reproduccion o distribucion sin autorizacion." << endl;
    cout << "----------------------------------------" << endl;
}

// =======================================
// Acá declaramos las variables
// =======================================

const double IVA = 0.19;
const int MAX_ITEMS = 100;
const int N_PRODUCTOS_CATEGORIA = 3;

// =======================================
// Acá declaramos la clase padre de todod el codigo
// =======================================

class Producto {
protected:
    string nombre;
    double precio;
    int cantidadDisponible;
    string unidadMedida;

public:
    Producto() {
        nombre = "";
        precio = 0;
        cantidadDisponible = 0;
        unidadMedida = "";
    }

    Producto(string n, double p, int c, string u) {
        nombre = n;
        precio = p;
        cantidadDisponible = c;
        unidadMedida = u;
    }

    virtual ~Producto() {}

    string getNombre() { return nombre; }
    double getPrecio() { return precio; }
    int getCantidadDisponible() { return cantidadDisponible; }
    string getUnidadMedida() { return unidadMedida; }

    void descontarCantidad(int c) { cantidadDisponible = cantidadDisponible - c; }

    virtual void mostrarDatoPropio() = 0;

    void mostrarBase() {
        cout << "Nombre: " << nombre << endl;
        cout << "Precio: $" << fixed << setprecision(2) << precio << endl;
        cout << "Cantidad: " << cantidadDisponible << " " << unidadMedida << endl;
    }
};

// =======================================
// Por acá declaramos las clases hijas
// =======================================

class Panaderia : public Producto {
private:
    string tipoPan;

public:
    Panaderia() {}

    Panaderia(string n, double p, int c, string u, string tp) : Producto(n, p, c, u) { tipoPan = tp; }

    void mostrarDatoPropio() { cout << "Tipo_Pan: " << tipoPan << endl; }
};

class Carnes : public Producto {
private:
    string tipoCarne;
    string tipoCorte;

public:
    Carnes() {}

    Carnes(string n, double p, int c, string u, string tc, string tco) : Producto(n, p, c, u) {
        tipoCarne = tc;
        tipoCorte = tco;
    }

    void mostrarDatoPropio() {
        cout << "Tipo_Carne: " << tipoCarne << endl;
        cout << "Tipo_Corte: " << tipoCorte << endl;
    }
};

class Lacteos : public Producto {
private:
    string tipoLacteo;
    string fechaVencimiento;

public:
    Lacteos() {}

    Lacteos(string n, double p, int c, string u, string tl, string fv) : Producto(n, p, c, u) {
        tipoLacteo = tl;
        fechaVencimiento = fv;
    }

    void mostrarDatoPropio() {
        cout << "Tipo_Lacteo: " << tipoLacteo << endl;
        cout << "Fecha_Vencimiento: " << fechaVencimiento << endl;
    }
};

class Ferreteria : public Producto {
private:
    string tipoHerramienta;
    string material;

public:
    Ferreteria() {}

    Ferreteria(string n, double p, int c, string u, string th, string m) : Producto(n, p, c, u) {
        tipoHerramienta = th;
        material = m;
    }

    void mostrarDatoPropio() {
        cout << "Tipo_Herramienta: " << tipoHerramienta << endl;
        cout << "Material: " << material << endl;
    }
};

class Jugueteria : public Producto {
private:
    string tipoJuguete;
    int edadRecomendada;

public:
    Jugueteria() {}

    Jugueteria(string n, double p, int c, string u, string tj, int er) : Producto(n, p, c, u) {
        tipoJuguete = tj;
        edadRecomendada = er;
    }

    void mostrarDatoPropio() {
        cout << "Tipo_Juguete: " << tipoJuguete << endl;
        cout << "Edad_Recomendada: " << edadRecomendada << " anios" << endl;
    }
};

class AseoPersonal : public Producto {
    private:
    string tipoProducto;

    public: AseoPersonal() {}

    AseoPersonal(string n, double p, int c, string u, string tp) : Producto(n, p, c, u) {
        tipoProducto = tp;}

        void mostrarDatoPropio() { cout << "Tipo_Producto: " << tipoProducto << endl; }
    };

class Usuario{ 
    private:
    string nombreCompleto;
    string cedula;
    string telefono;
    string correo;
    string usuario;
    string contrasena;

// ==============================================================================    
// A partir de acá empezamos a programar todo el apartado del registro
// ============================================================================== 

    public:
    void registrar(){
        cout << "\n === REGISTRO ===" << endl;
        cin.ignore();
        cout << "Nombre completo:";
        getline(cin, nombreCompleto);
        cout << "Cedula: ";
        getline(cin, cedula);
        cout <<"Telefono: ";
        getline(cin, telefono);
        cout <<"Correo: ";
        getline(cin, correo);
        cout<<"Usuario: ";
        getline(cin, usuario);
        cout <<"Contrasena: ";
        getline(cin, contrasena);
        cout <<"Registro exitoso" << endl;
    }
    bool login() {
        string u, c;
        cin.ignore();               // Este apartado pertenece al inicio de sesion del codigo
        cout << "\n === INICIO DE SESION ===" << endl;
        cout << "Usuario: ";
        getline(cin, u);
        cout << "Contrasena: ";
        getline(cin, c);

        if (u == usuario && c == contrasena) {
            cout << "Inicio de sesion correcto" << endl;
            return true;
    }

    cout << "Usuario o contrasena incorrectos" << endl;
    return false;
}
};

// Inventario: productos por categoria, carrito y flujo de compra/facturacion (antes funciones sueltas + logica en main).
class Inventario {
private:
    Panaderia pan1, pan2, pan3;
    Carnes car1, car2, car3;
    Lacteos lac1, lac2, lac3;
    Ferreteria her1, her2, her3;
    Jugueteria jug1, jug2, jug3;
    AseoPersonal ase1, ase2, ase3;
    Producto* panaderia[N_PRODUCTOS_CATEGORIA];
    Producto* carnes[N_PRODUCTOS_CATEGORIA];
    Producto* lacteos[N_PRODUCTOS_CATEGORIA];
    Producto* ferreteria[N_PRODUCTOS_CATEGORIA];
    Producto* jugueteria[N_PRODUCTOS_CATEGORIA];
    Producto* aseo[N_PRODUCTOS_CATEGORIA];

    string nombresCarrito[MAX_ITEMS];
    int cantidadesCarrito[MAX_ITEMS];
    double preciosCarrito[MAX_ITEMS];
    int itemsCarrito;
    double subtotalAcumulado;

    void mostrarProducto(Producto* p);
    void mostrarSubmenu(Producto* categoria[], int tam, const string& titulo);
    void comprarEnCategoria(Producto* categoria[], int tam, const string& nombreCategoria);
    void facturar();
    void cargarPredeterminados();

public:
    Inventario();
    void ejecutarMenu(Usuario& u);
};

void Inventario::mostrarProducto(Producto* p) {
    p->mostrarBase();
    p->mostrarDatoPropio();
}

void Inventario::mostrarSubmenu(Producto* categoria[], int tam, const string& titulo) {
    cout << "\n--- " << titulo << " ---" << endl;
    for (int i = 0; i < tam; i++) {
        cout << "\nProducto " << (i + 1) << endl;
        mostrarProducto(categoria[i]);
    }
}

void Inventario::comprarEnCategoria(Producto* categoria[], int tam, const string& nombreCategoria) {
    int opcionProducto;
    int cantidadCompra;
    double subtotal;

    mostrarSubmenu(categoria, tam, nombreCategoria);
    cout << "\nSeleccione producto (1- " << tam << "): ";
    if (!(cin >> opcionProducto)) {
        limpiarCinSiFallo();
        cout << "Entrada invalida." << endl;
        return;
    }

    if (opcionProducto < 1 || opcionProducto > tam) {
        cout << "Opcion Invalida." << endl;
        return;
    }

    Producto* p = categoria[opcionProducto - 1];
    cout << "Cantidad a Comprar: ";
    if (!(cin >> cantidadCompra)) {
        limpiarCinSiFallo();
        cout << "Entrada invalida." << endl;
        return;
    }

    if (cantidadCompra <= 0 || cantidadCompra > p->getCantidadDisponible()) {
        cout << "Cantidad invalida o no disponible." << endl;
        return;
    }

    subtotal = cantidadCompra * p->getPrecio();
    p->descontarCantidad(cantidadCompra);

    nombresCarrito[itemsCarrito] = p->getNombre();
    cantidadesCarrito[itemsCarrito] = cantidadCompra;
    preciosCarrito[itemsCarrito] = p->getPrecio();
    itemsCarrito++;

    subtotalAcumulado = subtotalAcumulado + subtotal;

    cout << "Producto agregado. Subtotal item $" << subtotal << endl;
}

void Inventario::facturar() {
    if (itemsCarrito == 0) {
        cout << "\nNo hay compras registradas." << endl;
        return;
    }

    double iva = subtotalAcumulado * IVA;
    double total = subtotalAcumulado + iva;
    int formaPago;
    cout << "\n========= FACTURA =========" << endl;
    for (int i = 0; i < itemsCarrito; i++) {
        cout << "Producto: " << nombresCarrito[i] << endl;
        cout << "Cantidad: " << cantidadesCarrito[i] << endl;
        cout << "Precio unitario: $" << preciosCarrito[i] << endl;
        cout << "Subtotal item: $" << (cantidadesCarrito[i] * preciosCarrito[i]) << endl;
        cout << "-----------------------------" << endl;
    }

    cout << "Subtotal acumulado: $" << subtotalAcumulado << endl;
    cout << "IVA (19%): $" << iva << endl;
    cout << "TOTAL: $" << total << endl;

    cout << "\nFormas de pago" << endl;
    cout << "1. Efectivo" << endl;
    cout << "2. Tarjeta debito" << endl;
    cout << "3. Tarjeta credito" << endl;
    cout << "4. Transferencia" << endl;
    cout << "Seleccione: ";
    if (!(cin >> formaPago)) {
        limpiarCinSiFallo();
        cout << "Entrada invalida." << endl;
        return;
    }

    switch (formaPago) {
        case 1:
            cout << "Pago en efectivo registrado." << endl;
            break;
        case 2:
            cout << "Pago con tarjeta debito registrado." << endl;
            break;
        case 3:
            cout << "Pago con tarjeta credito registrado." << endl;
            break;
        case 4:
            cout << "Pago por transferencia registrado." << endl;
            break;
        default:
            cout << "Forma de pago invalida." << endl;
            break;
    }
}

void Inventario::cargarPredeterminados() {
    pan1 = Panaderia("Pan Frances", 1200, 50, "unidad", "Blanco");
    pan2 = Panaderia("Croissant", 2500, 50, "unidad", "Hojaldre");
    pan3 = Panaderia("Pan integral", 1800, 50, "unidad", "Integral");
    panaderia[0] = &pan1;
    panaderia[1] = &pan2;
    panaderia[2] = &pan3;

    car1 = Carnes("res Premium", 18000, 20, "kg", "Res", "Lomo");
    car2 = Carnes("Pechuga pollo", 14000, 25, "kg", "Pollo", "Filete");
    car3 = Carnes("Cerdo", 15000, 18, "kg", "Cerdo", "Costilla");
    carnes[0] = &car1;
    carnes[1] = &car2;
    carnes[2] = &car3;

    lac1 = Lacteos("Leche entera", 4200, 60, "litro", "Leche", "2026-08-10");
    lac2 = Lacteos("Queso campesino", 9800, 30, "unidad", "Queso", "2026-07-20");
    lac3 = Lacteos("Yogurt natural", 3200, 50, "unidad", "Yogurt", "2026-06-30");
    lacteos[0] = &lac1;
    lacteos[1] = &lac2;
    lacteos[2] = &lac3;

    her1 = Ferreteria("Martillo", 22000, 15, "unidad", "Golpe", "Acero");
    her2 = Ferreteria("Destornillador", 12000, 20, "unidad", "Manual", "Cromo");
    her3 = Ferreteria("Taladro", 180000, 8, "unidad", "Electrica", "Acero");
    ferreteria[0] = &her1;
    ferreteria[1] = &her2;
    ferreteria[2] = &her3;

    jug1 = Jugueteria("Carro control", 85000, 10, "unidad", "Electronico", 8);
    jug2 = Jugueteria("Muñeca", 45000, 15, "unidad", "Didactico", 5);
    jug3 = Jugueteria("Bloques", 38000, 18, "unidad", "Construcción", 4);
    jugueteria[0] = &jug1;
    jugueteria[1] = &jug2;
    jugueteria[2] = &jug3;

    ase1 = AseoPersonal("Jabon antibacterial", 5500, 35, "unidad", "Higuene corporal");
    ase2 = AseoPersonal("Shampoo", 14000, 25, "unidad", "Cabello");
    ase3 = AseoPersonal("Crema dental", 7500, 30, "unidad", "Cuidado oral");
    aseo[0] = &ase1;
    aseo[1] = &ase2;
    aseo[2] = &ase3;
}

Inventario::Inventario() : itemsCarrito(0), subtotalAcumulado(0) {
    cargarPredeterminados();
}

void Inventario::ejecutarMenu(Usuario& u) {
    bool registrado = false;
    bool sesion = false;
    int opcion = 0;

    while (opcion != 10) {
        cout << "\n ===== EL EXITAZO ====" << endl;
        cout << "1. Registrar usuario" << endl;
        cout << "2. Iniciar sesion" << endl;
        cout << "3. Panaderia" << endl;
        cout << "4. Carnes" << endl;
        cout << "5. Lacteos" << endl;
        cout << "6. Ferreteria" << endl;
        cout << "7. Jugueteria" << endl;
        cout << "8. Aseo personal" << endl;
        cout << "9. Facturar" << endl;
        cout << "10. Salir" << endl;
        cout << "Seleccione: ";
        if (!(cin >> opcion)) {
            limpiarCinSiFallo();
            cout << "Entrada invalida. Escriba un numero del 1 al 10." << endl;
            continue;
        }

        switch (opcion) {
            case 1:
                u.registrar();
                registrado = true;
                break;
            case 2:
                if (registrado) {
                    sesion = u.login();
                } else {
                    cout << "Primero debes registrarte." << endl;
                }
                break;
            case 3:
                if (sesion) {
                    comprarEnCategoria(panaderia, N_PRODUCTOS_CATEGORIA, "Panaderia");
                } else {
                    cout << "Debes iniciar sesion para comprar." << endl;
                }
                break;
            case 4:
                if (sesion) {
                    comprarEnCategoria(carnes, N_PRODUCTOS_CATEGORIA, "Carnes");
                } else {
                    cout << "Debes Iniciar sesion para comprar." << endl;
                }
                break;
            case 5:
                if (sesion) {
                    comprarEnCategoria(lacteos, N_PRODUCTOS_CATEGORIA, "Lacteos");
                } else {
                    cout << "Debes iniciar sesion para comprar." << endl;
                }
                break;
            case 6:
                if (sesion) {
                    comprarEnCategoria(ferreteria, N_PRODUCTOS_CATEGORIA, "Ferreteria");
                } else {
                    cout << "Debes iniciar sesion para comprar." << endl;
                }
                break;
            case 7:
                if (sesion) {
                    comprarEnCategoria(jugueteria, N_PRODUCTOS_CATEGORIA, "Jugueteria");
                } else {
                    cout << "Debes iniciar sesion para comprar." << endl;
                }
                break;
            case 8:
                if (sesion) {
                    comprarEnCategoria(aseo, N_PRODUCTOS_CATEGORIA, "Aseo personal");
                } else {
                    cout << "Debes iniciar sesion para comprar." << endl;
                }
                break;
            case 9:
                if (sesion) {
                    facturar();
                } else {
                    cout << "Debes iniciar sesion para facturar." << endl;
                }
                break;
            case 10:
                cout << "\nGracias por visitar El Exitazo." << endl;
                mostrarDerechosDeAutor();
                break;
            default:
                cout << "Opción invalida." << endl;
                break;
        }
    }
}

int main() {
    Inventario inventario;
    Usuario usuario;
    inventario.ejecutarMenu(usuario);
    return 0;
}