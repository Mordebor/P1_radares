/*
PR�CTICA 1 - EDA Ing.Matem�tica curso 23/24

Comentarios para el profesor:

    - Hemos hecho que cree dos ficheos .txt, en el primero te muestra la informaci�n de forma extensa y en el segundo te muestra
    la informaci�n de una forma mas resumida.
    - Hemos a�adido funciones extras a las que aparecen en la plantilla para mejorar el funcionamineto del programa.
*/

//////////////////////////////////////////////////////////////////
/////////////////////////MEMORIA DIN�MICA/////////////////////////
//////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

//para poner las tildes en los printf
#include <locale.h>

//para sacar la fecha actual
#include <time.h>

#define N 8

//5 y 8 m�nimo para que funcionen los .txt dados por el profesor
#define MAX_RADARES 5
#define MAX_MULTAS 8

//contador de segundos para el sleep
#define segundos 1

//vueltas de los bucles for en printf de procesando informaci�n y creando archivos
#define vueltas 1

// constantes de c�digos de error
enum
{
    EXITO,
    ERROR_APERTURA_ARCHIVO,
    ERROR_ASIGNACION_MEMORIA,
    ERROR_LIMITE,
    ERROR_FECHA_INVALIDA
};

//////////////////////DECLARACI�N DE ESTRUCTURAS//////////////////////
typedef struct
{
    int dia;
    int mes;
    int anio;

} T_FECHA;

typedef struct
{
    T_FECHA fecha;

    int id_radar;

    char matricula[N];

    int velocidad;

    float multa;

} T_MULTA;

typedef struct
{
    int id_radar;
    int velocidad_limite;
    int umbral20;
    int umbral40;
    int umbral_resto;

} T_RADAR;

//para que almacene el valor de las multas para cada veh�culo
typedef struct
{
    char matricula[N];

    float total_multas;

} T_RESUMEN_MATRICULA;


//////////////////////DECLARACI�N DE FUNCIONES//////////////////////

void cargaRadaresManual(T_RADAR *radares, int num_radares);
void cargaMultasManual(T_MULTA *multas, int num_multas, T_RADAR *radares, int num_radares);

double CalculaMultas(T_MULTA *multas, int num_multas, T_RADAR *radares, int num_radares);

void CalculaNumRadares(FILE *pf_radares, int *num_radares);
void CalculaNumMultas(FILE *pf_multas, int *num_multas);

void CargaRadaresFichero(FILE *pf_radares, T_RADAR *radares, int num_radares);
void CargaMultasFichero(FILE *pf_multas, T_MULTA *multas, int num_multas);

void RellenarUnRadar(T_RADAR *p_radar, T_RADAR *radares, int num_radares);
void RellenarUnaMulta(T_MULTA *p_multa);

int BuscarRadar(int identificador_radar, T_RADAR *pradares, int num_radares);

int esFechaValida(int dia, int mes, int anio);
int esBisiesto(int anio);

int comprobarRadarRepetido(T_RADAR *radares, int num_radares, int id_radar);

int verificarVelocidad(int velocidad);
int ingresarVelocidad();

void CalculaResumenMatriculas(T_MULTA *multas, int num_multas, T_RADAR *radares, int num_radares, T_RESUMEN_MATRICULA *resumen_matriculas);

void BuscarMultasPorMatricula(T_MULTA *multas, int num_multas);


//////////////////////INICIO C�DIGO//////////////////////

int main(void)
{
    setlocale(LC_ALL, "spanish");

    T_RADAR *radares;
    T_MULTA *multas;
    T_RESUMEN_MATRICULA *resumen_matriculas;

    int num_radares;
    int num_multas;

    float total_multas;

    FILE *pf_radares;
    FILE *pf_multas;

    FILE *pmultas;
    FILE *pradares;

    int tipo_carga;

    printf("Elija tipo de carga:\n   - Para carga manual pulse 0.\n   - Para carga autom�tica pulse otro n�mero.\n");
    scanf("%d", &tipo_carga);

    //carga manual
    if (tipo_carga == 0)
    {
        printf("\nIngrese el n�mero de radares:\t");
        scanf("%i", &num_radares);

        //comprueba num_radares tome valor v�lido
        if (num_radares < 0 || num_radares > MAX_RADARES)
        {
            printf("N�mero de radares fuera de l�mites. Pruebe a ampliar el m�ximo de radares permitidos.\n");

            return ERROR_LIMITE;
        }

        radares = (T_RADAR *)malloc(num_radares * sizeof(T_RADAR));
        //falla la asignaci�n de memoria
        if (radares == NULL)
        {
            printf("Error al asignar memoria a los radares.\n");

            return ERROR_ASIGNACION_MEMORIA;
        }

        cargaRadaresManual(radares, num_radares);

        printf("\nIngrese el n�mero de multas:\t");
        scanf("%i", &num_multas);

        //comprueba num_multas tome valor v�lido
        if (num_multas < 0 || num_multas > MAX_MULTAS)
        {
            printf("N�mero de multas fuera de l�mites. Pruebe a ampliar el m�ximo de multas permitidas.\n");

            return ERROR_LIMITE;
        }

        multas = (T_MULTA *)malloc(num_multas * sizeof(T_MULTA));
        //falla la asignaci�n de memoria
        if (multas == NULL)
        {
            printf("Error al asignar memoria a las multas.\n");

            free(radares);
            return ERROR_ASIGNACION_MEMORIA;
        }

        cargaMultasManual(multas, num_multas, radares, num_radares);

        resumen_matriculas = (T_RESUMEN_MATRICULA *)malloc(num_multas * sizeof(T_RESUMEN_MATRICULA));
        //falla la asignaci�n de memoria
        if (resumen_matriculas == NULL)
        {
            printf("Error al asignar memoria al resumen de multas por matr�cula.\n");

            return ERROR_ASIGNACION_MEMORIA;
        }
    }
    //carga autom�tica
    else
    {
        //abre los archivos de radares y multas para lectura
        pf_radares = fopen("radares.txt", "r");
        pf_multas = fopen("multas.txt", "r");

        //comprueba que se abran los archivos
        if (pf_radares == NULL || pf_multas == NULL)
        {
            printf("Error al abrir los archivos de radares o de multas.\n");

            return ERROR_APERTURA_ARCHIVO;
        }

        //calcula el n�mero de radares y multas en los archivos
        CalculaNumRadares(pf_radares, &num_radares);
        CalculaNumMultas(pf_multas, &num_multas);

        //comprueba que num_radares y num_multas tomen valores v�lidos
        if (num_radares < 0 || num_radares > MAX_RADARES || num_multas < 0 || num_multas > MAX_MULTAS)
        {
            printf("N�mero de radares o multas fuera de l�mites. Pruebe a ampliar el m�ximo de radares o multas permitidos.\n");

            return ERROR_LIMITE;
        }

        radares = (T_RADAR *)malloc(num_radares * sizeof(T_RADAR));
        //falla la asignaci�n de memoria
        if (radares == NULL)
        {
            printf("Error al asignar memoria a los radares.\n");

            return ERROR_ASIGNACION_MEMORIA;
        }

        multas = (T_MULTA *)malloc(num_multas * sizeof(T_MULTA));
        //falla la asignaci�n de memoria
        if (multas == NULL)
        {
            printf("Error al asignar memoria a las multas.\n");

            return ERROR_ASIGNACION_MEMORIA;
        }

        resumen_matriculas = (T_RESUMEN_MATRICULA *)malloc(num_multas * sizeof(T_RESUMEN_MATRICULA));
        //falla la asignaci�n de memoria
        if (resumen_matriculas == NULL)
        {
            printf("Error al asignar memoria al resumen de multas por matr�cula.\n");

            return ERROR_ASIGNACION_MEMORIA;
        }

        //vuelve al inicio de los archivos
        rewind(pf_multas);
        rewind(pf_radares);

        CargaRadaresFichero(pf_radares, radares, num_radares);
        CargaMultasFichero(pf_multas, multas, num_multas);

        //cierra los archivos despu�s de cargar los datos
        fclose(pf_radares);
        fclose(pf_multas);
    }

    total_multas = CalculaMultas(multas, num_multas, radares, num_radares);

    system("cls"); //borra la consola

    //muestra "Procesando informaci�n" con puntos suspensivos variantes
    for (int puntos = 0; puntos < vueltas; puntos ++)
    {
        printf ("Procesando informaci�n");
        sleep  (segundos);
        system ("cls");

        printf ("Procesando informaci�n.");
        sleep  (segundos);
        system ("cls");

        printf ("Procesando informaci�n..");
        sleep  (segundos);
        system ("cls");

        printf ("Procesando informaci�n...");
        sleep  (segundos);
        system ("cls");

    }

    int opcion;

    do
    {
        printf("\nElija una opci�n:\n\t1 - Buscar multas por matr�cula.\n\t2 - Crear archivos.\n");
        scanf("%i", &opcion);

        switch (opcion)
        {
            case 1:

                BuscarMultasPorMatricula(multas, num_multas);
                break;

            case 2:

                //muestra "Creando archivos" con puntos suspensivos variantes
                for (int puntos = 0; puntos < vueltas; puntos ++)
                {
                    system ("cls");
                    printf ("Creando archivos");
                    sleep  (segundos);

                    system ("cls");
                    printf ("Creando archivos.");
                    sleep  (segundos);

                    system ("cls");
                    printf ("Creando archivos..");
                    sleep  (segundos);

                    system ("cls");
                    printf ("Creando archivos...");
                    sleep  (segundos);

                }

                system ("cls");

                //////////////////////ARCHIVO RESUMIDO//////////////////////

                FILE *informe_resumido;
                informe_resumido = fopen("informe_resumido.txt", "w");

                fprintf(informe_resumido, "Resumen de multas por matr�cula:\n");

                CalculaResumenMatriculas(multas, num_multas, radares, num_radares, resumen_matriculas);

                for (int i = 0; i < num_multas; i++)
                {
                    if (strlen(resumen_matriculas[i].matricula) > 0)
                    {
                        fprintf(informe_resumido, "Matr�cula: %s - Total a pagar: %.2f euros\n", resumen_matriculas[i].matricula, resumen_matriculas[i].total_multas);
                    }
                }

                fprintf(informe_resumido, "\nResumen de radares:\n");
                fprintf(informe_resumido, "Id Radar\tVelocidad l�mite\tUmbral 20\tUmbral 40\tUmbral Resto\n");

                for (int i = 0; i < num_radares; i++)
                {
                    fprintf(informe_resumido, "%i\t\t%i\t\t\t%i\t\t%i\t\t%i\n", radares[i].id_radar, radares[i].velocidad_limite, radares[i].umbral20, radares[i].umbral40, radares[i].umbral_resto);
                }

                fprintf(informe_resumido, "\nDinero total a recaudar:\t%.2f euros\n", total_multas);
                fprintf(informe_resumido, "\n�ltima actualizaci�n del informe:\t");

                //obtiene fecha creaci�n del archivo
                time_t t;
                struct tm *tm_info;
                time(&t);
                tm_info = localtime(&t);
                char fecha_actual[20];
                strftime(fecha_actual, 20, "%d/%m/%Y %H:%M:%S", tm_info);

                fprintf(informe_resumido, "%s\n", fecha_actual);

                fclose(informe_resumido);

                printf ("Informacion procesada con �xito.\n");
                printf ("Informes creados con �xito.\n");

                break;

            default:
                printf("Debe crear los archivos para poder continuar.\n");

                break;
        }
    }while (opcion != 2);

    free(radares);
    free(multas);
    free(resumen_matriculas);

    sleep (2);

    printf("\n\n\nPrograma ejecutado con �xito.\n\n\n");

    printf("Consulte el archivo informe_extendido para obtener toda la informacion obtenida o ");
    printf ("consulte el archivo informe_resumido para obtener la informacion de las multas de forma resumida.\n\n\n");

    return 0;
}

//////////////////////FUNCIONES PLANTILLA//////////////////////

//carga el fichero de los radares
void CargaRadaresFichero(FILE *pf_radares, T_RADAR *radares, int num_radares)
{
    for (int i = 0; i < num_radares; i++)
    {
        fscanf(pf_radares, "%i %i %i %i %i", &radares[i].id_radar, &radares[i].velocidad_limite, &radares[i].umbral20, &radares[i].umbral40, &radares[i].umbral_resto);
    }
}

//carga el fichero de las multas
void CargaMultasFichero(FILE *pf_multas, T_MULTA *multas, int num_multas)
{
    for (int i = 0; i < num_multas; i++)
    {
        fscanf(pf_multas, "%i %i %i %i %s %i", &multas[i].fecha.dia, &multas[i].fecha.mes, &multas[i].fecha.anio, &multas[i].id_radar, multas[i].matricula, &multas[i].velocidad);
    }
}

//calcula el n�mero de radares que hay en el archivo
void CalculaNumRadares(FILE *pf_radares, int *num_radares)
{
    int id_radar;
    int velocidad_limite;
    int umbral20;
    int umbral40;
    int umbral_resto;

    for (*num_radares = 0; fscanf(pf_radares, "%i %i %i %i %i", &id_radar, &velocidad_limite, &umbral20, &umbral40, &umbral_resto) != EOF; (*num_radares)++);
}

//calcula el numero de multas que hay en el archivo
void CalculaNumMultas(FILE *pf_multas, int *num_multas)
{
    int dia, mes, anio, id_radar, velocidad;
    char matricula[N];

    //comprueba que se pueda abrir el archivo
    if (pf_multas == NULL)
    {
        perror("Error al abrir el archivo");

        return;
    }

    for (*num_multas = 0; fscanf(pf_multas, "%i %i %i %i %s %i", &dia, &mes, &anio, &id_radar, matricula, &velocidad) != EOF; (*num_multas)++);
}

//calcula valor de las multas gracias al porcentaje
//////////////////////ARCHIVO EXTENDIDO//////////////////////
double CalculaMultas(T_MULTA *pmultas, int num_multas, T_RADAR *pradares, int num_radares)
{
    //crea y abre el archivo donde guardar el informe
    FILE *informe_extendido;
    informe_extendido = fopen("informe_extendido.txt", "w");

    double totalMulta = 0.0;

    for (int i = 0; i < num_multas; i++)
    {
        int id_radar = BuscarRadar(pmultas[i].id_radar, pradares, num_radares);

        if (id_radar != -1)
        {
            //saca el porcentaje
            int velocidad_exceso = ((pmultas[i].velocidad - pradares[id_radar].velocidad_limite) * 100) / pradares[id_radar].velocidad_limite;

            if (velocidad_exceso <= 0)
            {
                pmultas[i].multa = 0;
            }
            else if (velocidad_exceso <= 20)
            {
                pmultas[i].multa = pradares[id_radar].umbral20;
            }
            else if (velocidad_exceso <= 40)
            {
                pmultas[i].multa = pradares[id_radar].umbral40;
            }
            else
            {
                pmultas[i].multa = pradares[id_radar].umbral_resto;
            }

            totalMulta = totalMulta + pmultas[i].multa;
        }

        //escribe en el archivo creado
        fprintf(informe_extendido, "El d�a %i/%i/%i el veh�culo con matr�cula %s fue captado a %i km/h por el radar con ID %i y con una velocidad m�xima de %i km/h.\n",
                pmultas[i].fecha.dia, pmultas[i].fecha.mes, pmultas[i].fecha.anio, pmultas[i].matricula, pmultas[i].velocidad,
                pmultas[i].id_radar, pradares[BuscarRadar(pmultas[i].id_radar, pradares, num_radares)].velocidad_limite);
        fprintf (informe_extendido, "Debera abonar una multa de %.2f euros.\n", pmultas[i].multa);
    }

    //escribe en el archivo creado el valor total de las multas
    fprintf (informe_extendido,"\n\nEl valor total de la multas a recaudar es: %.2f euros", totalMulta);

    //obtiene fecha creaci�n del archivo
    time_t t;
    struct tm *tm_info;
    time(&t);
    tm_info = localtime(&t);
    char fecha_actual[20];
    strftime(fecha_actual, 20, "%d/%m/%Y %H:%M:%S", tm_info);
    fprintf(informe_extendido, "\n\nUltima actualizacion del informe:\t");
    fprintf(informe_extendido, "%s\n", fecha_actual);

    //cierra el archivo creado
    fclose(informe_extendido);

    return totalMulta;
}

//comprueba que el radar exista
//asocia radar a su velocidad
int BuscarRadar(int identificador_radar, T_RADAR *pradares, int num_radares)
{
    for (int j = 0; j < num_radares; j++)
    {
        if (pradares[j].id_radar == identificador_radar)
        {
            return j;
        }
    }

    return -1; // si no encuentra el radar
}

//pide informaci�n para los radares
void cargaRadaresManual(T_RADAR *radares, int num_radares)
{
    for (int i = 0; i < num_radares; i++)
    {
        printf("\nIngrese los datos del radar %i:\n", i + 1);
        RellenarUnRadar(&radares[i], radares, i);
    }
}

//pide informaci�n para las multas
void cargaMultasManual(T_MULTA *multas, int num_multas, T_RADAR *radares, int num_radares)
{
    for (int i = 0; i < num_multas; i++)
    {
        printf("Ingrese los datos de la multa %i:\n", i + 1);
        RellenarUnaMulta(&multas[i]);

        int id_radar_existente = 0;
        int radar_index;

        do
        {
            printf("Verificando el radar...\n");
            sleep(1);

            //lee el ID
            int id_radar = multas[i].id_radar;

            //busca el ID
            radar_index = BuscarRadar(id_radar, radares, num_radares);

            //el radar existe
            if (radar_index != -1)
            {
                printf("Radar v�lido.\n");

                id_radar_existente = 1;
            }
            //radar no existe
            else
            {
                printf("Radar no v�lido. Introduzca el ID del radar de nuevo:\t");
                scanf("%i", &id_radar);

                multas[i].id_radar = id_radar;
            }
        } while (!id_radar_existente);

        int velocidad_valida = 0;

        do
        {
            printf("Verificando la velocidad...\n");
            sleep(1);

            if (multas[i].velocidad >= radares[radar_index].velocidad_limite)
            {
                printf("Velocidad v�lida.\n");
                velocidad_valida = 1;
                sleep(2);
            }
            else
            {
                printf("Velocidad inferior a la velocidad l�mite del radar. Introduzca la velocidad de nuevo:\n");
                int nueva_velocidad = ingresarVelocidad();
                if (nueva_velocidad >= radares[radar_index].velocidad_limite)
                {
                    multas[i].velocidad = nueva_velocidad;
                    velocidad_valida = 1; //velocidad v�lida
                }
                else
                {
                    printf("La velocidad sigue siendo inferior al l�mite del radar. Introduzca la velocidad de nuevo.\n");
                }
            }
        } while (!velocidad_valida);
    }
}

//////////////////////FUNCIONES A�ADIDAS//////////////////////

//saca el precio que debe pagar cada matr�cula
void CalculaResumenMatriculas(T_MULTA *multas, int num_multas, T_RADAR *radares, int num_radares, T_RESUMEN_MATRICULA *resumen_matriculas)
{
    for (int i = 0; i < num_multas; i++)
    {
        //busca el radar de la multa actual
        int id_radar = BuscarRadar(multas[i].id_radar, radares, num_radares);

        //encuentra radar v�lido para la multa
        if (id_radar != -1)
        {
            int matricula_existente = 0;

            //comprueba si esta matr�cula ya tiene otra multa
            for (int j = 0; j < i; j++)
            {
                if (strcmp(multas[i].matricula, resumen_matriculas[j].matricula) == 0)
                {
                    matricula_existente = 1;
                    break;
                }
            }

            //para matr�cula nuevas
            if (!matricula_existente)
            {
                float total_multas = 0.0;

                //sumar las multas correspondientes a la matr�cula actual
                for (int j = i; j < num_multas; j++)
                {
                    if (strcmp(multas[j].matricula, multas[i].matricula) == 0)
                    {
                        total_multas = total_multas + multas[j].multa;
                    }
                }

                //almacena la matr�cula y el total de multas
                strcpy(resumen_matriculas[i].matricula, multas[i].matricula);
                resumen_matriculas[i].total_multas = total_multas;
            }
        }
    }
}

//verifica que la velocidad sea v�lida
int verificarVelocidad(int velocidad)
{
    if (velocidad < 0 || velocidad > 500)
    {
        return 0; //velocidad no v�lida
    }
    return 1; //velocidad v�lida
}

//ingresar la velocidad despu�s de validarla
int ingresarVelocidad()
{
    int velocidad;
    int valido = 0;

    do
    {
        printf("Velocidad en km/h:\t");
        scanf("%i", &velocidad);

        valido = verificarVelocidad(velocidad);

        if (!valido)
        {
            printf("Velocidad inv�lida. Debe estar en el rango de 0 a 500 km/h. Introduzca la velocidad de nuevo.\n");
        }
    } while (!valido);

    return velocidad;
}

//comprueba que no haya radares repetidos
int comprobarRadarRepetido(T_RADAR *radares, int num_radares, int id_radar)
{
    for (int i = 0; i < num_radares; i++)
    {
        if (radares[i].id_radar == id_radar)
        {
            return 1; //hay otro radar con este ID
        }
    }
    return 0; //no hay ning�n radar con este ID
}

//pide informaci�n para los radares
void RellenarUnRadar(T_RADAR *p_radar, T_RADAR *radares, int num_radares)
{
    int id_radar;

    do
    {
        printf("ID del radar:\t");
        scanf("%i", &id_radar);

        if (comprobarRadarRepetido(radares, num_radares, id_radar))
        {
            printf("Ya existe un radar con el mismo ID. Introduzca un ID correcto.\n");
        }
        else
        {
            p_radar->id_radar = id_radar;
        }
    } while (comprobarRadarRepetido(radares, num_radares, id_radar));

    printf("Velocidad m�xima (km/h):\t");
    scanf("%i", &p_radar->velocidad_limite);

    int umbral20, umbral40, umbralResto;

    //solicitar los umbrales hasta que est�n de menor a mayor
    do
    {
        printf("Umbral 20%%:\t");
        scanf("%i", &umbral20);

        printf("Umbral 40%%:\t");
        scanf("%i", &umbral40);

        printf("Umbral resto:\t");
        scanf("%i", &umbralResto);

        //verifica que los umbrales vayan de menor a mayor
        if (umbral20 < umbral40 && umbral40 < umbralResto)
        {
            p_radar->umbral20 = umbral20;
            p_radar->umbral40 = umbral40;
            p_radar->umbral_resto = umbralResto;
        }
        else
        {
            printf("Error: Los umbrales deben ir de menor a mayor. Introduzca los valores de nuevo.\n");
        }
    } while (!(umbral20 < umbral40 && umbral40 < umbralResto));
}

//comprueba si el a�o es bisiesto
int esBisiesto(int anio)
{
    if ((anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0))
    {
        return 1; //bisiesto
    }
    else
    {
        return 0; //no bisiesto
    }
}

//comprueba que la fecha introducida sea v�lida
int esFechaValida(int mes, int dia, int anio)
{
    //fecha creaci�n del primer radar
    const int fechaMinimaDia = 2;
    const int fechaMinimaMes = 4;
    const int fechaMinimaAnio = 1935;

    if (anio < fechaMinimaAnio || (anio == fechaMinimaAnio && (mes < fechaMinimaMes || (mes == fechaMinimaMes && dia < fechaMinimaDia))))
    {
        return 0; //fecha anterior a la creaci�n del primer radar
    }

    //obtiene fecha actual
    time_t rawtime;
    struct tm *timeinfo;

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    int diaActual = timeinfo->tm_mday;
    int mesActual = timeinfo->tm_mon + 1; //ajusta el mes (porque enero es el 0)
    int anioActual = timeinfo->tm_year + 1970; //ajusta el a�o (porque se cuenta desde 1970)

    if (anio < anioActual || (anio == anioActual && (mes < mesActual || (mes == mesActual && dia <= diaActual))) &&anio >= 0 && mes >= 1 && mes <= 12)
    {
        //verifica mes y d�a en rango v�lido
        if (mes == 2)
        {
            //comprueba si es febrero para verificar el rango de d�as
            if (dia >= 1 && (esBisiesto(anio) ? dia <= 29 : dia <= 28))
            {
                return 1; //fecha v�lida
            }
        }
        else if ((mes == 4 || mes == 6 || mes == 9 || mes == 11) && dia >= 1 && dia <= 30)
        {
            return 1; //fecha v�lida para meses con 30 d�as
        }
        else if ((mes == 1 || mes == 3 || mes == 5 || mes == 7 || mes == 8 || mes == 10 || mes == 12) && dia >= 1 && dia <= 31)
        {
            return 1; //fecha v�lida para meses con 31 d�as
        }
    }
    return 0; //fecha no v�lida
}

//pide informaci�n para las multas
void RellenarUnaMulta(T_MULTA *p_multa)
{
    int fechaValida = 0;

    while (!fechaValida)
    {
        printf("Fecha (dd mm aaaa):\t");
        scanf("%i %i %i", &p_multa->fecha.dia, &p_multa->fecha.mes, &p_multa->fecha.anio);

        if (esFechaValida(p_multa->fecha.mes, p_multa->fecha.dia, p_multa->fecha.anio))
        {
            fechaValida = 1;
        }
        else
        {
            printf("Fecha no v�lida. Introduzca la fecha de nuevo.\n");
        }
    }

    printf("ID del radar:\t");
    scanf("%i", &p_multa->id_radar);

    printf("Matr�cula del vehiculo:\t");
    scanf("%s", p_multa->matricula);

    printf("Velocidad en km/h:\t");
    scanf("%i", &p_multa->velocidad);

    p_multa->multa = 0.0;
}

void BuscarMultasPorMatricula(T_MULTA *multas, int num_multas)
{
    char matriculaBuscar[N];
    int multasEncontradas = 0;

    printf("Introduce la matr�cula que deseas buscar:\n");
    scanf("%s", matriculaBuscar);

    printf("\nMultas encontradas para la matr�cula %s:\n", matriculaBuscar);

    for (int i = 0; i < num_multas; i++)
    {
        if (strcmp(multas[i].matricula, matriculaBuscar) == 0)
        {
            printf("Fecha: %02i/%02i/%04i | Radar: %i | Matr�cula: %s | Velocidad: %i | Multa: %.2f\n\n", multas[i].fecha.dia, multas[i].fecha.mes, multas[i].fecha.anio, multas[i].id_radar, multas[i].matricula, multas[i].velocidad, multas[i].multa);
            multasEncontradas++;
        }
    }

    if (multasEncontradas == 0)
    {
        printf("No se encontraron multas para la matr�cula %s.\n", matriculaBuscar);
    }
}

