#include "individual_utils.h"

#include <math.h>
#include <stdlib.h>

/**
 * @brief Crée un individu vide (CreerIndividu).
 *
 * @return Un individu sans maillon, de longueur 0.
 */
Individual individual_create(void);

/**
 * @brief Renvoie le premier maillon d'un individu (tete).
 *
 * @param individual Individu à consulter.
 *
 * @return Le premier maillon, ou NULL si l'individu est vide.
 */
BitCell *individual_head(Individual individual);

/**
 * @brief Renvoie le dernier maillon d'un individu (queue).
 *
 * La liste étant simplement chaînée, elle est parcourue depuis la tête.
 *
 * @param individual Individu à consulter.
 *
 * @return Le dernier maillon, ou NULL si l'individu est vide.
 */
BitCell *individual_tail(Individual individual);

/**
 * @brief Renvoie le maillon suivant (suivant).
 *
 * @param cell Maillon courant.
 *
 * @return Le maillon suivant, ou NULL si cell est le dernier.
 *
 * @pre cell n'est pas NULL.
 */
BitCell *bit_cell_next(BitCell *cell);

/**
 * @brief Renvoie le bit contenu dans un maillon (bit).
 *
 * @param cell Maillon à lire.
 *
 * @return Le bit stocké (0 ou 1).
 *
 * @pre cell n'est pas NULL.
 */
Bit bit_cell_value(BitCell *cell);

/**
 * @brief Ajoute un bit en tête d'un individu (AjouterTete).
 *
 * @param individual Individu de départ, passé par valeur.
 * @param bit Bit à ajouter (0 ou 1).
 *
 * @return L'individu modifié : nouvelle tête et longueur augmentée de 1.
 *
 * @note Alloue un maillon avec malloc.
 */
Individual individual_push_front(Individual individual, Bit bit);

/**
 * @brief Ajoute un bit en fin d'individu (AjouterQueue).
 *
 * @param individual Individu de départ, passé par valeur.
 * @param bit Bit à ajouter (0 ou 1).
 *
 * @return L'individu modifié, de longueur augmentée de 1.
 *
 * @note Alloue un maillon avec malloc.
 */
Individual individual_push_back(Individual individual, Bit bit);

/**
 * @brief Copie un individu maillon par maillon (CopierIndividu).
 *
 * @param individual Individu à copier.
 *
 * @return Une copie indépendante : aucun maillon n'est partagé avec l'original.
 *
 * @note La copie doit être libérée avec individual_destroy().
 */
Individual individual_copy(Individual individual);

/**
 * @brief Libère tous les maillons d'un individu.
 *
 * @param individual Individu à libérer.
 *
 * @post Les maillons sont libérés ; l'individu ne doit plus être utilisé.
 */
void individual_destroy(Individual individual);

/**
 * @brief Affiche un individu (Afficher).
 *
 * Écrit les bits sous forme de caractères '0' et '1', le bit de poids fort
 * (dernier maillon) en premier.
 *
 * @param individual Individu à afficher.
 * @param stream Flux de sortie.
 *
 * @pre individual.length est égal au nombre de maillons et vaut au plus 64.
 */
void individual_print(Individual individual, FILE *stream);

/**
 * @brief Fonction de qualité f1(X) = -X^2.
 *
 * @param scaled_value Valeur X mise à l'échelle.
 *
 * @return -X * X.
 */
float quality_f1(float scaled_value);

/**
 * @brief Fonction de qualité f2(X) = -ln(X).
 *
 * @param scaled_value Valeur X mise à l'échelle.
 *
 * @return -ln(X).
 *
 * @pre scaled_value > 0.
 */
float quality_f2(float scaled_value);

Individual individual_create(void){
    Individual individual = {NULL, 0};

    return individual;
}

BitCell *individual_head(Individual individual){
    return individual.head;
}

BitCell *individual_tail(Individual individual){
    BitCell *p = individual.head;

    while (p != NULL && p->next != NULL) {
        p = p->next;
    }
    return p;
}

BitCell *bit_cell_next(BitCell *cell){
    return cell->next;
}

Bit bit_cell_value(BitCell *cell){
    return cell->value;
}

Individual individual_push_front(Individual individual, Bit bit){
    BitCell *cell = malloc(sizeof(*cell));

    cell->value = bit;
    cell->next = individual.head;
    individual.head = cell;
    individual.length++;
    return individual;
}

Individual individual_push_back(Individual individual, Bit bit){
    BitCell *cell = malloc(sizeof(*cell));
    BitCell *last = individual_tail(individual);

    cell->value = bit;
    cell->next = NULL;
    if (last == NULL) {
        individual.head = cell;
    } else {
        last->next = cell;
    }
    individual.length++;
    return individual;
}

Individual individual_copy(Individual individual){
    Individual copy = individual_create();
    BitCell *p = individual_head(individual);

    while (p != NULL) {
        copy = individual_push_back(copy, bit_cell_value(p));
        p = bit_cell_next(p);
    }
    return copy;
}

void individual_destroy(Individual individual){
    BitCell *p = individual.head;

    while (p != NULL) {
        BitCell *next = p->next;

        free(p);
        p = next;
    }
}

void individual_print(Individual individual, FILE *stream){
    char text[65];
    BitCell *p = individual.head;
    size_t i = individual.length;

    text[i] = '\0';
    while (p != NULL) {
        i--;
        text[i] = p->value ? '1' : '0';
        p = p->next;
    }
    fputs(text, stream);
}

float quality_f1(float scaled_value){
    return -(scaled_value * scaled_value);
}

float quality_f2(float scaled_value){
    return -log(scaled_value);
}
