#ifdef REACTOR_H
#define REACTOR_H
# define SUCCESS 0
# define ERR_NULL_POINTER -1
# define ERR_INVALID_RANGE -2
# define ERR_NO_MEMORY -3
# define  ERR_SENSOR_FAULT -4

#define TEMP_CERO_ABSOLUTO -273
#define TEMP_MINIMA_SEGURA 15 
#define TEMP_MAXIMA_SEGURA 95
typedef struct {
    int id_sensor;
    int *registro_temperaturas; // Arreglo dinámico en el Heap
    int cantidad_lecturas;
    int capacidad_maxima;
} Reactor;

#endif 