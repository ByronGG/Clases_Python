"""
    Merge Sort
    1. Dividir la lista en dos mitades 
    2. Ordenar cada mitad recursivamente (caso base: 0 o 1 elemento)
    3. Mezclar las dos mitades ordenadas

        [38 27 43 3 9 82 10]
           /               \
     [38 27 43 3]       [9 82 10]          dividir
      /       \          /     \
  [38 27]   [43 3]    [9 82]   [10]
   /  \      /  \      /  \      |
 [38] [27] [43] [3]  [9] [82]  [10]
   \  /      \  /      \  /      |
  [27 38]   [3 43]    [9 82]   [10]       mezclar
      \       /          \     /
     [3 27 38 43]       [9 10 82]
             \           /
         [3 9 10 27 38 43 82]

    Hay log^2 n niveles y en cada uno se mezclan n elementos: O(n log n) siempre. Es estable y usa O(n) de memoria extra
"""

def mezclar(izq, der):
    resultado = []
    i = j = 0
    while i < len(izq) and j < len(der):
        if izq[i] <= der[j]:
            resultado.append(izq[i]); i += 1
        else:
            resultado.append(der[j]); j += 1
    resultado.extend(izq[i:])
    resultado.extend(der[j:])
    return resultado


def merge_sort(a):
    if len(a) <= 1:
        return a[:]
    mid = len(a) // 2
    return mezclar(merge_sort(a[:mid]), merge_sort(a[mid:]))

"""
    Aquí las rebanadas a[:mid] sí son aceptables: merge sort ya necesita O(n) de memoria extra por diseño
"""


"""
CONTADOR =  ES UNA VARIABLE QUE SE INICIALIZA (NORMALMENTE EN 0) SE USA PARA CONTAR CASOS, OBJETOS, SUCESOS POR EJEMPLO: EN UN CICLO DE PRODUCTOS QUIERES SABER CUANTAS VECES SUCEDE ALGO!

    contador = 0
    for i in range(11)
        contador suma X cosas según la logica por ejemplo (saber cuantos números pares existen entre el 1 al 10)
        el cotador me daría el resultado de 5, ya que para eso el contador va incremtando 1 en 1 cada vez que la condicion se cumpla

    for i in range(15)
        if n % 2:
            contador ++

    [1][2][3][4][5][6][7][8][9][10][11][12][13][14]
                          ^
        c     c     c     c

ITERADOR = ES UNA VARIABLE (FLECHA) QUE SE MUEVE DURANTE EL RECORRIDO DE UN BUCLE/CICLO QUE INICIAR AL PRINCIPIO Y LLEGA AL FINAL DE LOS INCICES DE UN ARREGLO

    for i in range(10)
        i es el iterador que llega de 0 a 9 (no a 10 porque python empieza en 0)

    [][][][][][][][][][][][][][]
       k   j            i
       ^   ^            ^
"""

"""
    Quicksort
    1. Eligir un pivote
    2. Particionar: a la izquierda los menores o iguales, a la derecha los mayores; el pivote queda en su posición final
    3. Ordenar recusrivamente las dos partes.

    a = [8, 3, 5, 1, 9, 2]

    j   a[j]    ¿a[j]<=2?    Acción                 Lista
    0   8       No           -                      [8, 3, 5, 1, 9, 2]
    1   3       No           -                      [8, 3, 5, 1, 9, 2]
    2   5       No           -                      [8, 3, 5, 1, 9, 2]
    3   1       Sí           i=0, intercambiar
                             a[0] y a[3]            [1, 3, 5, 8, 9, 2]
    4   9       No           -                      [1, 3, 5, 8, 9, 2]
    Fin -       -           Pivote a la posicón
                            i + 1 = 1               [1, 2, 5, 8, 9, 3]
"""

def particion(a, izq, der):
    pivote = a[der]
    i = izq - 1         # frontera de los "menores o iguales"
    for j in range(izq, der):
        if a[j] <= pivote:
            i += 1
            a[i], a[j] = a[j], a[i]
    a[i + 1], a[der] = a[der], a[i + 1]     # pivote a su lugar final
    return i + 1

def quick_sort(a, izq=0, der=None):
    if der is None:
        der = len(a) - 1
    if izq >= der:
        return
    p = particion(a, izq, der)
    quick_sort(a, izq, p - 1)
    quick_sort(a, p + 1, der)

"""
    Versión "pythónica" que suele aparecer en internet o libros

    def quick_sort_corto(a):
        if len(a) <= 1:
            return a
        pivote, resto = a[0], a[1:]
        return (quick_sort_corto([x for x in resto if x <= pivote]) + [pivote]
                + quick_sort_corto([x for x in resto if x > pivote]))

    Es muy legible y sirve para explicar la idea, pero crea listas nuevas en cada nivel (no es in-place) y con datos ya ordenados cae en O(n^2) y en RecursionError con pocos miles de elementos.

    Peor caso de quicksort: si el pivote siempre es mayor o el menor, el costo es O(n^2). Se evita con un pivote aleatorio (random.randint(izq, der)) o la mediana de tres.
"""


"TAREA  El k-ésimo menor (quickselect). Encuentra el k-ésimo elemento más pequeño (k empieza en 0) sin ordenar toda la lista, reutilizando particion. Ejemplo: [7, 10, 4, 3, 20, 15], k = 2 → 7."

