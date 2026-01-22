#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "normalizar.h"
#include "guardarEnArray.h"
#include "calcularK.h"

bool keyCorrecta(char nota[3]);

int main() {
    char respuesta1, respuesta2;
    cancion cancion_prueba;
    bool exito;
    cancion dataset[N];
    float porcentaje;

    do {
        guardarEnArray(dataset);

        printf("Quieres calcular el porcentaje de acierto? (s/n): ");
        scanf(" %c", &respuesta2);

        if (respuesta2 == 's') {
            porcentaje = porcentajeExito(dataset);
            printf("Porcentaje de Acierto: %f\n", porcentaje);
        }

        printf("\n--- INSERTAR DATOS DE LA CANCION ---\n");

        printf("BPM: ");
        scanf("%d", &cancion_prueba.bpm);
        while (cancion_prueba.bpm <= 0) {
            printf("Se ha introducido un dato erroneo, por favor escribelo de nuevo:\n");
            scanf("%d", &cancion_prueba.bpm);
        }

        printf("Danzabilidad (0-100): ");
        scanf("%d", &cancion_prueba.danceability);
        while (cancion_prueba.danceability < 0 || cancion_prueba.danceability > 100) {
            printf("Se ha introducido un dato erroneo, por favor escribelo de nuevo:\n");
            scanf("%d", &cancion_prueba.danceability);
        }

        printf("Valencia (0-100): ");
        scanf("%d", &cancion_prueba.valence);
        while (cancion_prueba.valence < 0 || cancion_prueba.valence > 100) {
            printf("Se ha introducido un dato erroneo, por favor escribelo de nuevo:\n");
            scanf("%d", &cancion_prueba.valence);
        }

        printf("Energia (0-100): ");
        scanf("%d", &cancion_prueba.energy);
        while (cancion_prueba.energy < 0 || cancion_prueba.energy > 100) {
            printf("Se ha introducido un dato erroneo, por favor escribelo de nuevo:\n");
            scanf("%d", &cancion_prueba.energy);
        }

        printf("Acusticidad (0-100): ");
        scanf("%d", &cancion_prueba.acousticness);
        while (cancion_prueba.acousticness < 0 || cancion_prueba.acousticness > 100) {
            printf("Se ha introducido un dato erroneo, por favor escribelo de nuevo:\n");
            scanf("%d", &cancion_prueba.acousticness);
        }

        printf("Vividez (0-100): ");
        scanf("%d", &cancion_prueba.liveness);
        while (cancion_prueba.liveness < 0 || cancion_prueba.liveness > 100) {
            printf("Se ha introducido un dato erroneo, por favor escribelo de nuevo:\n");
            scanf("%d", &cancion_prueba.liveness);
        }

        printf("Cantidad de artistas: ");
        scanf("%d", &cancion_prueba.cantidad_artistas);
        while (cancion_prueba.cantidad_artistas <= 0) {
            printf("Se ha introducido un dato erroneo, por favor escribelo de nuevo:\n");
            scanf("%d", &cancion_prueba.cantidad_artistas);
        }

        printf("Mes de lanzamiento (1-12): ");
        scanf("%d", &cancion_prueba.release_month);
        while (cancion_prueba.release_month < 1 || cancion_prueba.release_month > 12) {
            printf("Se ha introducido un dato erroneo, por favor escribelo de nuevo:\n");
            scanf("%d", &cancion_prueba.release_month);
        }

        cancion_prueba.key = malloc(4 * sizeof(char));
        printf("Clave (A..G#): ");
        scanf("%s", cancion_prueba.key);
        bool esCorrecta = keyCorrecta(cancion_prueba.key);
        while (!esCorrecta) {
            printf("Se ha introducido un dato erroneo, por favor escribelo de nuevo:\n");
            scanf("%s", cancion_prueba.key);
            esCorrecta = keyCorrecta(cancion_prueba.key);
        }

        cancion_prueba.mode = malloc(10 * sizeof(char));
        printf("Modo (Major/Minor): ");
        scanf("%s", cancion_prueba.mode);
        while (strcmp(cancion_prueba.mode, "Major") != 0 && strcmp(cancion_prueba.mode, "Minor") != 0) {
            printf("Se ha introducido un dato erroneo, por favor escribelo de nuevo:\n");
            scanf("%s", cancion_prueba.mode);
        }

        exito = knn(dataset, cancion_prueba, 0, true);

        printf("\n--- RESULTADO ---\n");
        if (exito) {
            printf("La cancion sera exitosa.\n");
        } else {
            printf("La cancion NO sera exitosa.\n");
        }

        printf("\nQuieres repetir la ejecucion? (s/n): ");
        scanf(" %c", &respuesta1);

        free(cancion_prueba.key);
        free(cancion_prueba.mode);

    } while (respuesta1 == 's');

    return 0;
}

bool keyCorrecta(char nota[3]) {
    char* keys[] = {"A", "B", "C", "D", "E", "F", "G", "Ab", "Bb", "Cb", "Db", "Eb", "Fb", "Gb", "A#", "B#", "C#", "D#", "E#", "F#", "G#"};
    for (int i = 0; i < 21; i++) {
        if (strcmp(nota, keys[i]) == 0) {
            return true;
        }
    }
    return false;
}
