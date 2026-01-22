#include <stdio.h>
#include <math.h>
#include "guardarEnArray.h"
#include "esExito.h"

#define peso_bpm 1.5
#define peso_danceability 1.0
#define peso_valence 1.0
#define peso_energy 1.0
#define peso_acousticness 1.0
#define peso_liveness 1.0
#define peso_cantidad_artistas 2.0
#define peso_key 15.0
#define peso_mode 15.0
#define peso_release_month 40.0

#define K 5
#define N 954
typedef cancion lista[N];

typedef struct vecino {
    float distancia;  
    bool exito;
} vecino;

float calcularDistancia(cancion, cancion);

bool knn(cancion[954], cancion, int, bool);

void escojerDistanciasMenores(vecino[N], vecino[K]);