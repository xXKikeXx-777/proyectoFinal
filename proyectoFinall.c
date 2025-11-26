#include <stdio.h>      // Entradas/salidas
#include <stdlib.h>     // malloc, realloc, free
#include <string.h>     // cadenas
#include <time.h>       // fechas

// =========================
//    ESTRUCTURA LIBRO
// =========================
typedef struct {
    int id;                 // ID del libro
    char titulo[100];       // Título
    char autor[50];         // Autor
    char isbn[20];          // ISBN
    int anio;               // Año
    char categoria[30];     // Categoría
    int disponible;         // 1= disponible
} Libro;

// =========================
//    ESTRUCTURA USUARIO
// =========================
typedef struct {
    int id;               // ID usuario
    char nombre[50];      // Nombre
    char carrera[50];     // Carrera
    int matricula;        // Matrícula
    int activo;           // 1=activo
} Usuario;

// =========================
//    ESTRUCTURA PRESTAMO
// =========================
typedef struct {
    int id;                    // ID préstamo
    int id_libro;              // ID libro prestado
    int id_usuario;            // ID usuario
    char fecha_prestamo[20];   // Fecha entrega
    char fecha_devolucion[20]; // Fecha límite
    int devuelto;              // 1=devuelto
} Prestamo;

// Arreglos dinámicos
Libro **libros = NULL;
Usuario **usuarios = NULL;
Prestamo **prestamos = NULL;

// Contadores
int totalLibros = 0;
int totalUsuarios = 0;
int totalPrestamos = 0;

// Autoincrementos
int ultimoIdLibro = 0;
int ultimoIdUsuario = 0;
int ultimoIdPrestamo = 0;

// Genera ID nuevo
int generarId(int *ultimo_id) {
    (*ultimo_id)++;       // Incrementa
    return *ultimo_id;    // Retorna
}

// Validar formato DD/MM/AAAA
int validaFecha(char *fecha) {
    if (strlen(fecha) != 10) return 0;            // Largo incorrecto
    if (fecha[2] != '/' || fecha[5] != '/') return 0;  // Sin slashes

    int d = atoi(fecha);          // Día
    int m = atoi(fecha + 3);      // Mes
    int a = atoi(fecha + 6);      // Año

    if (d < 1 || d > 31) return 0;
    if (m < 1 || m > 12) return 0;
    if (a < 1900 || a > 2100) return 0;

    return 1;                     // Fecha válida
}

// Sumar 15 días
void calcularFechaDevolucion(char *fecha_prestamo, char *fecha_devolucion) {
    int d = atoi(fecha_prestamo);      
    int m = atoi(fecha_prestamo + 3);
    int a = atoi(fecha_prestamo + 6);

    d += 15;                          // Suma días

    int diasMes[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

    if (d > diasMes[m]) {             // Si se pasa del mes
        d -= diasMes[m];
        m++;
        if (m > 12) {                 // Salta de año
            m = 1;
            a++;
        }
    }

    sprintf(fecha_devolucion, "%02d/%02d/%04d", d, m, a);  // Guarda fecha
}

// Agregar libro
Libro **agregarLibro(Libro **libros, int *totLibros) {

    libros = (Libro**)realloc(libros, (*totLibros + 1) * sizeof(Libro*)); // Redimensiona
    libros[*totLibros] = (Libro*)malloc(sizeof(Libro));                   // Crea libro

    Libro *nuevo = libros[*totLibros];

    printf("\n=== REGISTRO DE LIBRO ===\n");
    nuevo->id = generarId(&ultimoIdLibro);        // ID automático

    printf("Titulo: ");
    fgets(nuevo->titulo, 100, stdin); nuevo->titulo[strcspn(nuevo->titulo, "\n")] = 0;

    printf("Autor: ");
    fgets(nuevo->autor, 50, stdin); nuevo->autor[strcspn(nuevo->autor, "\n")] = 0;

    printf("ISBN: ");
    fgets(nuevo->isbn, 20, stdin); nuevo->isbn[strcspn(nuevo->isbn, "\n")] = 0;

    printf("Anio: ");
    scanf("%d", &nuevo->anio); getchar();

    printf("Categoria: ");
    fgets(nuevo->categoria, 30, stdin); nuevo->categoria[strcspn(nuevo->categoria, "\n")] = 0;

    nuevo->disponible = 1;  // Nuevo libro disponible

    (*totLibros)++;         // Incrementa total

    printf("\nLibro registrado correctamente.\n");
    return libros;
}

// Mostrar tabla de libros
void mostrarLibros(Libro **libros, int totLibros) {
    printf("\n==================== LISTA DE LIBROS ====================\n\n");

    printf("%-4s | %-32s | %-25s | %-17s | %-6s | %-20s | %-5s\n",
           "ID", "TITULO", "AUTOR", "ISBN", "AÑO", "CATEGORIA", "D");

    printf("---------------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < totLibros; i++) {
        Libro *l = libros[i];

        printf("%-4d | %-32s | %-25s | %-17s | %-6d | %-20s | %-5d\n",
               l->id, l->titulo, l->autor, l->isbn, l->anio, l->categoria, l->disponible);
    }
}
// Buscar libro por título (parcial)
Libro *buscarLibroPorTitulo(Libro **libros, int totLibros, char *titulo) {
    for (int i = 0; i < totLibros; i++) {
        if (strstr(libros[i]->titulo, titulo) != NULL) {   // Coincidencia parcial
            return libros[i];
        }
    }
    return NULL;
}

// Agregar usuario
Usuario **agregarUsuario(Usuario **usuarios, int *totUsuarios) {

    usuarios = (Usuario**)realloc(usuarios, (*totUsuarios + 1) * sizeof(Usuario*));
    usuarios[*totUsuarios] = (Usuario*)malloc(sizeof(Usuario));

    Usuario *u = usuarios[*totUsuarios];

    printf("\n=== REGISTRO DE USUARIO ===\n");
    u->id = generarId(&ultimoIdUsuario);   // ID

    printf("Nombre: ");
    fgets(u->nombre, 50, stdin); u->nombre[strcspn(u->nombre, "\n")] = 0;

    printf("Carrera: ");
    fgets(u->carrera, 50, stdin); u->carrera[strcspn(u->carrera, "\n")] = 0;

    printf("Matricula: ");
    scanf("%d", &u->matricula); getchar();

    u->activo = 1;     // Activo

    (*totUsuarios)++;  // Aumenta total

    printf("Usuario registrado correctamente.\n");
    return usuarios;
}

// Mostrar usuarios
void mostrarUsuarios(Usuario **usuarios, int totUsuarios) {
    printf("\n==================== USUARIOS REGISTRADOS ====================\n\n");

    printf("%-4s | %-25s | %-28s | %-10s | %-6s\n",
           "ID", "NOMBRE", "CARRERA", "MATRICULA", "ACT.");

    printf("---------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < totUsuarios; i++) {
        Usuario *u = usuarios[i];
        printf("%-4d | %-25s | %-28s | %-10d | %-6d\n",
               u->id, u->nombre, u->carrera, u->matricula, u->activo);
    }
}

// Crear préstamo
Prestamo **realizarPrestamo(Prestamo **prestamos, int *totPrestamos,
                            Libro **libros, int totLibros,
                            Usuario **usuarios, int totUsuarios)
{
    int idL, idU;

    printf("\nID del libro: ");
    scanf("%d", &idL);

    printf("ID del usuario: ");
    scanf("%d", &idU);
    getchar();

    Libro *lib = NULL;       // Para encontrar libro
    Usuario *usr = NULL;     // Para encontrar usuario

    for (int i = 0; i < totLibros; i++)
        if (libros[i]->id == idL) lib = libros[i];

    for (int i = 0; i < totUsuarios; i++)
        if (usuarios[i]->id == idU) usr = usuarios[i];

    if (!lib || lib->disponible == 0) {        // Libro no disponible
        printf("Libro no disponible.\n");
        return prestamos;
    }

    if (!usr || usr->activo == 0) {            // Usuario inactivo
        printf("Usuario no activo.\n");
        return prestamos;
    }

    int count = 0;                              // Cuenta préstamos activos
    for (int i = 0; i < *totPrestamos; i++)
        if (prestamos[i]->id_usuario == idU && prestamos[i]->devuelto == 0)
            count++;

    if (count >= 3) {                          // Máximo 3 activos
        printf("Usuario ya tiene 3 préstamos activos.\n");
        return prestamos;
    }

    prestamos = (Prestamo**)realloc(prestamos, (*totPrestamos + 1) * sizeof(Prestamo*));
    prestamos[*totPrestamos] = (Prestamo*)malloc(sizeof(Prestamo));
    Prestamo *p = prestamos[*totPrestamos];

    p->id = generarId(&ultimoIdPrestamo);      // ID préstamo
    p->id_libro = idL;                         // Relación libro
    p->id_usuario = idU;                       // Relación usuario
    p->devuelto = 0;                           // Activo

    time_t t = time(NULL);                     // Fecha actual
    struct tm *ti = localtime(&t);
    sprintf(p->fecha_prestamo, "%02d/%02d/%04d", ti->tm_mday, ti->tm_mon+1, ti->tm_year+1900);

    calcularFechaDevolucion(p->fecha_prestamo, p->fecha_devolucion);  // Fecha límite

    lib->disponible = 0;                       // Marca libro como no disponible

    (*totPrestamos)++;                         // Aumenta total

    printf("Prestamo realizado correctamente.\n");

    return prestamos;
}

// Devolver libro
int devolverLibro(Prestamo **prestamos, int totPrestamos,
                  Libro **libros, int totLibros, int idPrestamo)
{
    Prestamo *p = NULL;

    for (int i = 0; i < totPrestamos; i++)
        if (prestamos[i]->id == idPrestamo)
            p = prestamos[i];

    if (!p) {                                  // No existe préstamo
        printf("Prestamo no encontrado\n");
        return 0;
    }

    p->devuelto = 1;                           // Marcado devuelto

    for (int i = 0; i < totLibros; i++)
        if (libros[i]->id == p->id_libro)
            libros[i]->disponible = 1;         // Libro disponible otra vez

    time_t t = time(NULL);                     // Fecha real de devolución
    struct tm *ti = localtime(&t);

    char fechaReal[20];
    sprintf(fechaReal, "%02d/%02d/%04d", ti->tm_mday, ti->tm_mon+1, ti->tm_year+1900);

    printf("Libro devuelto. Fecha real: %s\n", fechaReal);
    return 1;
}

// Mostrar préstamos no devueltos
void mostrarPrestamosActivos(Prestamo **prestamos, int totPrestamos,
                             Libro **libros, int totLibros,
                             Usuario **usuarios, int totalUsr)
{
    printf("\n==================== PRESTAMOS ACTIVOS ====================\n\n");

    printf("%-6s | %-32s | %-22s | %-12s\n",
           "ID", "LIBRO", "USUARIO", "DEVOLUCION");

    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < totPrestamos; i++) {
        Prestamo *p = prestamos[i];

        if (p->devuelto == 0) {

            Libro *l = NULL;
            Usuario *u = NULL;

            for (int j = 0; j < totLibros; j++)
                if (libros[j]->id == p->id_libro) l = libros[j];

            for (int j = 0; j < totalUsr; j++)
                if (usuarios[j]->id == p->id_usuario) u = usuarios[j];

            printf("%-6d | %-32s | %-22s | %-12s\n",
                   p->id, l->titulo, u->nombre, p->fecha_devolucion);
        }
    }
}
// Cargar datos de prueba
void cargarDatosDePrueba() {

    // Arreglos con datos iniciales
    char *titulos[] = {
        "El lenguaje de programacion C",
        "Introduccion a los algoritmos",
        "Estructuras de datos y algoritmos",
        "Sistemas operativos: conceptos fundamentales",
        "Redes de computadoras",
        "Base de datos: diseno e implementacion"
    };
    char *autores[] = {
        "Brian Kernighan y Dennis Ritchie",
        "Thomas H. Cormen",
        "Alfred V. Aho",
        "Abraham Silberschatz",
        "Andrew S. Tanenbaum",
        "Raghu Ramakrishnan"
    };
    char *isbns[] = {
        "978-0131103627",
        "978-0262033848",
        "978-0201000238",
        "978-1118063330",
        "978-0132126953",
        "978-0072465631"
    };
    int anios[] = {1988,2009,1983,2018,2013,2002};

    char *cat[] = {
        "Programacion","Algoritmos","Estructuras de Datos",
        "Sistemas Operativos","Redes","Bases de Datos"
    };

    // Cargar libros
    for (int i = 0; i < 6; i++) {
        libros = (Libro**)realloc(libros, (totalLibros + 1) * sizeof(Libro*));
        libros[totalLibros] = (Libro*)malloc(sizeof(Libro));
        Libro *l = libros[totalLibros];

        l->id = generarId(&ultimoIdLibro);
        strcpy(l->titulo, titulos[i]);
        strcpy(l->autor, autores[i]);
        strcpy(l->isbn, isbns[i]);
        l->anio = anios[i];
        strcpy(l->categoria, cat[i]);
        l->disponible = 1;

        totalLibros++;
    }

    // Usuarios datos
    char *noms[] = {
        "Ana Garcia Lopez",
        "Carlos Hernandez Martinez",
        "Maria Fernandez Gonzalez",
        "Jose Rodriguez Perez",
        "Laura Martinez Sanchez"
    };
    char *car[] = {
        "Ingenieria en Software",
        "Ciencias de la Computacion",
        "Tecnologias de la Informacion",
        "Ingenieria en Software",
        "Ciencias de la Computacion"
    };
    int mat[] = {2023001,2023002,2023003,2023004,2023005};

    // Cargar usuarios
    for (int i = 0; i < 5; i++) {
        usuarios = (Usuario**)realloc(usuarios, (totalUsuarios + 1) * sizeof(Usuario*));
        usuarios[totalUsuarios] = (Usuario*)malloc(sizeof(Usuario));
        Usuario *u = usuarios[totalUsuarios];

        u->id = generarId(&ultimoIdUsuario);
        strcpy(u->nombre, noms[i]);
        strcpy(u->carrera, car[i]);
        u->matricula = mat[i];
        u->activo = 1;

        totalUsuarios++;
    }

    printf("\nDatos de prueba cargados.\n");
}

// Libera toda la memoria
void liberarMemoria_completa(Libro **libros, int totLibros,
                             Usuario **usuarios, int totalUsr,
                             Prestamo **prestamos, int totPrestamos)
{
    for (int i = 0; i < totLibros; i++) free(libros[i]);        // Libera libros
    for (int i = 0; i < totalUsr; i++) free(usuarios[i]);       // Libera usuarios
    for (int i = 0; i < totPrestamos; i++) free(prestamos[i]);  // Libera préstamos

    free(libros);     
    free(usuarios);
    free(prestamos);
}

// =============================
//       MENU PRINCIPAL
// =============================
int main() {

    cargarDatosDePrueba();   // Carga datos iniciales

    int op;

    do {
        printf("\n=========== MENU ===========\n");
        printf("1. Agregar libro\n");
        printf("2. Mostrar libros\n");
        printf("3. Buscar libro por titulo\n");
        printf("4. Agregar usuario\n");
        printf("5. Mostrar usuarios\n");
        printf("6. Realizar prestamo\n");
        printf("7. Devolver libro\n");
        printf("8. Mostrar prestamos activos\n");
        printf("9. Salir\n");
        printf("Opcion: ");
        scanf("%d", &op); getchar();

        if (op == 1) libros = agregarLibro(libros, &totalLibros);
        else if (op == 2) mostrarLibros(libros, totalLibros);
        else if (op == 3) {
            char busq[100];
            printf("Titulo a buscar: ");
            fgets(busq, 100, stdin); busq[strcspn(busq, "\n")] = 0;

            Libro *l = buscarLibroPorTitulo(libros, totalLibros, busq);
            if (l) printf("Encontrado: %s\n", l->titulo);
            else printf("No encontrado.\n");
        }
        else if (op == 4) usuarios = agregarUsuario(usuarios, &totalUsuarios);
        else if (op == 5) mostrarUsuarios(usuarios, totalUsuarios);
        else if (op == 6)
            prestamos = realizarPrestamo(prestamos, &totalPrestamos,
                                         libros, totalLibros, usuarios, totalUsuarios);
        else if (op == 7) {
            int idp;
            printf("ID del prestamo: ");
            scanf("%d", &idp); getchar();
            devolverLibro(prestamos, totalPrestamos, libros, totalLibros, idp);
        }
        else if (op == 8)
            mostrarPrestamosActivos(prestamos, totalPrestamos,
                                    libros, totalLibros, usuarios, totalUsuarios);

    } while (op != 9);

    liberarMemoria_completa(libros, totalLibros, usuarios, totalUsuarios,
                            prestamos, totalPrestamos);

    return 0;
}