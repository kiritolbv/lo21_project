#include "utils.h"

#include <stdlib.h>

/**
 * @brief Tire un entier aléatoire entre deux bornes incluses (AleatoireEntier).
 *
 * Le tirage est uniforme et utilise rand().
 *
 * @param min Borne inférieure (incluse).
 * @param max Borne supérieure (incluse).
 *
 * @return Un entier compris entre min et max.
 *
 * @pre min <= max.
 */
int random_int(int min, int max);

/**
 * @brief Tire un réel aléatoire dans un intervalle (AleatoireReel).
 *
 * Le tirage est uniforme et utilise rand(). La borne supérieure n'est jamais
 * atteinte, ce qui garantit qu'un tirage est strictement inférieur à 1 pour
 * l'intervalle [0, 1[.
 *
 * @param min Borne inférieure (incluse).
 * @param max Borne supérieure (exclue).
 *
 * @return Un réel dans [min, max[.
 */
float random_real(float min, float max);

/**
 * @brief Calcule base puissance exposant (Puissance).
 *
 * @param base Base de la puissance.
 * @param exponent Exposant (0 donne 1).
 *
 * @return base^exponent.
 *
 * @pre Le résultat doit tenir dans un int.
 */
int power(int base, unsigned int exponent);

/**
 * @brief Échange le contenu de deux zones mémoire de même taille (Echanger).
 *
 * @param a Adresse de la première valeur.
 * @param b Adresse de la seconde valeur.
 * @param size Taille en octets de chaque valeur.
 *
 * @pre a et b désignent deux objets distincts de size octets.
 * @post Les deux valeurs sont permutées, sans copie des listes qu'elles désignent.
 */
void swap(void *a, void *b, size_t size);

int random_int(int min, int max){
    float span = (float)max - (float)min + 1.0;

    return min + (int)((float)rand() / ((float)RAND_MAX + 1.0) * span);
}

float random_real(float min, float max){
    return min + (float)rand() / ((float)RAND_MAX + 1.0) * (max - min);
}

int power(int base, unsigned int exponent){
    int result = 1;
    unsigned int i;

    for (i = 0; i < exponent; ++i) {
        result = result * base;
    }
    return result;
}

void swap(void *a, void *b, size_t size){
    unsigned char *p = a;
    unsigned char *q = b;
    unsigned char temporary;
    size_t i;

    for (i = 0; i < size; ++i) {
        temporary = p[i];
        p[i] = q[i];
        q[i] = temporary;
    }
}
