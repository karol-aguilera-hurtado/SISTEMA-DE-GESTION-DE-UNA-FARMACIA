#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <cstdio>
#include <limits>
using namespace std;

// ==========================================
// ESTRUCTURAS
// ==========================================

struct Producto
{
    int id;
    string nombre;
    int cantidad;
    int cantidadMinima;
    double precio;
    string caducidad;
    string proveedor;

    union IdentificadorInterno
    {
        int codigoBarras;
        int loteMedicamento;
    } idInterno;
};

struct Cliente
{
    int id;
    string nombre;
    int prioridad;
};

struct Empleado
{
    int id;
    string nombre;
    string puesto;
};

struct Devolucion
{
    int idDevolucion;
    int idProducto;
    int cantidad;
    string motivo;
};

// ==========================================
// PILA
// ==========================================

struct NodoPila
{
    string registro;
    NodoPila* siguiente;
};

class PilaHistorial
{
private:
    NodoPila* tope;

public:

    PilaHistorial()
    {
        tope = NULL;
    }

    ~PilaHistorial()
    {
        while(tope)
        {
            NodoPila* aux = tope;
            tope = tope->siguiente;
            delete aux;
        }
    }

    void push(string reg)
    {
        NodoPila* nuevo = new NodoPila;

        nuevo->registro = reg;
        nuevo->siguiente = tope;

        tope = nuevo;
    }

    void mostrar()
    {
        if (!tope)
        {
            cout << "Historial vacio.\n";
            return;
        }

        NodoPila* aux = tope;

        while (aux)
        {
            cout << aux->registro << endl;
            aux = aux->siguiente;
        }
    }
};

// ==========================================
// COLA PRIORITARIA
// ==========================================

struct NodoCola
{
    Cliente cliente;
    NodoCola* siguiente;
};

class ColaClientes
{
private:
    NodoCola* frente;

public:

    ColaClientes()
    {
        frente = NULL;
    }

    void insertar(Cliente c)
    {
        NodoCola* nuevo = new NodoCola;

        nuevo->cliente = c;
        nuevo->siguiente = NULL;

        if (!frente || c.prioridad < frente->cliente.prioridad)
        {
            nuevo->siguiente = frente;
            frente = nuevo;
        }
        else
        {
            NodoCola* aux = frente;

            while (aux->siguiente &&
                   aux->siguiente->cliente.prioridad <= c.prioridad)
            {
                aux = aux->siguiente;
            }

            nuevo->siguiente = aux->siguiente;
            aux->siguiente = nuevo;
        }
    }

    void mostrar()
    {
        if (!frente)
        {
            cout << "No hay clientes.\n";
            return;
        }

        NodoCola* aux = frente;

        while (aux)
        {
            cout << "ID: "
                 << aux->cliente.id
                 << " | Nombre: "
                 << aux->cliente.nombre
                 << " | Prioridad: "
                 << aux->cliente.prioridad
                 << endl;

            aux = aux->siguiente;
        }
    }
     void eliminarCliente(int id)
{
    if(!frente)
    {
        cout << "No hay clientes.\n";
        return;
    }

    NodoCola* aux = frente;
    NodoCola* anterior = NULL;

    while(aux &&
          aux->cliente.id != id)
    {
        anterior = aux;
        aux = aux->siguiente;
    }

    if(!aux)
    {
        cout << "Cliente no encontrado.\n";
        return;
    }

    if(!anterior)
    {
        frente = frente->siguiente;
    }
    else
    {
        anterior->siguiente =
            aux->siguiente;
    }

    delete aux;

    cout << "Cliente eliminado.\n";
}
};

// ==========================================
// LISTA DOBLE EMPLEADOS
// ==========================================

struct NodoDoble
{
    Empleado empleado;
    NodoDoble* siguiente;
    NodoDoble* anterior;
};

class ListaEmpleados
{
private:
    NodoDoble* inicio;

public:

    ListaEmpleados()
    {
        inicio = NULL;
    }

    void insertar(Empleado e)
    {
        NodoDoble* nuevo = new NodoDoble;

        nuevo->empleado = e;
        nuevo->siguiente = inicio;
        nuevo->anterior = NULL;

        if (inicio != NULL)
            inicio->anterior = nuevo;

        inicio = nuevo;
    }

    void mostrar()
    {
        if (!inicio)
        {
            cout << "No hay empleados.\n";
            return;
        }

        NodoDoble* aux = inicio;

        while (aux)
        {
            cout << "ID: "
                 << aux->empleado.id
                 << " | Nombre: "
                 << aux->empleado.nombre
                 << " | Puesto: "
                 << aux->empleado.puesto
                 << endl;

            aux = aux->siguiente;
        }
    }
    void eliminarEmpleado(int id)
{
    if(!inicio)
    {
        cout << "No hay empleados.\n";
        return;
    }

    NodoDoble* aux = inicio;

    while(aux &&
          aux->empleado.id != id)
    {
        aux = aux->siguiente;
    }

    if(!aux)
    {
        cout << "Empleado no encontrado.\n";
        return;
    }

    if(aux->anterior)
    {
        aux->anterior->siguiente =
            aux->siguiente;
    }
    else
    {
        inicio = aux->siguiente;
    }

    if(aux->siguiente)
    {
        aux->siguiente->anterior =
            aux->anterior;
    }

    delete aux;

    cout << "Empleado eliminado.\n";
}
};

// ==========================================
// LISTA SIMPLE DEVOLUCIONES
// ==========================================

struct NodoSimple
{
    Devolucion devolucion;
    NodoSimple* siguiente;
};

class ListaDevoluciones
{
private:
    NodoSimple* inicio;

public:

    ListaDevoluciones()
    {
        inicio = NULL;
    }

    void insertar(Devolucion d)
    {
        NodoSimple* nuevo = new NodoSimple;

        nuevo->devolucion = d;
        nuevo->siguiente = inicio;

        inicio = nuevo;
    }

    void mostrar()
    {
        if (!inicio)
        {
            cout << "No hay devoluciones.\n";
            return;
        }

        NodoSimple* aux = inicio;

        while (aux)
        {
            cout << "ID devolucion: "
                 << aux->devolucion.idDevolucion
                 << " | Producto: "
                 << aux->devolucion.idProducto
                 << " | Cantidad: "
                 << aux->devolucion.cantidad
                 << " | Motivo: "
                 << aux->devolucion.motivo
                 << endl;

            aux = aux->siguiente;
        }
    }
};

// ==========================================
// ARBOL BINARIO
// ==========================================

struct NodoArbol
{
    Producto producto;
    NodoArbol* izquierdo;
    NodoArbol* derecho;
};

class ABBProductos
{
private:

    NodoArbol* raiz;
    NodoArbol* minimo(NodoArbol* nodo)
{
    while(nodo && nodo->izquierdo)
    {
        nodo = nodo->izquierdo;
    }

    return nodo;
}

NodoArbol* eliminar(NodoArbol* nodo, int id)
{
    if(!nodo)
        return nodo;

    if(id < nodo->producto.id)
    {
        nodo->izquierdo =
            eliminar(nodo->izquierdo, id);
    }
    else if(id > nodo->producto.id)
    {
        nodo->derecho =
            eliminar(nodo->derecho, id);
    }
    else
    {
        // SIN HIJOS
        if(!nodo->izquierdo &&
           !nodo->derecho)
        {
            delete nodo;
            return NULL;
        }

        // UN HIJO
        else if(!nodo->izquierdo)
        {
            NodoArbol* temp =
                nodo->derecho;

            delete nodo;

            return temp;
        }
        else if(!nodo->derecho)
        {
            NodoArbol* temp =
                nodo->izquierdo;

            delete nodo;

            return temp;
        }

        // DOS HIJOS
        NodoArbol* temp =
            minimo(nodo->derecho);

        nodo->producto =
            temp->producto;

        nodo->derecho =
            eliminar(
                nodo->derecho,
                temp->producto.id
            );
    }

    return nodo;
}
    void generarTXTRec(
    NodoArbol* nodo,
    ofstream& archivo)
{
    if(!nodo)
        return;

    generarTXTRec(
        nodo->izquierdo,
        archivo
    );

    archivo
        << nodo->producto.id << ","
        << nodo->producto.nombre << ","
        << nodo->producto.cantidad << ","
        << nodo->producto.cantidadMinima << ","
        << nodo->producto.precio << ","
        << nodo->producto.caducidad << ","
        << nodo->producto.proveedor
        << endl;

    generarTXTRec(
        nodo->derecho,
        archivo
    );
}

    NodoArbol* insertar(NodoArbol* nodo, Producto p)
    {
        if (!nodo)
        {
            NodoArbol* nuevo = new NodoArbol;

            nuevo->producto = p;
            nuevo->izquierdo = NULL;
            nuevo->derecho = NULL;

            return nuevo;
        }

        if (p.id < nodo->producto.id)
            nodo->izquierdo = insertar(nodo->izquierdo, p);

        else if (p.id > nodo->producto.id)
            nodo->derecho = insertar(nodo->derecho, p);

        return nodo;
    }

    void inorden(NodoArbol* nodo)
    {
        if (!nodo)
            return;

        inorden(nodo->izquierdo);

      cout << "\n============================\n";

cout << "ID: "
     << nodo->producto.id
             << " | Nombre: " << nodo->producto.nombre
             << " | Stock: " << nodo->producto.cantidad
             << " | Minimo: " << nodo->producto.cantidadMinima
             << " | Precio: $" << nodo->producto.precio
             << " | Caducidad: " << nodo->producto.caducidad
             << " | Proveedor: " << nodo->producto.proveedor
             << endl;

        inorden(nodo->derecho);
    }
    void guardarProductos(
    NodoArbol* nodo,
    Producto productos[],
    int &n)
{
    if(!nodo)
        return;

    guardarProductos(
        nodo->izquierdo,
        productos,
        n
    );

    productos[n] = nodo->producto;
    n++;

    guardarProductos(
        nodo->derecho,
        productos,
        n
    );
}

    NodoArbol* buscar(NodoArbol* nodo, int id)
    {
        if (!nodo || nodo->producto.id == id)
            return nodo;

        if (id < nodo->producto.id)
            return buscar(nodo->izquierdo, id);

        return buscar(nodo->derecho, id);
    }

public:
	void generarTXT()
{
    ofstream archivo("inventario.txt");

    if(!archivo.is_open())
    {
        cout << "Error al crear archivo.\n";
        return;
    }

    generarTXTRec(raiz, archivo);

    archivo.close();

    cout << "Archivo inventario.txt generado.\n";
}

    ABBProductos()
    {
        raiz = NULL;
    }

    void insertar(Producto p)
    {
        raiz = insertar(raiz, p);
    }
     void eliminarProducto(int id)
{
    raiz = eliminar(raiz, id);
}

    Producto* buscarProducto(int id)
    {
        NodoArbol* res = buscar(raiz, id);

        if (res)
            return &(res->producto);

        return NULL;
    }

    void mostrarInventario()
    {
        if (!raiz)
        {
            cout << "Inventario vacio.\n";
            return;
        }

        inorden(raiz);
    }
   int obtenerProductos(Producto productos[])
{
    int n = 0;

    guardarProductos(
        raiz,
        productos,
        n
    );

    return n;
}
    void exportarPedido(string fecha)
    {
        ofstream archivo("pedido_proveedores.txt");

        archivo << "EMPRESA,FECHA,PRODUCTO,CANTIDAD,PROVEEDOR\n";

        exportarRec(raiz, archivo, fecha);

        archivo.close();

        cout << "Archivo generado.\n";
    }

    void exportarRec(
        NodoArbol* nodo,
        ofstream& archivo,
        string fecha)
    {
        if (!nodo)
            return;

        exportarRec(nodo->izquierdo, archivo, fecha);

        if (nodo->producto.cantidad <=
            nodo->producto.cantidadMinima)
        {
            archivo << "Farmacia patito feliz,"
                    << fecha << ","
                    << nodo->producto.nombre << ","
                    << 50 << ","
                    << nodo->producto.proveedor
                    << endl;
        }

        exportarRec(nodo->derecho, archivo, fecha);
    }

    void cargarDesdeArchivo(string nombreArchivo)
    {
        ifstream archivo(nombreArchivo.c_str());

        if (!archivo.is_open())
        {
            cout << "No se pudo abrir.\n";
            return;
        }

     while(true)
{
    Producto p;

    char coma;

    if(!(archivo >> p.id))
        break;

    archivo >> coma;

    getline(archivo, p.nombre, ',');

    archivo >> p.cantidad >> coma;

    archivo >> p.cantidadMinima >> coma;

    archivo >> p.precio >> coma;

    getline(archivo, p.caducidad, ',');

    getline(archivo, p.proveedor);

    p.idInterno.codigoBarras =
        p.id + 1000;

    insertar(p);
}

        archivo.close();

        cout << "Productos cargados.\n";
    }
    
    
};



// ==========================================
// ORDENAMIENTOS
// ==========================================

void ordenarBurbuja(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];

                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void ordenarInsercion(int arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

// ==========================================
// HASH
// ==========================================

class TablaHash
{
private:

  static const int TAM = 100;

    int tabla[TAM];

public:

    TablaHash()
    {
        for (int i = 0; i < TAM; i++)
            tabla[i] = -1;
    }

    int hash(int clave)
    {
        return clave % TAM;
    }

    void insertar(int clave)
    {
        int idx = hash(clave);

       int contador = 0;

   while(tabla[idx] != -1 && contador < TAM)
{
    idx = (idx + 1) % TAM;
    contador++;
}

        tabla[idx] = clave;
    }

    int buscar(int clave)
    {
        int idx = hash(clave);

        while (tabla[idx] != -1)
        {
            if (tabla[idx] == clave)
                return idx;

            idx = (idx + 1) % TAM;
        }

        return -1;
    }
};

// ==========================================
// GRAFOS
// ==========================================

class GrafoRutas
{
private:

    int matriz[5][5];
    string ciudades[5];

public:

    GrafoRutas()
    {
        ciudades[0] = "Sucursal";
        ciudades[1] = "Almacen";
        ciudades[2] = "Proveedor";
        ciudades[3] = "Laboratorio";
        ciudades[4] = "Centro";

        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                if (i == j)
                    matriz[i][j] = 0;
                else
                    matriz[i][j] = 999;
            }
        }
    }

    void agregarRuta(int u, int v, int peso)
    {
       matriz[u][v] = peso;
       matriz[v][u] = peso;
    }
    string obtenerCiudad(int i)
{
    return ciudades[i];
}

  void mostrar()
{
    cout << "\n===== RUTAS =====\n";

    for(int i = 0; i < 5; i++)
    {
        for(int j = i + 1; j < 5; j++)
        {
            if(matriz[i][j] != 999 &&
               matriz[i][j] != 0)
            {
                cout << ciudades[i]
                     << " <--> "
                     << ciudades[j]
                     << " = "
                     << matriz[i][j]
                     << " km"
                     << endl;
            }
        }
    }
}
};
void ordenarPorPrecio(Producto productos[], int n)
{
    for(int i=0; i<n-1; i++)
    {
        for(int j=0; j<n-i-1; j++)
        {
            if(productos[j].precio >
               productos[j+1].precio)
            {
                Producto temp = productos[j];
                productos[j] = productos[j+1];
                productos[j+1] = temp;
            }
        }
    }
}

void ordenarPorStock(Producto productos[], int n)
{
    for(int i=0; i<n-1; i++)
    {
        for(int j=0; j<n-i-1; j++)
        {
            if(productos[j].cantidad >
               productos[j+1].cantidad)
            {
                Producto temp = productos[j];
                productos[j] = productos[j+1];
                productos[j+1] = temp;
            }
        }
    }
}

void ordenarPorNombre(Producto productos[], int n)
{
    for(int i=0; i<n-1; i++)
    {
        for(int j=0; j<n-i-1; j++)
        {
            if(productos[j].nombre >
               productos[j+1].nombre)
            {
                Producto temp = productos[j];
                productos[j] = productos[j+1];
                productos[j+1] = temp;
            }
        }
    }
}
bool estaCaducado(string fechaCaducidad, string fechaActual)
{
    int diaC, mesC, anioC;
    int diaA, mesA, anioA;

    sscanf(
        fechaCaducidad.c_str(),
        "%d-%d-%d",
        &diaC,
        &mesC,
        &anioC
    );

    sscanf(
        fechaActual.c_str(),
        "%d-%d-%d",
        &diaA,
        &mesA,
        &anioA
    );

    if(anioC < anioA)
        return true;

    if(anioC == anioA &&
       mesC < mesA)
        return true;

    if(anioC == anioA &&
       mesC == mesA &&
       diaC < diaA)
        return true;

    return false;
}
void mostrarCaducados(Producto productos[], int n, string fechaActual)
{
    bool encontrado = false;

    cout << "\n===== PRODUCTOS CADUCADOS =====\n";

    for(int i = 0; i < n; i++)
    {
        if(estaCaducado(
               productos[i].caducidad,
               fechaActual))
        {
            encontrado = true;

            cout << "ID: "
                 << productos[i].id
                 << " | Nombre: "
                 << productos[i].nombre
                 << " | Caducidad: "
                 << productos[i].caducidad
                 << endl;
        }
    }

    if(!encontrado)
    {
        cout << "No hay productos caducados.\n";
    }
}
Empleado empleadosArr[100];
int totalEmpleados = 0;

Cliente clientesArr[100];
int totalClientes = 0;
int particionEmpleados(
    Empleado empleados[],
    int inicio,
    int fin)
{
    string pivote =
        empleados[fin].nombre;

    int i = inicio - 1;

    for(int j = inicio;
        j < fin;
        j++)
    {
        if(empleados[j].nombre <
           pivote)
        {
            i++;

            Empleado temp =
                empleados[i];

            empleados[i] =
                empleados[j];

            empleados[j] =
                temp;
        }
    }

    Empleado temp =
        empleados[i + 1];

    empleados[i + 1] =
        empleados[fin];

    empleados[fin] = temp;

    return i + 1;
}

void quickSortEmpleados(
    Empleado empleados[],
    int inicio,
    int fin)
{
    if(inicio < fin)
    {
        int pi =
            particionEmpleados(
                empleados,
                inicio,
                fin
            );

        quickSortEmpleados(
            empleados,
            inicio,
            pi - 1
        );

        quickSortEmpleados(
            empleados,
            pi + 1,
            fin
        );
    }
}
void mergeClientes(
    Cliente clientes[],
    int izquierda,
    int medio,
    int derecha)
{
    int n1 =
        medio - izquierda + 1;

    int n2 =
        derecha - medio;

    Cliente L[100];
    Cliente R[100];

    for(int i=0; i<n1; i++)
    {
        L[i] =
            clientes[izquierda + i];
    }

    for(int j=0; j<n2; j++)
    {
        R[j] =
            clientes[medio + 1 + j];
    }

    int i = 0;
    int j = 0;
    int k = izquierda;

    while(i < n1 && j < n2)
    {
        if(L[i].prioridad <=
           R[j].prioridad)
        {
            clientes[k] = L[i];
            i++;
        }
        else
        {
            clientes[k] = R[j];
            j++;
        }

        k++;
    }

    while(i < n1)
    {
        clientes[k] = L[i];
        i++;
        k++;
    }

    while(j < n2)
    {
        clientes[k] = R[j];
        j++;
        k++;
    }
}

void mergeSortClientes(
    Cliente clientes[],
    int izquierda,
    int derecha)
{
    if(izquierda < derecha)
    {
        int medio =
            (izquierda + derecha) / 2;

        mergeSortClientes(
            clientes,
            izquierda,
            medio
        );

        mergeSortClientes(
            clientes,
            medio + 1,
            derecha
        );

        mergeClientes(
            clientes,
            izquierda,
            medio,
            derecha
        );
    }
}
void ordenarSeleccionEmpleados(
    Empleado empleados[],
    int n)
{
    for(int i=0; i<n-1; i++)
    {
        int min = i;

        for(int j=i+1; j<n; j++)
        {
            if(empleados[j].id <
               empleados[min].id)
            {
                min = j;
            }
        }

        Empleado temp =
            empleados[i];

        empleados[i] =
            empleados[min];

        empleados[min] =
            temp;
    }
}
      int busquedaBinariaEmpleados(
    Empleado empleados[],
    int n,
    int idBuscado)
{
    int inicio = 0;
    int fin = n - 1;

    while(inicio <= fin)
    {
        int medio =
            (inicio + fin) / 2;

        if(empleados[medio].id
           == idBuscado)
        {
            return medio;
        }

        if(empleados[medio].id
           < idBuscado)
        {
            inicio = medio + 1;
        }
        else
        {
            fin = medio - 1;
        }
    }

    return -1;
}
int busquedaSecuencialProductos(
    Producto productos[],
    int n,
    int idBuscado)
{
    for(int i = 0; i < n; i++)
    {
        if(productos[i].id == idBuscado)
        {
            return i;
        }
    }

    return -1;
}
// ==========================================
// MAIN
// ==========================================

int main()
{
    system("color 0A");

    ABBProductos inventario;
    PilaHistorial historial;
    ColaClientes fila;
    ListaEmpleados empleados;
    ListaDevoluciones devoluciones;
    TablaHash tabla;
    GrafoRutas rutas;

    double caja = 0;

   string fechaActual = "27-05-2026";

    int opcion;
rutas.agregarRuta(0,1,15);
rutas.agregarRuta(1,2,30);
rutas.agregarRuta(2,3,20);
    do
    {
    cout << "\n========== FARMACIA ==========\n";

cout << "1. Registrar venta\n";
cout << "2. Ver inventario\n";
cout << "3. Agregar producto\n";
cout << "4. Agregar empleado\n";
cout << "5. Ver empleados\n";
cout << "6. Registrar devolucion\n";
cout << "7. Ver devoluciones\n";
cout << "8. Ver historial\n";
cout << "9. Ordenamientos\n";
cout << "10. Mostrar rutas\n";
cout << "11. Agregar ruta\n";
cout << "12. Exportar pedidos\n";
cout << "13. Generar TXT inventario\n";
cout << "14. Agregar cliente\n";
cout << "15. Mostrar clientes\n";
cout << "16. Ver productos caducados\n";
cout << "17. Ver total de caja\n";
cout << "18. Buscar ID en tabla hash\n";
cout << "19. QuickSort empleados\n";
cout << "20. MergeSort clientes\n";
cout << "21. Seleccion empleados\n";
cout << "22. Busqueda binaria empleados\n";
cout << "23. Busqueda secuencial productos\n";
cout << "24. Eliminar producto\n";
cout << "25. Eliminar cliente\n";
cout << "26. Eliminar empleado\n";
cout << "0. Salir\n";

        cout << "Opcion: ";
        cin >> opcion;

        switch(opcion)
        {

        case 1:
        {
            int id, cant;

            cout << "ID producto: ";
            if(!(cin >> id))
{
    cin.clear();

    cin.ignore(
        numeric_limits<streamsize>::max(),
        '\n'
    );

    cout << "ID invalido.\n";
    break;
}

            Producto* prod =
                inventario.buscarProducto(id);

            if (!prod)
            {
                cout << "Producto no encontrado.\n";
                break;
            }
            if(estaCaducado(
       prod->caducidad,
       fechaActual))
{
    cout << "No se puede vender un producto caducado.\n";
    break;
}

            cout << "Cantidad: ";
            cin >> cant;
            if(cant <= 0)
{
    cout << "Cantidad invalida.\n";
    break;
} 

            if (cant > prod->cantidad)
            {
                cout << "Stock insuficiente.\n";
                break;
            }

            prod->cantidad -= cant;

            double total =
                cant * prod->precio;

            caja += total;

            stringstream ss;

            ss << total;

            historial.push(
                "Venta de "
                + prod->nombre
                + " Total: $"
                + ss.str()
            );

            cout << "Venta realizada.\n";
            
            

            break;
            
        }

        case 2:
        {
            inventario.mostrarInventario();
            break;
        }

        case 3:
        {
            Producto nuevo;

            cout << "ID: ";

if(!(cin >> nuevo.id))
{
    cin.clear();

    cin.ignore(
        numeric_limits<streamsize>::max(),
        '\n'
    );

    cout << "Solo numeros.\n";
    break;
}
             if(nuevo.id <= 0)
{
    cout << "ID invalido.\n";
    break;
}
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Nombre: ";
            getline(cin,nuevo.nombre);

   cout << "Cantidad: ";
cin >> nuevo.cantidad;

if(nuevo.cantidad < 0)
{
    cout << "Cantidad invalida.\n";
    break;
}

cout << "Cantidad minima: ";
cin >> nuevo.cantidadMinima;

cout << "Precio: ";
cin >> nuevo.precio;

if(nuevo.precio <= 0)
{
    cout << "Precio invalido.\n";
    break;
}

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Caducidad: ";
            getline(cin,nuevo.caducidad);
            if(nuevo.caducidad.length() != 10)
{
    cout << "Fecha invalida.\n";
    break;
}

            cout << "Proveedor: ";
            getline(cin,nuevo.proveedor);

            nuevo.idInterno.codigoBarras =
                nuevo.id + 100;
              if(inventario.buscarProducto(nuevo.id))
{
    cout << "Ese ID ya existe.\n";
    break;
}
            inventario.insertar(nuevo);
            tabla.insertar(nuevo.id);

            cout << "Producto agregado.\n";

            break;
        }

        case 4:
        {
            Empleado e;

            cout << "ID empleado: ";
            cin >> e.id;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Nombre: ";
            getline(cin,e.nombre);

            cout << "Puesto: ";
            getline(cin,e.puesto);

            empleados.insertar(e);
            empleadosArr[totalEmpleados] = e;
             totalEmpleados++;

            cout << "Empleado agregado.\n";

            break;
        }

        case 5:
        {
            empleados.mostrar();
            break;
        }

        case 6:
        {
            Devolucion d;

            cout << "ID devolucion: ";
            cin >> d.idDevolucion;

            cout << "ID producto: ";
            cin >> d.idProducto;

            cout << "Cantidad: ";
            cin >> d.cantidad;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Motivo: ";
            getline(cin,d.motivo);

            devoluciones.insertar(d);

            Producto* p =
                inventario.buscarProducto(
                    d.idProducto
                );

            if (p)
{
    p->cantidad += d.cantidad;

    caja -= d.cantidad * p->precio;
}
break;
}
        case 7:
        {
            devoluciones.mostrar();
            break;
        }

        case 8:
        {
            historial.mostrar();
            break;
        }

     case 9:
{
    Producto productos[1000];

    int n =
        inventario.obtenerProductos(productos);

    if(n == 0)
    {
        cout << "No hay productos.\n";
        break;
    }

    int opcionOrden;

    cout << "\n1. Ordenar por precio\n";
    cout << "2. Ordenar por stock\n";
    cout << "3. Ordenar por nombre\n";

    cout << "Seleccione: ";
    cin >> opcionOrden;

    if(opcionOrden == 1)
    {
        ordenarPorPrecio(productos, n);
    }
    else if(opcionOrden == 2)
    {
        ordenarPorStock(productos, n);
    }
    else if(opcionOrden == 3)
    {
        ordenarPorNombre(productos, n);
    }
    else
    {
        cout << "Opcion invalida.\n";
        break;
    }

    cout << "\n===== INVENTARIO ORDENADO =====\n";

    for(int i=0; i<n; i++)
    {
        cout << "ID: "
             << productos[i].id
             << " | Nombre: "
             << productos[i].nombre
             << " | Precio: $"
             << productos[i].precio
             << " | Stock: "
             << productos[i].cantidad
             << endl;
    }

    break;
}
case 10:
{
    rutas.mostrar();
    break;
}
   case 11:
{
    int origen, destino, km;

    cout << "\n===== AGREGAR RUTA =====\n";

    for(int i = 0; i < 5; i++)
    {
        cout << i
             << ". "
             << rutas.obtenerCiudad(i)
             << endl;
    }

    cout << "Origen: ";
    cin >> origen;

    cout << "Destino: ";
    cin >> destino;

    cout << "Distancia KM: ";
    cin >> km;

    if(origen < 0 || origen > 4 ||
       destino < 0 || destino > 4)
    {
        cout << "Ciudad invalida.\n";
        break;
    }

    rutas.agregarRuta(
        origen,
        destino,
        km
    );

    cout << "Ruta agregada.\n";

    break;
}

        case 12:
        {
            inventario.exportarPedido(fechaActual);
            break;
        }

    case 13:
{
    inventario.generarTXT();
    break;
}
        case 14:
{
    Cliente c;

    cout << "ID cliente: ";
    cin >> c.id;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Nombre: ";
    getline(cin, c.nombre);

    cout << "Prioridad: ";
    cin >> c.prioridad;
    if(c.prioridad < 1 || c.prioridad > 5)
{
    cout << "Prioridad invalida.\n";
    break;
}

    fila.insertar(c);
    clientesArr[totalClientes] = c;
     totalClientes++;

    cout << "Cliente agregado.\n";

    break;
}

case 15:
{
    fila.mostrar();
    break;
}

case 16:
{
    Producto productos[1000];

    int n =
        inventario.obtenerProductos(productos);

    mostrarCaducados(
        productos,
        n,
        fechaActual
    );

    break;
}

case 17:
{
    cout << "\n===== CAJA =====\n";

    cout << "Total en caja: $"
         << caja
         << endl;

    break;
}
     case 18:
{
    int clave;

    cout << "Ingrese ID: ";
    cin >> clave;

    int pos = tabla.buscar(clave);

  if(pos != -1)
{
    Producto* p =
        inventario.buscarProducto(clave);

    if(p)
    {
        cout << "\n=== PRODUCTO ENCONTRADO ===\n";

        cout << "ID: " << p->id << endl;
        cout << "Nombre: " << p->nombre << endl;
        cout << "Precio: $" << p->precio << endl;
        cout << "Stock: " << p->cantidad << endl;
    }
}
else
{
    cout << "ID no encontrado.\n";
    break;
}
 break;
}
   case 19:
{
    if(totalEmpleados == 0)
    {
        cout << "No hay empleados.\n";
        break;
    }

    quickSortEmpleados(
        empleadosArr,
        0,
        totalEmpleados - 1
    );

    cout << "\n=== EMPLEADOS ORDENADOS ===\n";

    for(int i=0; i<totalEmpleados; i++)
    {
        cout << empleadosArr[i].id
             << " | "
             << empleadosArr[i].nombre
             << " | "
             << empleadosArr[i].puesto
             << endl;
    }

    break;
}
     case 20:
{
    if(totalClientes == 0)
    {
        cout << "No hay clientes.\n";
        break;
    }

    mergeSortClientes(
        clientesArr,
        0,
        totalClientes - 1
    );

    cout << "\n=== CLIENTES ORDENADOS ===\n";

    for(int i=0; i<totalClientes; i++)
    {
        cout << clientesArr[i].id
             << " | "
             << clientesArr[i].nombre
             << " | Prioridad: "
             << clientesArr[i].prioridad
             << endl;
    }

    break;
}
     case 21:
{
    if(totalEmpleados == 0)
    {
        cout << "No hay empleados.\n";
        break;
    }

    ordenarSeleccionEmpleados(
        empleadosArr,
        totalEmpleados
    );

    cout << "\n=== EMPLEADOS ORDENADOS POR ID ===\n";

    for(int i=0; i<totalEmpleados; i++)
    {
        cout << empleadosArr[i].id
             << " | "
             << empleadosArr[i].nombre
             << endl;
    }

    break;
}
    case 22:
{
    if(totalEmpleados == 0)
    {
        cout << "No hay empleados.\n";
        break;
    }

    ordenarSeleccionEmpleados(
        empleadosArr,
        totalEmpleados
    );

    int idBuscar;

    cout << "ID empleado: ";
    cin >> idBuscar;

    int pos =
        busquedaBinariaEmpleados(
            empleadosArr,
            totalEmpleados,
            idBuscar
        );

    if(pos != -1)
    {
        cout << "Empleado encontrado:\n";

        cout << empleadosArr[pos].id
             << " | "
             << empleadosArr[pos].nombre
             << " | "
             << empleadosArr[pos].puesto
             << endl;
    }
    else
    {
        cout << "No encontrado.\n";
    }

    break;
}
    case 23:
{
    Producto productos[1000];

    int n =
        inventario.obtenerProductos(productos);

    if(n == 0)
    {
        cout << "No hay productos.\n";
        break;
    }

    int idBuscar;

    cout << "Ingrese ID producto: ";
    cin >> idBuscar;

    int pos =
        busquedaSecuencialProductos(
            productos,
            n,
            idBuscar
        );

    if(pos != -1)
    {
        cout << "\n=== PRODUCTO ENCONTRADO ===\n";

        cout << "ID: "
             << productos[pos].id
             << endl;

        cout << "Nombre: "
             << productos[pos].nombre
             << endl;

        cout << "Precio: $"
             << productos[pos].precio
             << endl;

        cout << "Stock: "
             << productos[pos].cantidad
             << endl;
    }
    else
    {
        cout << "Producto no encontrado.\n";
    }

    break;
}
    case 24:
{
    int id;

    cout << "ID producto a eliminar: ";
    cin >> id;

    if(inventario.buscarProducto(id))
    {
        inventario.eliminarProducto(id);

        cout << "Producto eliminado.\n";
    }
    else
    {
        cout << "Producto no encontrado.\n";
    }

    break;
} 
    case 25:
{
    int id;

    cout << "ID cliente a eliminar: ";
    cin >> id;

    fila.eliminarCliente(id);

    break;
}
    case 26:
{
    int id;

    cout << "ID empleado a eliminar: ";
    cin >> id;

    empleados.eliminarEmpleado(id);

    break;
}

        case 0:
        {
            cout << "Saliendo...\n";
            break;
        }

        default:
        {
            cout << "Opcion invalida.\n";
        }
        }

     system("pause");
      system("cls");

    } while(opcion != 0);

    return 0;
}

