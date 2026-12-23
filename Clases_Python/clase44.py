"""
    Ordenar es acomodar los elementos según un criterio. Muchos problemas se vuelven fáciles con datos ordenados: búsqueda binaria, eliminar duplicados, encontrar la mediana o mezclar listas. En Python casi siempre se usa sorted(), pero implementar los algoritmos a mano es lo que permite entender su complejidad.
    Analogía: acomodar una mano de cartas (inserción), juntar dos montones ya ordenados (merge sort) o separar a un grupo entre "más bajos" y "más altos" que alguien elegido como referencia (quicksort). Aplicaciones: resultados de búsqueda, tablas ordenables, ORDER BY en SQL y preparar datos para búsqueda binaria.

    Propiedad      Significado                                  Por qué importa
    Estable        Elementos con la misma clave                 Ordenar por apellido y luego por
                   Concervan su orden original                  calificaicón sin perder el primer orden
    In-Place       Usa O(1) de memoria extra (o casi)           Importa con listas enormes

    Algoritmos cuadráticos
    Burbuja: recoore la lista intercambiando vecinos desordenados; en cada pasada el mayor "sube" al final.
    Inserción: Toma cada elemento y lo desliza hacia la izquierda hasta su lugar.

    Ejemplo de lista => [5, 2, 4, 6, 1, 3]

    Empieza la lista (Inicialización) [5,2,4,6,1,3]
    Primera iteración (i=1) (Inserción) [5>2 NO => 2,5,4,6,1,3]
    Segunda iteración (i=2) (Inserción) [5>4 NO => 2,4,5,6,1,3]
    Tercera iteración (i=3) (Inserción) [5>6 SI => 2,4,5,6,1,3]
    Cuarta iteración (i=4) (Inserción) [6>1 NO | 5>1 NO | 4>1 NO | 2>1 NO => 1,2,4,5,6,3]
    Quinta iteración (i=5) (Inserción) [6>3 NO | 5>3 NO | 4>3 NO | 2>3 SI => 1,2,3,4,5,6]

    Paso    Elementos que se interta        Lista después
    i=1     2                               [2,5,4,6,1,3] 
    i=2     4                               [2,4,5,6,1,3]
    i=3     6                               [2,4,5,6,1,3] (Ya estaba en su lugar)
    i=4     1                               [1,2,4,5,6,3]
    i=5     3                               [1,2,3,4,5,6]
"""

# Burbuja
def burbuja(a):
    n = len(a)
    for i in range(n - 1):
        for j in range(n - 1 - i):
            if a[j] > a[j + 1]:
                a[j], a[j + 1] = a[j + 1], a[j]

# Inserción
def insercion(a):
    for i in range(1, len(a)): 
        actual = a[i]
        j = i - 1
        while j >= 0 and a[j] > actual:
            a[j + 1] = a[j]
            j -= 1
        a[j + 1] = actual

"""
    Tarea: Burbuja que se detiene sola. Modifica burbuja para que termine en 
    cuanto una pasada completa no haga intercambios. ¿Cuál es su complejidad 
    con una lista ya ordenada?
"""

def burbuja(a):
    n = len(a)
    for i in range(n - 1):
        intercambio = False
        for k in range (n - 1 - i):
            if a[k] > a[k + 1]:
                a[k], a[k + 1] = a[k + 1], a[k]
                intercambio = True
            if intercambio == False:
                break


# def burbuja(a):
#    n = len(a)
#    for i in range(n - 1):
#        for j in range(n - 1 - i):
#            if a[j] > a[j + 1]:
#                a[j], a[j + 1] = a[j + 1], a[j]