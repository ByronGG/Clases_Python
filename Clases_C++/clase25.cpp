/*
    Un grafo G = (V, E) es un conjunto de vértices (nodos) V unidos por aristas (conexiones) E, sin raíz ni jerarquía. Un árbol es un caso particular de grafo: conexo, sin ciclos y con exactamente V − 1 aristas.

    Analogía: un mapa de ciudades y carreteras, o una red social donde las personas son vértices y las amistades aristas. Aplicaciones: rutas de GPS, redes de computadoras, recomendaciones ("personas que quizá conozcas"), dependencias de paquetes (npm, pip), planificación de proyectos, flujos de trabajo en n8n y circuitos.
*/

/*
    Vocabulario de Grafos (Posible preguntas de examen!!!)

    Vértice ->Elemento del grafo
    Arista -> Conexión entre dos vértices
    Adyacentes (vecinos) -> Vértices unidos por una arista
    Grado -> Número de aristas de un vértice
    Grado de entrada / salida -> En dirigidos: aristas que llegan / salen
    Camino -> Secuencia de vértices unidos por aristas
    Ciclo -> Camino que regresa a su inicio sin repetir aristas
    Conexo -> Existe un camino entre cualquier par de vértices
    Componente conexa -> Grupo máximo de vértices conectados entre sí
    Peso -> Costo asociado a una arista (distancia, tiempo, precio)

    Tipos de Grafos
    Tipo            Caracteriscias                              Ejemplo Real
    No dirigido     Las artistas van en ambos sentidos          Amistades de Facebook
    Dirigido        Las aristas tiene sentido (a->b)            Seguir en instagram, links web
    Ponderado       Cada arista tien un peso                    Mapa con kilómetros
    Acíclico(DAG)   Dirigido y sin ciclos                       Pipelines de CI
    Denso/Disperso  Muchas aristas (E=V^2)/pocas(E=V)           Casi todas las redes reales

    Las dos representaciones principales de un grafo
    * Matriz de adyacencia: una matriz V x V donde m[u][v] = 1 si existe la ariasta u-v (o el peso, si es podenrado). Es un grado no dirigido es simétrica.

        0   1   2   3   4   5
    0   0   1   1   0   0   0
    1   1   0   0   1   1   0
    2   1   0   0   0   1   0
    3   0   1   0   0   0   1
    4   0   1   1   0   0   1
    5   0   0   0   1   1   0

    * Lista de adyacencia: un arreglo de V listas; la lista de u contiene a sus vecinos. Es la más usada en prácticas.

    0: 1, 2
    1: 0, 3, 4
    2: 0, 4
    3: 1, 5
    4: 1, 2, 5
    5: 3, 4
*/

#include <iostream>
#include <vector>
using namespace std;

class Grafo{
    int V;
    bool dirigido;
    vector<vector<int>> ady;  //lista de adyacencia

public:
    Grafo(int v, bool dir = false) : V(v), dirigido(dir), ady(v) {}

    void agregarArista(int u, int w){
        ady[u].push_back(w);
        if(!dirigido) ady[w].push_back(u); // NO DIRIGIDO: EN AMBOS SENTIDOS
    }

    int vertices() const {return V;}
    const vector<int>& vecinos(int u) const { return ady[u]; }

    void imprimr() const{
        for(int u = 0; u < V; u++){
            cout << u << ": ";
            for(int w : ady[u]) cout << w << " ";
            cout << "\n";
        } 
    }

    vector<vector<int>> comoMatriz() const {
        vector<vector<int>> m(V, vector<int>(V, 0));
        for (int u = 0; u < V; u++)
            for (int w : ady[u]) m[u][w] = 1;
        return m;
    }
};

/*
    Este grafo se reutiliza en BFS, DFS y Khan. Existe un tercerra representación, la lista de aritas (vector<pair<int, int>>), útil para algorimos que procesan aristas ordenadas por peso, como el Kruskal.
*/

/*
    BFS y DFS
    BFS y DFS son las dos formas fundamentales de recorrer un grafo. La única diferencia de fondo es la estructura auxiliar: BFS usa una fila (explora por capas, de lo cercano a lo lejano) y DFS usa una pila o recursión (se va lo más profundo posible y luego regresa). Ambos marcan los vértices visitados para no entrar en ciclos infinitos.

    Analogía: BFS es una piedra que cae en un estanque y forma ondas cada vez más grandes; DFS es recorrer un laberinto con la mano pegada a la pared, retrocediendo solo cuando no hay salida.

    BFS: Búsqueda en anchura
        1. Marcar el origen como visitado y meterlo a la fila.
        2. Mientras la fila no esté vacía: sacar u, procesarlo y meter a la fila cada vecino no visitado, marcándolo al meterlo.

    Traza desde 0 en el grafo de ejemplo (vecinos en orden ascendente):
    
    Paso    Sale de la fila     Vecinos nuevos que entran           Fila después
    Inicio  -                   0                                   [0]
    1       0                   1,2                                 [1,2]
    2       1                   3,4                                 [2,3,4]
    3       2                   ninguno(0 y 4 ya marcados)          [3,4]
    4       3                   5                                   [4,5]
    5       4                   ninguno                             [5]
    6       5                   ninguno                             []

    Orden de visita: 0 1 2 3 4 5. Distancia desde 0:d(1) = d(2) = 1,d(3) = d(4) = 2,d(5) = 3.
    En un grafo sin pesos, BFS encunetra el camino con menos aristas. Guardadndo el padre de cada vértice se reconstruye: padre(5) = 3, padre(3) = 1, padre(1) = 0 -> camino 0->1->3->5.

    DFS: búsqueda en profundidad.
        1. Marca u como vistado y procesarlo.
        2. Para cada vecino no vcisitado, aplicar DFS recursivamente. Al terminar con todos, regresa(backstracking).
    
    Traza revursiva desde 0:
    dfs(0) -> visita 0
        dfs(1) -> visita 1          (vecino 0 ya visitado)
            dfs(3) -> visita 3      
                dfs(5) -> visita 5
                    dfs(4) -> visita 4 (vecino 1 ya visitado)
                        dfs(2) -> visita 2 (0 y 4 ya visitados) -> regresar
                    regresa a 5, 3, 1, 0: todos sus vecinos ya vistados
    Orden de visita: 0 1 3 5 4 2
*/