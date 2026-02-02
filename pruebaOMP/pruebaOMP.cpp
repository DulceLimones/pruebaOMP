#include <iostream>

#include <omp.h>

#define N 1000
#define chunk 100
#define mostrar 10

void imprimeArreglo(float* d);

int main()
{
    std::cout << "Suma de arreglos en paralelo!\n";

    float a[N], b[N], c[N];
    int i;

    for (i = 0; i < N; i++) 
    {
        a[i] = i + 10;
        b[i] = (i + 3) * 3.7;
    }

    int pedazos = chunk;

    #pragma omp parallel for \
    shared(a, b, c, pedazos) private(i) \
    schedule(static, pedazos)

    for (i = 0; i < N; i++) 
    {
        c[i] = a[i] + b[i];

        int tid = omp_get_thread_num();
        int nThreads = omp_get_num_threads();

        if (i % pedazos == 0) 
        {
            #pragma omp critical
            std::cout << "Hilo " << tid << " de " << nThreads
                      << " procesa desde el indice " << i << " al " << (i + pedazos - 1) << std::endl;
        }
    }

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo a: " << std::endl;
    imprimeArreglo(a);
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo b: " << std::endl;
    imprimeArreglo(b);
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo c: " << std::endl;
    imprimeArreglo(c);
}

void imprimeArreglo(float* d)
{
    for (int x = 0; x < mostrar; x++) 
    {
        std::cout << d[x] << " - ";
    }
    std::cout << std::endl;
}
