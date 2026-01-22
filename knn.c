#include "knn.h"

float calcularDistancia(cancion c1, cancion c2) {
    float distancia = 0.0;

    distancia += peso_key*pow(compararB1(c1.key,c2.key), 2);
    distancia += peso_mode*pow(compararB1(c1.mode,c2.mode), 2);
    distancia += peso_release_month*pow(compararMeses1(c1.release_month, c2.release_month), 2);  
    distancia += peso_bpm*pow(c1.bpm - c2.bpm, 2);  
    distancia += peso_danceability*pow(c1.danceability - c2.danceability, 2);
    distancia += peso_valence*pow(c1.valence - c2.valence, 2); 
    distancia += peso_energy*pow(c1.energy - c2.energy, 2);  
    distancia += peso_acousticness*pow(c1.acousticness - c2.acousticness, 2);
    distancia += peso_liveness*pow(c1.liveness - c2.liveness, 2);
    distancia += peso_cantidad_artistas*pow(c1.cantidad_artistas - c2.cantidad_artistas, 2);
    return sqrt(distancia);
}

void escojerDistanciasMenores(vecino lista_todos_vecinos[N], vecino distancias_mas_cortas[K]) {
    for (int i = 0; i < K; i++) {
        distancias_mas_cortas[i].distancia = INFINITY;
    }
    
    for (int j = 0; j < N; j++) {
        for (int i = 0; i < K; i++) {
            if (lista_todos_vecinos[j].distancia < distancias_mas_cortas[i].distancia) {
                for (int k = K - 1; k > i; k--) {
                    distancias_mas_cortas[k] = distancias_mas_cortas[k - 1];
                }
                distancias_mas_cortas[i] = lista_todos_vecinos[j];
            }
            break;
        }
    }
}

bool knn(cancion lista[954], cancion cancionBuscar, int cancion_prueba, bool definitivo) {
    vecino vecinos_cercanos[K];  
    vecino lista_vecinos[N];  

    for(int i = 0; i < N; i++){
        lista_vecinos[i].distancia = calcularDistancia(cancionBuscar, lista[i]);
        lista_vecinos[i].exito = esExito(lista[i].playlists, lista[i].charts, lista[i].streams);
    }
    
    if(!definitivo){
        lista_vecinos[cancion_prueba].distancia = INFINITY;
    }

    escojerDistanciasMenores(lista_vecinos,vecinos_cercanos);

    int exitoCount = 0;
    for (int i = 0; i < K; i++) {
        if (vecinos_cercanos[i].exito) {
            exitoCount++; 
        }
    }
    return (exitoCount > (K / 2)); 
}