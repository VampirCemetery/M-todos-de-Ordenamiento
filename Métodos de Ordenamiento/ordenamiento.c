#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <windows.h>  // Para cambiar codificación y colores en Windows

// ==================== FUNCIÓN AUXILIAR ====================
int* copiarArreglo(int* original, int tamano) {
    int* copia = (int*)malloc(tamano * sizeof(int));
    if (copia == NULL) return NULL;
    for (int i = 0; i < tamano; i++) {
        copia[i] = original[i];
    }
    return copia;
}

int* crearArreglo(int tamano) {
    srand(time(NULL));
    int* nuevoArreglo = (int*)malloc(tamano * sizeof(int));
    if (nuevoArreglo == NULL) return NULL;
    
    for (int i = 0; i < tamano; i++) {
        nuevoArreglo[i] = 1 + rand() % 10000;
    }
    return nuevoArreglo;
}

// ==================== MÉTODO BURBUJA ====================
void burbuja(int arr[], int n) {
    int aux;
    for (int i = 0; i < n - 1; i++) {
        for (int k = 0; k < n - i - 1; k++) {
            if (arr[k] > arr[k + 1]) {
                aux = arr[k];
                arr[k] = arr[k + 1];
                arr[k + 1] = aux;
            }
        }
    }
}

// ==================== MÉTODO QUICKSORT ====================
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

// ==================== MÉTODO SHELLSORT ====================
void shellSort(int arr[], int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

// ==================== MÉTODO RADIX SORT ====================
int getMax(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max)
            max = arr[i];
    }
    return max;
}

void countSort(int arr[], int n, int exp) {
    int* output = (int*)malloc(n * sizeof(int));
    int count[10] = {0};
    
    for (int i = 0; i < n; i++)
        count[(arr[i] / exp) % 10]++;
    
    for (int i = 1; i < 10; i++)
        count[i] += count[i - 1];
    
    for (int i = n - 1; i >= 0; i--) {
        output[count[(arr[i] / exp) % 10] - 1] = arr[i];
        count[(arr[i] / exp) % 10]--;
    }
    
    for (int i = 0; i < n; i++)
        arr[i] = output[i];
    
    free(output);
}

void radixSort(int arr[], int n) {
    int max = getMax(arr, n);
    
    for (int exp = 1; max / exp > 0; exp *= 10)
        countSort(arr, n, exp);
}

// ==================== FUNCIÓN PRINCIPAL ====================
int main() {
    // CONFIGURAR CODIFICACIÓN UTF-8 PARA WINDOWS
    SetConsoleOutputCP(65001);
    
    // CONFIGURAR COLOR ROSITA KAWAII 💕
    system("color 0D");
    
    int tamano;
    
    printf("\n");
    printf("       ₊ ⊹ . ݁ ⟡ ݁ . ⊹ ₊ ݁ . ⊹ ₊ ݁ . ⟡ ݁ . ⊹ ₊ ݁\n");
    printf("            METODOS DE ORDENAMIENTO        \n");
    printf("       ₊ ⊹ . ݁ ⟡ ݁ . ⊹ ₊ ݁ . ⊹ ₊ ݁ . ⟡ ݁ . ⊹ ₊ ݁\n");
    printf("\n");
    
    printf("   Ingrese el tamaño del arreglo: ");
    scanf("%d", &tamano);
    
    // Advertencia si el arreglo es muy pequeño
    if (tamano < 5000) {
        printf("\n   [!] Con arreglos pequeños (<%d) los tiempos pueden\n", 5000);
        printf("       ser tan rapidos que se muestren como 0.000000\n");
        printf("       Se recomienda usar 10,000 elementos o mas.\n");
    }
    
    printf("\n   Generando arreglo de %d elementos...\n", tamano);
    int* arregloOriginal = crearArreglo(tamano);
    
    if (arregloOriginal == NULL) {
        printf("   Error al crear el arreglo\n");
        return 1;
    }
    
    printf("\n");
    printf("         ⟡ RESULTADOS DE EJECUCION ⟡\n");
    printf("\n");
    
    // Variables para almacenar tiempos
    double tiempos[4];
    char* nombres[4] = {"Burbuja", "Quicksort", "ShellSort", "RadixSort"};
    
    // ===== BURBUJA =====
    printf("   Ejecutando Burbuja...   ");
    fflush(stdout);
    int* arr1 = copiarArreglo(arregloOriginal, tamano);
    clock_t inicio = clock();
    burbuja(arr1, tamano);
    clock_t fin = clock();
    tiempos[0] = ((double)(fin - inicio)) / CLOCKS_PER_SEC;
    printf(" Completado!\n");
    free(arr1);
    
    // ===== QUICKSORT =====
    printf("   Ejecutando Quicksort... ");
    fflush(stdout);
    int* arr2 = copiarArreglo(arregloOriginal, tamano);
    inicio = clock();
    quicksort(arr2, 0, tamano - 1);
    fin = clock();
    tiempos[1] = ((double)(fin - inicio)) / CLOCKS_PER_SEC;
    printf(" Completado!\n");
    free(arr2);
    
    // ===== SHELLSORT =====
    printf("   Ejecutando ShellSort... ");
    fflush(stdout);
    int* arr3 = copiarArreglo(arregloOriginal, tamano);
    inicio = clock();
    shellSort(arr3, tamano);
    fin = clock();
    tiempos[2] = ((double)(fin - inicio)) / CLOCKS_PER_SEC;
    printf(" Completado!\n");
    free(arr3);
    
    // ===== RADIX SORT =====
    printf("   Ejecutando RadixSort... ");
    fflush(stdout);
    int* arr4 = copiarArreglo(arregloOriginal, tamano);
    inicio = clock();
    radixSort(arr4, tamano);
    fin = clock();
    tiempos[3] = ((double)(fin - inicio)) / CLOCKS_PER_SEC;
    printf(" Completado!\n");
    free(arr4);
    
    // ===== MOSTRAR TABLA DE RESULTADOS =====
    printf("\n");
    printf("            ⊹ TABLA DE TIEMPOS ⊹\n");
    printf("\n");
    printf("   +-------------------------------+---------------+\n");
    printf("   |           ALGORITMO           | TIEMPO (seg)  |\n");
    printf("   +-------------------------------+---------------+\n");
    
    for (int i = 0; i < 4; i++) {
        printf("   | %-29s |  %10.6f   |\n", nombres[i], tiempos[i]);
    }
    
    printf("   +-------------------------------+---------------+\n");
    
    // ===== ENCONTRAR EL/LOS MÁS RÁPIDO(S) =====
    double menorTiempo = tiempos[0];
    
    // Buscar el menor tiempo
    for (int i = 1; i < 4; i++) {
        if (tiempos[i] < menorTiempo) {
            menorTiempo = tiempos[i];
        }
    }
    
    // Contar cuántos algoritmos tienen el menor tiempo (empates)
    int contadorEmpates = 0;
    int indicesRapidos[4];
    
    for (int i = 0; i < 4; i++) {
        if (tiempos[i] == menorTiempo) {
            indicesRapidos[contadorEmpates] = i;
            contadorEmpates++;
        }
    }
    
    printf("\n");
    printf("         ⟡ RESULTADO FINAL ⟡\n");
    printf("\n");
    
    if (contadorEmpates == 1) {
        // Solo hay un ganador
        printf("    >> El algoritmo más rápido fue: %s\n", nombres[indicesRapidos[0]]);
        printf("    >> Tiempo: %.6f segundos\n", menorTiempo);
    } else {
        // Hay empate
        printf("    [!] EMPATE DETECTADO!\n");
        printf("    Los siguientes algoritmos empataron:\n\n");
        for (int i = 0; i < contadorEmpates; i++) {
            printf("          ⊹ %s\n", nombres[indicesRapidos[i]]);
        }
        printf("\n    >> Tiempo: %.6f segundos\n", menorTiempo);
        
        if (menorTiempo == 0.0) {
            printf("\n    [NOTA] El tiempo es 0.000000 porque el arreglo\n");
            printf("           es muy pequeño. Prueba con 10,000+\n");
        }
    }
    
    printf("\n");
    printf("       ₊ ⊹ . ݁ ⟡ ݁ . ⊹ ₊ ݁ . ⊹ ₊ ݁ . ⟡ ݁ . ⊹ ₊ ݁\n");
    printf("\n");
    
    free(arregloOriginal);
    
    printf("   Presiona Enter para salir...");
    getchar();
    getchar();
    
    return 0;
}