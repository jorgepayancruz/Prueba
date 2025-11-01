#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ==========================================================
// Ejercicio 1: Estadísticas básicas de un arreglo
// ==========================================================
void leer_arreglo(int *a, size_t n) {
    for (size_t i = 0; i < n; i++)
        scanf("%d", &a[i]);
}

void min_max_prom(const int *a, size_t n, int *minv, int *maxv, double *prom) {
    *minv = *maxv = a[0];
    long suma = 0;
    for (size_t i = 0; i < n; i++) {
        if (a[i] < *minv) *minv = a[i];
        if (a[i] > *maxv) *maxv = a[i];
        suma += a[i];
    }
    *prom = (double)suma / n;
}

void ejercicio1() {
    int n;
    printf("Ingrese n: ");
    scanf("%d", &n);
    int a[n];
    leer_arreglo(a, n);

    int minv, maxv;
    double prom;
    min_max_prom(a, n, &minv, &maxv, &prom);

    printf("min=%d max=%d prom=%.2f\n", minv, maxv, prom);
}

// ==========================================================
// Ejercicio 2: Rotación circular in-place
// ==========================================================
void reverse(int *a, size_t i, size_t j) {
    while (i < j) {
        int temp = a[i];
        a[i] = a[j];
        a[j] = temp;
        i++;
        j--;
    }
}

void rotar_derecha(int *a, size_t n, size_t k) {
    if (n == 0) return;
    k %= n;
    reverse(a, 0, n - 1);
    reverse(a, 0, k - 1);
    reverse(a, k, n - 1);
}

void ejercicio2() {
    int n, k;
    printf("Ingrese n y k: ");
    scanf("%d %d", &n, &k);
    int a[n];
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    rotar_derecha(a, n, k);
    printf("Resultado: ");
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

// ==========================================================
// Ejercicio 3: Normalizar cadenas
// ==========================================================
size_t normalizar_espacios(const char *in, char *out, size_t outcap) {
    size_t i = 0, j = 0;
    int en_palabra = 0;
    while (isspace((unsigned char)in[i])) i++;

    for (; in[i] != '\0' && j + 1 < outcap; i++) {
        if (isspace((unsigned char)in[i])) {
            if (en_palabra) {
                out[j++] = ' ';
                en_palabra = 0;
            }
        } else {
            out[j++] = in[i];
            en_palabra = 1;
        }
    }
    if (j > 0 && out[j - 1] == ' ') j--;
    out[j] = '\0';
    return j;
}

void ejercicio3() {
    char in[1000], out[1000];
    getchar(); // limpiar buffer
    printf("Ingrese una frase:\n");
    fgets(in, sizeof(in), stdin);
    size_t len = normalizar_espacios(in, out, sizeof(out));
    printf("Salida: '%s'\nLongitud: %zu\n", out, len);
}

// ==========================================================
// Ejercicio 4: Matriz — suma por filas y columnas
// ==========================================================
int **mat_crear(size_t m, size_t n) {
    int **A = malloc(m * sizeof(int *));
    for (size_t i = 0; i < m; i++)
        A[i] = malloc(n * sizeof(int));
    return A;
}

void mat_destruir(int **A, size_t m) {
    for (size_t i = 0; i < m; i++)
        free(A[i]);
    free(A);
}

void mat_sumas(int **A, size_t m, size_t n, int *sumF, int *sumC) {
    for (size_t i = 0; i < m; i++) sumF[i] = 0;
    for (size_t j = 0; j < n; j++) sumC[j] = 0;
    for (size_t i = 0; i < m; i++)
        for (size_t j = 0; j < n; j++) {
            sumF[i] += A[i][j];
            sumC[j] += A[i][j];
        }
}

void ejercicio4() {
    size_t m, n;
    printf("Ingrese m y n: ");
    scanf("%zu %zu", &m, &n);
    int **A = mat_crear(m, n);
    for (size_t i = 0; i < m; i++)
        for (size_t j = 0; j < n; j++)
            scanf("%d", &A[i][j]);

    int sumF[m], sumC[n];
    mat_sumas(A, m, n, sumF, sumC);
    printf("sumF: [");
    for (size_t i = 0; i < m; i++) printf("%d%s", sumF[i], i == m - 1 ? "]\n" : ",");
    printf("sumC: [");
    for (size_t j = 0; j < n; j++) printf("%d%s", sumC[j], j == n - 1 ? "]\n" : ",");
    mat_destruir(A, m);
}

// ==========================================================
// Ejercicio 5: Registro de estudiantes
// ==========================================================
typedef struct {
    char nombre[40];
    int edad;
    double promedio;
} Estudiante;

int cmp_prom_desc(const void *a, const void *b) {
    double pa = ((Estudiante *)a)->promedio;
    double pb = ((Estudiante *)b)->promedio;
    if (pa < pb) return 1;
    if (pa > pb) return -1;
    return 0;
}

int buscar_nombre(Estudiante *v, size_t n, const char *clave) {
    for (size_t i = 0; i < n; i++) {
        if (strcmp(v[i].nombre, clave) == 0)
            return (int)i;
    }
    return -1;
}

void ejercicio5() {
    size_t n;
    printf("Ingrese número de estudiantes: ");
    scanf("%zu", &n);
    Estudiante *v = malloc(n * sizeof(Estudiante));
    for (size_t i = 0; i < n; i++)
        scanf("%s %d %lf", v[i].nombre, &v[i].edad, &v[i].promedio);

    qsort(v, n, sizeof(Estudiante), cmp_prom_desc);
    printf("Top 3 estudiantes:\n");
    for (size_t i = 0; i < n && i < 3; i++)
        printf("%s %.2f\n", v[i].nombre, v[i].promedio);

    char clave[40];
    printf("Nombre a buscar: ");
    scanf("%s", clave);
    int pos = buscar_nombre(v, n, clave);
    if (pos >= 0) printf("Encontrado en índice %d\n", pos);
    else printf("No encontrado\n");

    free(v);
}

// ==========================================================
// Ejercicio 6: Lista dinámica simple
// ==========================================================
typedef struct Nodo {
    int x;
    struct Nodo *sig;
} Nodo;

Nodo *push_front(Nodo *head, int val) {
    Nodo *nuevo = malloc(sizeof(Nodo));
    nuevo->x = val;
    nuevo->sig = head;
    return nuevo;
}

Nodo *push_back(Nodo *head, int val) {
    Nodo *nuevo = malloc(sizeof(Nodo));
    nuevo->x = val;
    nuevo->sig = NULL;
    if (!head) return nuevo;
    Nodo *p = head;
    while (p->sig) p = p->sig;
    p->sig = nuevo;
    return head;
}

Nodo *pop_front(Nodo *head) {
    if (!head) return NULL;
    Nodo *temp = head->sig;
    free(head);
    return temp;
}

void imprimir(Nodo *head) {
    for (Nodo *p = head; p; p = p->sig)
        printf("%d ", p->x);
    printf("\n");
}

void liberar(Nodo *head) {
    while (head) {
        Nodo *tmp = head;
        head = head->sig;
        free(tmp);
    }
}

void ejercicio6() {
    Nodo *lista = NULL;
    char cmd[10];
    int val;
    printf("Comandos: pf x | pb x | pop | fin\n");
    while (scanf("%s", cmd) && strcmp(cmd, "fin") != 0) {
        if (strcmp(cmd, "pf") == 0) { scanf("%d", &val); lista = push_front(lista, val); }
        else if (strcmp(cmd, "pb") == 0) { scanf("%d", &val); lista = push_back(lista, val); }
        else if (strcmp(cmd, "pop") == 0) { lista = pop_front(lista); }
    }
    imprimir(lista);
    liberar(lista);
}

// ==========================================================
// Ejercicio 7: Punteros a función
// ==========================================================
int doble(int x) { return 2 * x; }
int cuadrado(int x) { return x * x; }

void aplicar(int *a, size_t n, int (*op)(int)) {
    for (size_t i = 0; i < n; i++)
        a[i] = op(a[i]);
}

void ejercicio7() {
    int n, opcion;
    printf("Ingrese cantidad de números: ");
    scanf("%d", &n);
    int a[n];
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);

    printf("1. Doble\n2. Cuadrado\nElige: ");
    scanf("%d", &opcion);

    if (opcion == 1) aplicar(a, n, doble);
    else aplicar(a, n, cuadrado);

    printf("Resultado: ");
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

// ==========================================================
// Ejercicio 8: Archivo + estructuras (ventas)
// ==========================================================
typedef struct {
    char prod[32];
    int unidades;
    double precio;
} Venta;

void ejercicio8() {
    FILE *f = fopen("ventas.csv", "r");
    if (!f) {
        perror("Error al abrir ventas.csv");
        return;
    }

    Venta *v = NULL;
    size_t n = 0;
    char linea[128];
    while (fgets(linea, sizeof(linea), f)) {
        v = realloc(v, (n + 1) * sizeof(Venta));
        if (!v) {
            perror("Error de memoria");
            fclose(f);
            return;
        }
        sscanf(linea, "%31[^,],%d,%lf", v[n].prod, &v[n].unidades, &v[n].precio);
        n++;
    }
    fclose(f);

    if (n == 0) {
        printf("Archivo vacío.\n");
        free(v);
        return;
    }

    double total = 0, maxv = 0;
    size_t idx_max = 0;
    for (size_t i = 0; i < n; i++) {
        double subtotal = v[i].unidades * v[i].precio;
        total += subtotal;
        if (subtotal > maxv) {
            maxv = subtotal;
            idx_max = i;
        }
    }

    printf("Total vendido: %.2f\n", total);
    printf("Producto más vendido: %s\n", v[idx_max].prod);
    printf("Ticket promedio: %.2f\n", total / n);

    free(v);
}
int main() {
    int opcion;
    printf("Seleccione un numero del 1 al 8 correspondiente al ejercicio a ejecutar (1-8): ");
    scanf("%d", &opcion);

    switch (opcion) {
        case 1: ejercicio1(); break;
        case 2: ejercicio2(); break;
        case 3: ejercicio3(); break;
        case 4: ejercicio4(); break;
        case 5: ejercicio5(); break;
        case 6: ejercicio6(); break;
        case 7: ejercicio7(); break;
        case 8: ejercicio8(); break;
        default:
            printf("Opción no válida.\n");
    }
    return 0;
}