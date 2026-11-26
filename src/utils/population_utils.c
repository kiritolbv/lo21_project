#include "population_utils.h"

#include <stdlib.h>

#include "individual_utils.h"
#include "utils.h"

/**
 * @brief Crée une population vide (CreerPopulation).
 *
 * @return Une population sans maillon, de taille 0.
 */
Population population_create(void);

/**
 * @brief Renvoie le premier maillon d'une population (tete).
 *
 * @param population Population à consulter.
 *
 * @return Le premier maillon, ou NULL si la population est vide.
 */
PopulationCell *population_head(Population population);

/**
 * @brief Renvoie le dernier maillon d'une population (queue).
 *
 * @param population Population à consulter.
 *
 * @return Le dernier maillon, ou NULL si la population est vide.
 */
PopulationCell *population_tail(Population population);

/**
 * @brief Renvoie le maillon suivant (suivant).
 *
 * @param cell Maillon courant.
 *
 * @return Le maillon suivant, ou NULL si cell est le dernier.
 *
 * @pre cell n'est pas NULL.
 */
PopulationCell *population_cell_next(PopulationCell *cell);

/**
 * @brief Renvoie l'individu contenu dans un maillon (individu).
 *
 * @param cell Maillon à lire.
 *
 * @return L'individu du maillon. Ses maillons de bits restent ceux de la
 *         population : il ne s'agit pas d'une copie.
 *
 * @pre cell n'est pas NULL.
 */
Individual population_cell_individual(PopulationCell *cell);

/**
 * @brief Ajoute un individu en tête d'une population (AjouterTete).
 *
 * @param population Population de départ, passée par valeur.
 * @param individual Individu à ajouter : ses maillons appartiennent ensuite
 *        à la population, ils ne sont pas copiés.
 *
 * @return La population modifiée (tête, queue et taille mises à jour).
 *
 * @note Alloue un maillon avec malloc.
 */
Population population_push_front(Population population, Individual individual);

/**
 * @brief Ajoute un individu en fin de population (AjouterQueue).
 *
 * @param population Population de départ, passée par valeur.
 * @param individual Individu à ajouter : ses maillons appartiennent ensuite
 *        à la population, ils ne sont pas copiés.
 *
 * @return La population modifiée (queue et taille mises à jour).
 *
 * @note Alloue un maillon avec malloc.
 */
Population population_push_back(Population population, Individual individual);

/**
 * @brief Renvoie une copie d'un individu tiré au hasard (AleatoireIndividu).
 *
 * Le rang est tiré uniformément, puis la liste est parcourue jusqu'à ce
 * maillon. La population n'est pas modifiée.
 *
 * @param population Population source.
 *
 * @return Une copie indépendante de l'individu choisi.
 *
 * @pre La population n'est pas vide.
 * @note La copie doit être libérée avec individual_destroy().
 */
Individual population_random_individual(Population population);

/**
 * @brief Libère une population et tous ses individus.
 *
 * @param population Population à libérer.
 *
 * @post Les maillons de la population et ceux des individus sont libérés ;
 *       la population ne doit plus être utilisée.
 */
void population_destroy(Population population);

Population population_create(void){
    Population population = {NULL, NULL, 0};

    return population;
}

PopulationCell *population_head(Population population){
    return population.head;
}

PopulationCell *population_tail(Population population){
    return population.tail;
}

PopulationCell *population_cell_next(PopulationCell *cell){
    return cell->next;
}

Individual population_cell_individual(PopulationCell *cell){
    return cell->individual;
}

Population population_push_front(Population population, Individual individual){
    PopulationCell *cell = malloc(sizeof(*cell));

    cell->individual = individual;
    cell->next = population.head;
    population.head = cell;
    if (population.tail == NULL) {
        population.tail = cell;
    }
    population.size++;
    return population;
}

Population population_push_back(Population population, Individual individual){
    PopulationCell *cell = malloc(sizeof(*cell));

    cell->individual = individual;
    cell->next = NULL;
    if (population.tail == NULL) {
        population.head = cell;
    } else {
        population.tail->next = cell;
    }
    population.tail = cell;
    population.size++;
    return population;
}

Individual population_random_individual(Population population){
    int rank = random_int(0, (int)population.size - 1);
    PopulationCell *p = population_head(population);
    int k;

    for (k = 1; k <= rank; ++k) {
        p = population_cell_next(p);
    }
    return individual_copy(population_cell_individual(p));
}

void population_destroy(Population population){
    PopulationCell *p = population.head;

    while (p != NULL) {
        PopulationCell *next = p->next;

        individual_destroy(p->individual);
        free(p);
        p = next;
    }
}
