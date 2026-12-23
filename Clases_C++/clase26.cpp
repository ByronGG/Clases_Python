/*
    Recursión y divide y vencerás
    Una función es recursiva cuando se llama a sí misma para resolver una versión más pequeña del mismo problema. Toda recursión correcta tiene dos partes: un caso base, que se resuelve directamente y detiene las llamdas, y un caso recursivo, que reduce el problema y se acerca al caso base.

    Analogía: las muñecas rusas (matroskas); para llegar a la más pequeña se abre una, luego la de adentro, y así hasta la última, que ya no se abre (caso base).

    Aplicaciones: recorridos de árboles, DFS, merge sort, quicksort, búsqueda binaria, backtracking (sudokus, laberintos) y procesar estructuras anidadas como JSON o carpetas.

    REGLAS DE ORO
    - Debe existir al menos un caso base: Recursión infinita y stack overflow
    - Cada llama debe acercarse al caso base: También recursión infita (por quemplo, f(n) que llama a f(n))

        * La pila de llamadas: qué pasa en memoria
        Cada llamada crea un marco (stack frame) en el stack con sus parámetros y cariables locales. Los marcos se apilan al llamar y se desapilan al regresar: es exactamente la pila (LIFO) de la pestaña principal.

*/

long long factorial(int n){
    if (n <= 1) return 1;          // caso base
    return n * factorial(n - 1);  // caso recurivo:  n se acerca a 1 (disminuyendo)
}

/*
factorial(4)                         Pila de llamadas (el tope arriba)
= 4 * factorial(3)                   | factorial(1) -> regresa 1     |
      = 3 * factorial(2)             | factorial(2) espera           |
            = 2 * factorial(1)       | factorial(3) espera           |
                  = 1                | factorial(4) espera           |
            = 2 * 1 = 2              | main                          |
      = 3 * 2 = 6
= 4 * 6 = 24                         Fase de ida: se apilan 4 marcos
                                     Fase de regreso: se desapilan y multiplican
*/

#include <iostream>
using namespace std;

// Torres de Hanói: mover n discos de 'origen' a 'destino'
void hanoi(int n, char origen, char auxiliar, char destino){
    if(n == 0) return;
    hanoi(n - 1, origen, destino, auxiliar);    // 1) quitar los n-1 de encima
    cout << "Disco " << n << ": " << origen << " -> " << destino << "\n";
    hanoi(n - 1, auxiliar, origen, destino);     // 2) ponerlos sobre el grande
}

// Búsqueda binaria recursiva: divide y venceras, O(lon n)
int binaria(const int a[], int izq, int der, int v){
    if (izq > der) return -1;           // caso base: rango vacío
    int mid = izq + (der - izq) / 2;
    if (a[mid] == v) return mid;        // caso base: encontrado
    if (v < a[mid]) return binaria(a, izq, mid - 1, v);
    return binaria(a, mid + 1, der, v);
}

/*
    TAREA:
        Escribe una función recursiva para sacar la potencia de n 
*/


int funcionRecursiva(int n, int potencia) {
    if (potencia == 0){
        return 1;
    }
    else {    
        return n * funcionRecursiva(n, potencia); 
    }
}

long long potencia(long long x, int num){
    if (num == 0) return 1;
    long long mitad = potencia(x, num / 2);     // se calcula UNA vez
    return (num % 2 == 0) ? mitad * mitad : mitad * mitad * x;
}


int main() {
    int n = 2;
    int potencia = 3;
    cout << funcionRecursiva(n, potencia) << endl;
}
