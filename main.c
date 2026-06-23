#include <stdio.h>
#include <stdlib.h>
#define MAX 100

//Alejandro Villaverde Fernández

FILE* abrirfichero ()
{
    FILE *fichero;
    char nombre_del_fichero[MAX];

    do
    {
        printf("Introduce el nombre del fichero: ");
        scanf("%99s", nombre_del_fichero);

        fichero = fopen(nombre_del_fichero, "r");
        if(fichero == NULL)
        {
            printf("Error al querer abrir el archivo. Intentalo otra vez. \n");
        }
    }
    while(fichero == NULL);
    return fichero;
}

void liberar_memoria(int nf)
{
    int **m, f;

    for(f=0; f<nf; f++)
    {
        free(m[f]);
    }

    free(m);
}

int **reserva_vector(int nf, int nc)
{
    int **m, f, c;

    m = malloc(nf*sizeof(int*));

    for(f=0; f<nf; f++)
    {
        m[f]=malloc(nc*sizeof(int));
    }

    return m;
}

void vertablero (int **M, int n)
{
    int i, j;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++ )
        {

            if (M[i][j] < 0)
            {
                printf("  ");

            }
            else
            {
                printf("%d ",M[i][j]);

            }
        }
        printf("\n");
    }
}

int pedirfila (int n)
{
    int fil;

    printf("Introduzca la fila que quiere modificar (entre 1 y 4): ");
    scanf("%i", &fil);

    while(fil<1 || fil>4)
    {
        printf("Error. El numero de filas es incorrecto. \n");
        printf("Introducta el numero de filas entre 1 y 4: ");
        scanf("%i", &fil);
    }
    return fil;
}

int pedircolumna (int n)
{
    int columna;

    printf("Introduzca la columna que quiere modificar (entre 1 y 4): ");
    scanf("%i", &columna);

    while(columna<1 || columna>4)
    {
        printf("Error. El numero de columnas es incorrecto. \n");
        printf("Introducta el numero de columnas entre 1 y 4: ");
        scanf("%i", &columna);
    }
    return columna;
}
int verrepeticionesfilas(int **M, int tamano)
{
    int f, n, c, i, repeticiones;
    int rep=0;

    for(f=0; f< tamano; f++)
    {
        for(n = 1; n <= tamano; n++)
        {
            repeticiones = 0;

            for(c = 0; c < tamano; c++)
            {
                if (n == M[f][c])
                    repeticiones++;

            }
            //     printf("%d %d %d \n", f, n, repeticiones);

            if(repeticiones > 1)
            {
                rep=1;

            }
        }
    }
    return rep;
}

int verrepeticionescolumnas (int **M, int tamano)
{
    int f, n, c, i, repeticiones;
    int rep=0;

    for(c=0; c< tamano; c++)
    {
        for(n = 1; n <= tamano; n++)
        {
            repeticiones = 0; //Contamos cuantas veces aparece los posibles numeros n en la columna;

            for(f = 0; f < tamano; f++)
            {
                if (n == M[f][c])
                    repeticiones++;
            }
            //printf("%d %d %d \n", c, n, repeticiones);

            if(repeticiones > 1)
            {
                rep=1;
            }
        }
    }
    return rep;
}

int verrepeticionestapadas (int **M, int tamano, int fila_negro, int columna_negro)
{
    if(M[fila_negro][columna_negro] <= 0 )
    {
        return 0;
    }
    else
    {
        if(columna_negro>0 && M[fila_negro][columna_negro - 1] < 0)
        {
            return 0;
        }
        else
        {
            if(columna_negro < tamano - 1 && M[fila_negro][columna_negro + 1] < 0)
            {
                return 0;
            }
            else
            {
                if(fila_negro > 0 && M[fila_negro - 1][columna_negro] < 0)
                {
                    return 0;
                }
                else
                {
                    if(fila_negro < tamano - 1 && M[fila_negro + 1][columna_negro] < 0)

                    {
                        return 0;
                    }
                    else
                    {
                        return 1;
                    }
                }
            }
        }
    }
}

void operaciones (int **M, int tamano)
{
    int n, fila, columna, i, j;

    do
    {
        printf("Operaciones: \n");
        printf("1)Poner una casilla en negro. \n");
        printf("2)Eliminar una casilla negra. \n");
        printf("3)Salir del juego \n");
        printf("Introduce un numero del 1 al 3: ");
        scanf("%i", &n);

        while(n<1 || n>3)
        {
            printf("Error. Numero no valido. No cumple con las condiciones. \n");
            printf("Introduce un numero del 1 al 3: ");
            scanf("%i", &n);
        }

        if(n == 1)
        {
            fila=pedirfila(n)-1;
            columna=pedircolumna(n)-1;

            if (M[fila][columna] >= 0)
            {
                if(verrepeticionestapadas(M,tamano, fila, columna) == 0)
                {
                    printf("Error. No se puede tapar porque hay contiguas fichas tapadas. \n");
                    M[fila][columna] =  M[fila][columna];
                }
                else
                {
                    M[fila][columna] =  - M[fila][columna];
                }

            }
            else
            {
                printf("Error. La posicion escogida ya esta tapada \n");
            }
            vertablero(M, tamano);
        }

        if(n == 2)
        {
            fila=pedirfila(n);
            columna=pedircolumna(n);

            if (M[fila][columna] <= 0)
            {
                if(verrepeticionestapadas(M,tamano, fila, columna) == 0)
                {
                    printf("Error. No se puede tapar porque hay contiguas fichas tapadas. \n");
                    M[fila][columna] =  M[fila][columna];
                }
                else
                {
                    M[fila][columna] =  - M[fila][columna];
                }
            }
            else
            {
                printf("Error. La posición escogida ya esta tapada \n");
            }

            vertablero(M, tamano);
        }
        if(n == 3)//Esto te finaliza el juego
        {
            printf("Has escogido cerrar el juego. Cerrando ... \n");
            return 0;
        }
    }
    while(n != 3 && (verrepeticionescolumnas(M, tamano) == 1 || verrepeticionesfilas(M, tamano) == 1));
}

int main()
{
    FILE *dato;

    int **M,tamano, nf, nc;
    int i, j;

    dato = abrirfichero();

    fscanf(dato,"%d", &tamano);

    M = reserva_vector(tamano, tamano);

    for(i=0; i<tamano; i++)
        for(j = 0; j<tamano; j++)
        {
            fscanf(dato, "%d", &M[i][j]);
        }

    fclose(dato);

    //verrepeticionescolumnas(M, tamano);
    vertablero(M,tamano);
    operaciones(M, tamano);
    liberar_memoria(tamano);


    return 0;
}
