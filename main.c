#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure représentant un drone
typedef struct {
    int id;
    float x, y, z;
} Drone;

// Calcul de la distance entre deux drones (en 3D)
float distance(Drone *a, Drone *b) {
    return sqrt(
        (a->x - b->x)*(a->x - b->x) +
        (a->y - b->y)*(a->y - b->y) +
        (a->z - b->z)*(a->z - b->z)
    );
}

// Échanger deux drones (utile pour le tri)
void swap(Drone *a, Drone *b) {
    Drone temp = *a;
    *a = *b;
    *b = temp;
}

// Tri des drones selon la coordonnée x (QuickSort avec pointeurs)
void sortByX(Drone *start, Drone *end) {
    // Condition d'arrêt : tableau vide ou un seul élément
    if (start >= end) return;

    Drone *pivot = end;  // on prend le dernier élément comme pivot
    Drone *i = start;

    // Parcours avec pointeurs (pas de [])
    for (Drone *j = start; j < end; j++) {
        if (j->x < pivot->x) {
            swap(i, j);
            i++;
        }
    }

    // Placer le pivot à sa bonne position
    swap(i, pivot);

    // Tri récursif des deux parties
    sortByX(start, i - 1);
    sortByX(i + 1, end);
}

// Cas simple : on teste toutes les distances (pour petits n)
float bruteForce(Drone *start, int n) {
    float min = 1e9; // une grande valeur

    for (Drone *i = start; i < start + n; i++) {
        for (Drone *j = i + 1; j < start + n; j++) {
            float d = distance(i, j);
            if (d < min) {
                min = d;
            }
        }
    }
    return min;
}

// Fonction principale : Divide & Conquer
float closest(Drone *start, int n) {

    // Si peu de drones → méthode simple
    if (n <= 3)
        return bruteForce(start, n);

    // Trouver le milieu
    Drone *mid = start + n/2;

    // Calcul côté gauche et droit
    float dl = closest(start, n/2);
    float dr = closest(mid, n - n/2);

    // Garder la plus petite distance
    float d = (dl < dr) ? dl : dr;

    // Créer une zone centrale (strip)
    Drone *strip = (Drone *)malloc(n * sizeof(Drone));
    Drone *k = strip;

    // On garde seulement les drones proches du milieu
    for (Drone *i = start; i < start + n; i++) {
        if (fabs(i->x - mid->x) < d) {
            *k = *i;
            k++;
        }
    }

    int stripSize = k - strip;

    float minStrip = d;

    // Vérifier les distances dans la zone centrale
    for (Drone *i = strip; i < strip + stripSize; i++) {
        for (Drone *j = i + 1; j < strip + stripSize; j++) {
            float dist = distance(i, j);
            if (dist < minStrip) {
                minStrip = dist;
            }
        }
    }

    free(strip);

    // Retourner la meilleure distance
    return (minStrip < d) ? minStrip : d;
}

int main() {

    int N = 10000;

    // Allocation dynamique (tableau de drones)
    Drone *essaim = (Drone *)malloc(N * sizeof(Drone));

    // Remplissage avec des valeurs aléatoires
    Drone *p = essaim;
    for (int i = 0; i < N; i++) {
        p->id = i;
        p->x = rand() % 1000;
        p->y = rand() % 1000;
        p->z = rand() % 1000;
        p++; // avancer le pointeur
    }

    // Trier les drones selon x
    sortByX(essaim, essaim + N - 1);

    // Calculer la distance minimale
    float result = closest(essaim, N);

    printf("Distance minimale : %f\n", result);

    // Libérer la mémoire
    free(essaim);

    return 0;
}