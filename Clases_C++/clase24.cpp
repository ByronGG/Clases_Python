/*
    Un heap es un árbol binario completo donde cada padre es mayor o igual que sus hijos (max-heap) o menor o igual (min-heap). No está ordenado como un ABB: solo garantiza que la raíz es el máximo (o mínimo), y eso basta para sacarlo en O(log n). En la pestaña principal se usó como fila priorizada; aquí se ve como árbol.

    Analogía: un torneo de eliminación; el campeón está arriba, pero el segundo lugar puede estar en cualquiera de las dos ramas. Aplicaciones: fila priorizada, heapsort, algoritmos de Dijkstra y Prim, "los k elementos más grandes" de un flujo de datos y planificadores de tareas.
*/

/*
    Representación de un arreglo/árbol heap

Arreglo:  [ 90 | 70 | 80 | 30 | 60 | 50 ]
índice:      0    1    2    3    4    5

Árbol:            90 (0)
                /        \
            70 (1)       80 (2)
            /    \        /
         30 (3) 60 (4)  50 (5)

Hijos de 70 (i=1): 2·1+1 = 3 -> 30   y   2·1+2 = 4 -> 60
Padre de 50 (i=5): (5-1)/2 = 2 -> 80

Las dos operaciónes base

Operación       Cuándo              Qué hace                                                Costo
Subir(sift-up)  Al insertar         El nuevo va al final del arreglo y se intercambia
                                    con su padre mientras sea mayor                         O(log n)
Bajar(sift-down)Al sacar la raiz    El último pasa a la raíz y se intervambia con su
                                    hijo mayor mientras sea menor                           O(log n)

Heapify: Construir un heap en O(n)
Traza con [4, 10, 3, 5, 1]:
Paso        Nodo que baja       Arreglo despues
Inicio      -                   [4, 10, 3, 5, 1]
i=1         10(hijos 5 y 1: >)  [4, 10, 3, 5, 1]
i=0         4 se cambia con 10,
            luego con 5         [10, 5, 3, 4, 1]

Heapsort
    1. Convertir el arreglo en max-heap con heapify: O(n).
    2. Repertir n-1 veces: intercambiar la raíz (el máximo) con el último elemento del heap, reducir el tamaño en el heap en 1 y bajar la nueva raíz: O(log n ) cada vez.
El resultado queda ordenado ascendetemente en el mismo arreglo: O(n log n) en todos los casos y O(1) de memoria extra, aunque no es estable.
*/

#include <iostream>
#include <vector>
#include <utility>
using namespace std;

void bajar(vector<int>& a, int n, int i){
    while(true){
        int mayor = i;
        int izq = 2 * i + 1, der = 2 * i + 2;
        if(izq < n && a[izq] > a[mayor]) mayor = izq;
        if(der < n && a[der] > a[mayor]) mayor = izq;
        if(mayor == i) return; //ya cumple la propiedad
        swap(a[i], a[mayor]);
        i = mayor;          //seguir bajando
    }
}

void subir(vector<int>& a, int i){
    while(i > 0 && a[(i - 1) / 2] < a[i]){
        swap(a[i], a[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void heapify(vector<int>& a){           // O(n)
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--) bajar(a, n, i);
}

void heapsort(vector<int>& a){      // O(n log n), en el mismo arreglo
    heapify(a);     
    for(int fin = a.size() - 1; fin > 0; fin--){
        swap(a[0], a[fin]);         // el máximo va a su lugar definitivo
        bajar(a, fin, 0);           // reparar el heap que quedó
    }
}

void imprimir(const vector<int>& a){
    for (int x : a) cout << x << " ";
    cout << "\n";
}

int main(){
    vector<int> a = {4, 10, 3, 5, 1};
    heapify(a);
    imprimir(a);

    a.push_back(8);
    subir(a, a.size() -1 );
    imprimir(a);

    vector<int> b = {29, 3 ,72, 15, 8, 44};
    heapsort(b);
    imprimir(b);
}


/*
    Árboles Splay y Merkle

    Son dos árboles para necessidades espcíficas: El Splay acelera los elementos que se consultan seguido, y el Merkle permite verificar que un conjunto de datos no fue alterado.

    Árbol Splay:
    Un Splay es un ABB autoajustable: cada vez que se accede a un nodo(buscar, insertar o eliminar), se le subie a la raíz con rotaciones. No guarda alturas ni facotres de balance, Un acceso aislado puede costar O(n), pero cualquier secuenca de m operaciones cuesta O(m log n): O(log n) amortizado.

    Analogía: el cajón del escritorio donde lo último que usaste queda hasta arriba, Cuándo conviene: cuando pocos elementos concentran la mayoría de los accesos (localidad temporal), como en cachés, tablas de símbolos de un compilador o listas de elementos "recientes".

    Las tres operaciones de splaying (x = nodo accedido, p = su padre, g = su abuelo).

    Caso            Situación                       Rotaciones
    Zig             p es la raiz                    Un rotación sobre p
    Zig-Zig         x y p son ambos hijo izq o
                    ambos derechos                  Primero rotar g, luego rotar p
    Zig-Zag         x es hijo derecho y p es hijo
                    izq (o al revés)                Rotar p, luego rotar g

    Buscar 20 en un árbol degenerado (zig-zig):
      40                 20
     /                  /  \
   30         ->      10    30
  /                           \
 20                            40
/
10
El nodo buscado queda en la raíz y la altura del camino se redujo.
*/

struct NodoS {
    int dato;
    NodoS* izq = nullptr;
    NodoS* der = nullptr;
    NodoS(int v) : dato(v) {}
};

NodoS* rotDer(NodoS* x) { NodoS* y = x->izq; x->izq = y->der; y->der = x; return y; }
NodoS* rotIzq(NodoS* x) { NodoS* y = x->der; x->der = y->izq; y->izq = x; return y; }

// Sube el nodo con valor v (o el último visitado) a la raíz
NodoS* splay(NodoS* r, int v) {
    if (!r || r->dato == v) return r;

    if (v < r->dato) {
        if (!r->izq) return r;
        if (v < r->izq->dato) {                       // zig-zig (izquierda-izquierda)
            r->izq->izq = splay(r->izq->izq, v);
            r = rotDer(r);
        } else if (v > r->izq->dato) {                // zig-zag (izquierda-derecha)
            r->izq->der = splay(r->izq->der, v);
            if (r->izq->der) r->izq = rotIzq(r->izq);
        }
        return r->izq ? rotDer(r) : r;                // zig final
    } else {
        if (!r->der) return r;
        if (v > r->der->dato) {                       // zag-zag
            r->der->der = splay(r->der->der, v);
            r = rotIzq(r);
        } else if (v < r->der->dato) {                // zag-zig
            r->der->izq = splay(r->der->izq, v);
            if (r->der->izq) r->der = rotDer(r->der);
        }
        return r->der ? rotIzq(r) : r;
    }
}

bool buscar(NodoS*& raiz, int v) {
    raiz = splay(raiz, v);                 // ¡buscar también modifica el árbol!
    return raiz && raiz->dato == v;
}

void insertar(NodoS*& raiz, int v) {
    if (!raiz) { raiz = new NodoS(v); return; }
    raiz = splay(raiz, v);
    if (raiz->dato == v) return;           // ya existía
    NodoS* n = new NodoS(v);
    if (v < raiz->dato) { n->der = raiz; n->izq = raiz->izq; raiz->izq = nullptr; }
    else                { n->izq = raiz; n->der = raiz->der; raiz->der = nullptr; }
    raiz = n;                              // el nuevo queda en la raíz
}


/*
    Árbol de Merkle (árbol de hashes)
    Un árbol de Merkle es un árbol binario donde cada hoja guada el hash de un bloque de datos y cada nodo interno guarda el gash de la concatenación de los hashes de sus hijos. La raiz (Merkle root) resume todos los datos: si cambia un solo bit de un bloque, cambia la raíz.

    Repaso ráido de hash: función que convierte cualquier datos en una huella de tamaño fijo (por ejemplo SHA-256, 32 bytes). El mismo datos iempre da el mismo hasg, y se práctricamente imposible encontrar dos datos distintos con el mismo hash criptográfico.

                    Raíz = H(H12 + H34)
                   /                   \
          H12 = H(H1 + H2)        H34 = H(H3 + H4)
            /        \              /        \
      H1 = H(B1)  H2 = H(B2)  H3 = H(B3)  H4 = H(B4)
          |          |           |           |
         B1         B2          B3          B4     <- bloques de datos

    Analogía: el folio de un expediente que resume a los folio de cada sección, que a su vez resumen a cada hoja; si alguien cambia una hoja, los folios no cauadran hasta arriba.

    Aplicaciones reales: Git (cada commit apunta a un árbol de hashes de los archivos, por eso detecta cualquier cambio), Bitcoin y otras blockchains (la raíz de las transacciones va en el encabezado del bloque), sistemas de archivos como ZFS, IPFS, Certificate Transparency y la sincronización entre réplicas de bases de datos como Cassandra (se comparan raíces y solo se baja por las ramas que difieren).
*/

#include <iostream>
#include <vector>
#include <string>
#include <functional>   //std::hash: SOLO para demostración, NO ES CRIPTOGRÁFICO
using namespace std;

size_t H(const string& s) { return hash<string>{}(s); }

// Devolver todos los niveles:  niveles[0] = hoja, niveles.back() = {raiz}
vector<vector<size_t>> construirMerkle(const vector<string>& bloques){
    vector<vector<size_t>> niveles(1);
    for (const string& b : bloques) niveles[0].push_back(H(b));

    while(niveles.back().size() > 1){
        vector<size_t> actual = niveles.back();
        if(actual.size() % 2 == 1) actual.push_back(actual.back()); // impar: duplica el último
        vector<size_t> sig;
        for(size_t i = 0; i < actual.size(); i += 2)
            sig.push_back(H(to_string(actual[i]) + to_string(actual[i + 1])));
        niveles.push_back(sig);
    }
    return niveles;
}

int main(){
    vector<string> datos = {"B1: pago 100", "B2: pago 250", "B3: pago 75", "B4: pago 30"};
    size_t raizOriginal = construirMerkle(datos).back()[0];

    datos[1] = "B2: pago 2500";  // algiuen altera un bloque
    size_t raizNueva = construirMerkle(datos).back()[0];

    cout << (raizOriginal == raizNueva ? "Integro" : "Datos alterado") << "\n"; // Datos alterado
}
