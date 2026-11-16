/*
    Un árbol es una estructura no lineal y jerárquica: cada nodo tiene un solo padre (excepto la raíz) y puede tener varios hijos. A diferencia de una lista, desde un nodo se puede bajar por varios caminos, lo que permite buscar en O(log n) cuando el árbol está balanceado.

    Analogía: el organigrama de una empresa, el árbol genealógico o las carpetas del sistema de archivos (/home/usuario/proyectos/...). Aplicaciones: sistemas de archivos, el DOM de HTML, índices de bases de datos (árboles B+ en PostgreSQL), compiladores (árbol de sintaxis), menús anidados y algoritmos de compresión.

              50            nivel 0  (raíz)
            /    \
          30      70        nivel 1
         /  \    /  \
       20   40  60   80     nivel 2  (hojas)

    Tipos de árbol binario
    Un árbol binario es aquel donde cada nodo tiene a lo más 2 hijos: izquierdo y derecho.

    Tipo            Codificación                                                                Caso de Usos 
    Lleno           Cada nodo tiene 0 o 2 hijos                                                 Expresiones                 
    Completo        Todos lo niveles llenos                                                     Heap
    Perfecto        Todos los nodos internos tiene 2 hijos y todas las hojas mismo nivel        Ejemplo de arriba
    Degenerado      Cada nodo tiene un solo hijo                                                ABB
    Balanceado      Las alturas de los subárboles de cada nodod difieren poco                   AVL, rojo-negro

    Los 4 recorridos de un árbol
    Recorrer = visitar cada nodo excatamente una vez. Los tres primeos son en profundidad y su nombre indica en qué momento se visita la raíz

    Recorrido           Orden               Resultado               Uso típico
    Preorden            Raíz, izq, der      50-30-20-40-70-60-80    Copiar o serializar un arreglo
    Inorden             Izq, raíz, der      20-30-40-50-60-70-80    En un ABB
    Postorden           Izq, der, raíz      20-40-30-60-80-70-50    Liberar memoria, evaluar expreción
    Por niveles (BFS)   Nivel x Nivel, izq der                      Imprimir por niveles
*/

#include <iostream>
#include <queue>
#include <stack>
#include <algorithm>        //std::max
using namespace std;

struct NodoA
{
    int dato;
    NodoA* izq;
    NodoA* der;
    NodoA(int v) : dato(v), izq(nullptr), der(nullptr) {}
};

// -- Recorridos en profundidad (recursivos) --
void preorden(NodoA* r){
    if (!r) return;                 // caso base: subárbol vacío
    cout << r->dato << " ";         // raíz
    preorden(r->izq);               // izq
    preorden(r->der);               // der
}

void inorden(NodoA* r){
    if (!r) return;
    inorden(r->izq);
    cout << r->dato << " ";
    inorden(r->der);
}

void postorden(NodoA* r){
    if (!r) return;
    postorden(r->izq);
    postorden(r->der);
    cout << r->dato << " ";
}

// -- Por niveles: usa una FILA --
void porNiveles(NodoA* r){
    if (!r) return;
    queue<NodoA*> q;
    q.push(r);
    while (!q.empty()){
        NodoA* act = q.front(); q.pop();
        cout << act->dato << " ";
        if (act->izq) q.push(act->izq);
        if (act->der) q.push(act->der);
    }
}

// -- Inorden iterativo: usa una PILA (lo que hace la recurson por dentro) --
void inordenIterativo(NodoA* r){
    stack<NodoA*> s;
    NodoA* act = r;
    while(act || !s.empty()){
        while(act) { s.push(act); act = act->izq; } //bajar todo a la izq
        act = s.top(); s.pop();
        cout << act->dato << " ";
        act = act->der;                             // luego bajar todo der
    }
}

int main(){
    NodoA* raiz = new NodoA(50);
    raiz->izq = new NodoA(30);
    raiz->der = new NodoA(70);
    raiz->izq->izq = new NodoA(20);
    raiz->izq->der = new NodoA(40);
    raiz->der->izq = new NodoA(60);
    raiz->der->der = new NodoA(80);

    preorden(raiz);     cout << "\n";
    inorden(raiz);      cout << "\n";
    postorden(raiz);     cout << "\n";
    porNiveles(raiz);     cout << "\n";
}

/*
    Complejidad de todos los recorridos: O(n) en tiempo (cada nodo se visita una vez). En espacio, los recursivos usan O(h) por la pila de llamadas, y por niveles usa O(ancho máximo) por la fila.
*/

/*
    Árbol Binario de Búsqueda, ABB

    Un ABB (BST, Binary Search Tree) es un árbol binario donde, para cada nodo, todo lo que está en su subárbol izquierdo es menor y todo lo que está en su subárbol derecho es mayor. Esa regla permite descartar la mitad del árbol en cada comparación, como en la búsqueda binaria.

    Analogía: el juego de "adivina el número" con pistas de "más alto" o "más bajo". Aplicaciones: diccionarios y conjuntos ordenados (std::map y std::set usan un árbol balanceado de este tipo), autocompletado, índices en memoria y rangos ("dame todos los valores entre 30 y 60").

    Error de concepto muy común: no basta con que cada hijo izquierdo sea menor que su padre; debe ser menor que todos sus ancestros hacia los que está a la izquierda. En el árbol siguiente, 55 está a la derecha de 30 (bien) pero a la izquierda de 50 (mal), así que no es ABB:

         50
       /
     30
       \
        55     <- 55 > 50, pero está en el subárbol izquierdo de 50

    Búsqueda e inserción
    Ambas siguen el mismo camino: comparar con el nodo actual e ir a la izquierda si el valor es menor, o a la derecha si es mayor. La inserción siempre agrega el nodo nuevo como hoja.

    Insertar 50, 30, 70, 20, 40, 60, 80 (en ese orden) produce el árbol perfecto de la sección anterior. Insertar los mismos valores ordenados (20, 30, 40, …) produce un árbol degenerado:

20
  \
   30
     \
      40
        \
         50 ...   <- altura n: buscar cuesta O(n), igual que una lista

    Caso            Situación               Qué se hace                                   Ejemplo
    1               El nodo es hoja         Se borra y el padre apunta a nullptr          Eliminar el 20
    2               El nodo tien un         El hijo "sube" y toma su lugar                Ya sin 20, eliminar 30: sube 40
                    solo hijo
    3               El nodo tiene dos       Se copia el sucesor inorden (mínimo del       Eliminar 50: su sucesor es 60
                    hijos                   subárbol derecho) en el nodo y se elimina
                    

    Eliminar 50 (caso 3):

        50                     60
      /    \                 /    \
    30      70     ->      30      70
   /  \    /  \           /  \       \
  20  40  60  80         20  40       80

  Tambien es válido usar el predecesor inorden (máximo del subárbol izquierdo, 40 en el ejemplo. Lo importate es que el valor que sube conserve la propiedad del ABB)
*/

#include <iostream>
using namespace std;

struct NodoA
{
    int dato;
    NodoA* izq;
    NodoA* der;
    NodoA(int v) : dato(v), izq(nullptr), der(nullptr) {}
};

class ABB{
    NodoA* raiz = nullptr;

    NodoA* insertar(NodoA* r, int v){
        if (!r) return new NodoA(v);            // lugar encontrado: nueva hoja
        if (v < r->dato)    r->izq = insertar(r->izq, v);
        if (v < r->dato)    r->der = insertar(r->der, v);
        // si v == r->dato jo se inserta (sin duplicados)
        return r;
    }

    NodoA* minimo(NodoA* r) const{
        while (r && r->izq) r = r->izq;     // el mínimo está a la izquierda del TODO!!!!
        return r;
    }

    NodoA* eliminar(NodoA* r, int v){
        if (!r) return nullptr;     // no estaba
        if (v < r->dato)        r->izq = eliminar(r->izq, v);
        else if (v > r->dato)        r->der = eliminar(r->der, v);
        else {          // encontrado
            if (!r->izq){       // Casos 1 y 2 (sin hijos izquierdo)
                NodoA* d= r->der;
                delete r;
                return d;
            }
            if (!r->der){       // Caso 2 (sin hijos derecha)
                NodoA* i = r->izq;
                delete r;
                return i;
            }
            NodoA* suc = minimo(r->der); // Caso 3: dos hijos
            r->dato = suc->dato;        // copiamos el sucesor
            r->der = eliminar(r->der, suc->dato);       // borrar el sucesor original
        }
        return r;
    }

    void inorden(NodoA* r) const {
        if (!r) return;
        inorden(r->izq);
        cout << r->dato << " ";
        inorden(r->der);
    }

    void liberar(NodoA* r){
        if(!r) return;
        liberar(r->izq);
        liberar(r->der);
        delete r;
    }

public:
    ABB() = default;
    ABB(const ABB&) = delete;
    ABB& operator=(const ABB&) = delete;
    ~ABB() { liberar(raiz); }

    void insertar(int v) { raiz = insertar(raiz, v); }
    void eliminar(int v) { raiz = eliminar(raiz, v); }

    bool buscar(int v) const {
        NodoA* p = raiz;
        while (p) {
            if (v == p->dato) return true;
            p = (v < p->dato) ? p->izq : p->der;
        }
        return false;
    }

    void imprimir() const { inorden(raiz); cout << "\n"; }
};

int main(){
    ABB t;
    for (int v: {50, 30, 70, 20, 40, 60, 80}) t.insertar(v);
    t.imprimir();
    cout << t.buscar(60) << "\n";
    t.eliminar(20);
    t.eliminar(30);
    t.eliminar(50);
    t.imprimir();
}