/*
    Tablas hash
    Un tabla hash guarda pares clave->valor en un arreglo (como un dicciónaro en Python pero no son lo mismo), y usa una función hash para convertir la calve en el índice donde va. Así, buscar, insertar y eliminar cuesta O(1) en promedio, sin recorrer nada y sin necesidad de que los datos estén ordenados.

    Analogía: los casilleros de un gimnasio; el número de tu membresía decide directamente en qué casillero están tus cosas, sin revisar los demás.

    Aplicaciónes: diccionarios (std::unordered_map, dict de Python, objetos de JS), cachés, índices hash de bases de datos, conjuntos sin duplicados, contadores de frecuencia y tablas de símbolos de un compilador.

    Las piezas de conforman una tabla HASH
    Pieza                   Qué es                                                  Ejemplo
    Arreglo de buckets      Las m casillas donde se guardan los datos               m = 7
    Función Hash            Convierte la clave en un índice entre 0 y m-1           h(k) = k % 7
    Estrategia de colisiones Qué hacer cuando dos claves cean en la misma casilla   Encadenamiento o sondeo
*/

/*
size_t hashCadena(const string& s, size_t m){
    size_t h = 0;
    for(char c : s) h = h * 31 + (unsigned char)c; // 31: primo pequeño, clásico
    return h % m;
}
    * Colisines
    Como hay muchas más calves posibles que casillas, dos calves sidtintas inevitablemente caerán en mismo índice (principio del palomar). Ejemplo con m = 7 y las claves 50, 700, 76, 85, 92, 73, 101:

    Clave   50  700 76  85  92  73  101
    k%7     1   0   6   1   1   3   3

    Estrategia 1.
    Encadenamiento: (separate chaining). Cada casilla es una lista enlazada; las calve que chocan se agrega a la lista

    [0] -> 700
    [1] -> 50 -> 85 -> 92
    [2] -> (vacio)
    [3] -> 73 -> 101
    [4] -> (vacio)
    [5] -> (vacio)
    [6] -> 76

    Estrategia 2.
    Sondeo lineal (direccionamiento abierto). Todo vive en el mismo arreglo; si la casilla está ocupada se prueba la siguiente, (i + 1) % m, como en el arreglo circular.

    Inicio             [0]     [1]     [2]     [3]     [4]     [5]     [6]

    50->50%7=1          -       50      -       -       -       -       -    la 1 está libre: entra dict
    700->700%7=0        700     50      -       -       -       -       -    la 0 está libre
    76->76%7=6          700     50      -       -       -       -       76   la 6 está libre
    85->85%7=1          700     50      85      -       -       -       76   1 ocupada(76)->prueba2libre
    92->92%7=1          700     50      85      92      -       -       76
    73->73%7=3          700     50      85      92      73      -       76
    101->101%7=3        700     50      85      92      73      101     76

    Eliminación: por qué se necesita ""

    Se elimino el '85' que esta en la casilla [2]
    [0] [1] [2] [3] [4] [5] [6]
    700 50  -   92  73  101 76

    Ahora buscamos el 92: su índice ideal es 1 -> pero ahí esta el 50 -> avanza a la casilla [2] -> está vacía -> la búsqueda concluye que el 92 NO EXISTE!!!. Es un falso negativo, porque el 92 sgue en la casill [3]. el hueco cortó el camino que el 92 había seguido al insertarse

    La solición es marcar la casilla con una lápida en lugar de vaciarla
    [0] [1] [2] [3] [4] [5] [6]
    700 50  ✝   92  73  101 76

    Operación   Qué hace al encontra una lápida
    Buscar      La trata como ocupada y siguie avanzadno
    Insertar    Puede reutilizarla, pero antes debe confirmar que la clave no existe más adelante
*/

#include <iostream>
#include <vector>
#include <list>
#include <string>
using namespace std;

class TablaHash {
    struct Par
    {
        string clave; 
        int valor;
    };
    vector<list<Par>> buckets;
    int n = 0;          // elementos guardados

    size_t indice(const string& k) const{
        size_t h = 0;
        for(char c : k) h = h * 31 + (unsigned char) c;
        return h % buckets.size();
    }

    void rehash(){
        vector<list<Par>> viejos = move(buckets);
        buckets.assign(viejos.size() * 2 + 1, {}); // el doble (impar)
        for(auto& lista: viejos)
            for(auto& p : lista)
                buckets[indice(p.clave)].push_back(p); // cada clave cae en un índice nuevo
    }

public:
    explicit TablaHash(int m = 7) : buckets(m) {}
    
    void insertar(const string& k, int v){
        for(auto& p : buckets[indice(k)])
            if(p.clave == k) { p.valor = v; return; }   // ya existía: actualizar
        buckets[indice(k)].push_back({k,v});
        n++;
        if((double)n / buckets.size() > 1.0) rehash();  // factor de carga > 1
    }

    bool buscar(const string& k, int& valor) const {
        for(const auto& p : buckets[indice(k)])
            if(p.clave == k) { valor = p.valor; return true; }
    }

    bool eliminar(const string& k){
        auto& lista = buckets[indice(k)];
        for(auto it = lista.begin(); it != lista.end(); ++it)
            if(it->clave == k) { lista.erase(it); n--; return true; }
        return false;
    }

    void imprimir() const{
        for(size_t i = 0; i < buckets.size(); i++){
            cout << "[" << i << "]";
            for(const auto& p : buckets[i]) cout << " -> " << p.clave << ":" << p.valor;
            cout << "\n";
        }
    }
};

int main(){
    TablaHash inventario(5);
    inventario.insertar("tornillo", 120);
    inventario.insertar("tuerca", 80);
    inventario.insertar("arandela", 300);
    inventario.insertar("tornillo", 150); // actuliza (no duplica)

    int v;

    if(inventario.buscar("tornillo", v)) cout << "tornillo: " << v << "\n"; //150
    inventario.eliminar("tuerca");
    inventario.imprimir();
}

/*
    TAREA - Frecuencia de palabras. Lee un texto y muestra cuántas veces aparece cada palabra!!

*/


int frecuenciaPalabras() {
    


}



#include <sstream>
#include <unordered_map>
unordered_map<string, int> frecuencia(const string& texto){
    unordered_map<string, int> f;
    istringstream in(texto);
    string palabra;
    while (in >> palabra) f[palabra]++;     // aquí sí conviene que [] cree la clave en 0
    return f;
}

// fruencia ("el gato y el perro") -> el: 2, gato:1, y:1, perro: 1
