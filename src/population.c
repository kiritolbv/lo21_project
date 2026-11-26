#include "population.h"

#include "individu.h"
#include "individual_utils.h"
#include "population_utils.h"
#include "utils.h"

/**
 * @brief Initialise une population aléatoire (InitialiserPopulation).
 *
 * Crée size individus avec la version itérative de l'initialisation et les
 * ajoute en tête de la population.
 *
 * @param size Nombre d'individus.
 * @param length Longueur de chaque individu.
 *
 * @return Une population de size individus aléatoires.
 *
 * @note La population doit être libérée avec population_destroy().
 */
Population population_init_random(size_t size, size_t length);

/**
 * @brief Partitionne une portion de liste autour de son dernier maillon
 *        (Partitionner).
 *
 * Le pivot est le dernier maillon de la portion. Chaque individu dont la
 * qualité est supérieure ou égale à celle du pivot est échangé avec celui du
 * maillon i, puis i avance. À la fin, le pivot est échangé avec le maillon i :
 * il est alors à sa place définitive.
 *
 * @param i Maillon où placer le prochain individu de qualité >= pivot.
 * @param j Maillon examiné. Le premier appel passe le même maillon que i.
 * @param pivot Dernier maillon de la portion.
 * @param previous_i Maillon qui précède i, ou NULL si i est la tête de la liste.
 * @param config Fonction de qualité, bornes A et B et longueur des individus.
 *
 * @return Le maillon qui précède la position finale du pivot, ou NULL si le
 *         pivot arrive en tête de la liste.
 *
 * @post Seuls les individus sont échangés ; les liens entre maillons ne changent pas.
 */
PopulationCell *quicksort_partition(PopulationCell *i, PopulationCell *j,
                                    PopulationCell *pivot,
                                    PopulationCell *previous_i,
                                    const QualityConfig *config);

/**
 * @brief Trie une portion de population par qualité décroissante (Quicksort).
 *
 * La portion est partitionnée autour du pivot, puis la partie qui précède le
 * pivot et celle qui le suit sont triées par appels récursifs.
 *
 * @param begin Premier maillon de la portion.
 * @param end Dernier maillon de la portion.
 * @param previous_begin Maillon qui précède begin, ou NULL si begin est la tête
 *        de la liste.
 * @param config Fonction de qualité, bornes A et B et longueur des individus.
 *
 * @post La portion est triée en place, en échangeant les individus des maillons.
 * @note Pour trier toute une population : quicksort(tête, queue, NULL, config).
 */
void quicksort(PopulationCell *begin, PopulationCell *end, PopulationCell *previous_begin, const QualityConfig *config);

/**
 * @brief Sélectionne les meilleurs individus par troncature et duplication
 *        (SelectionnerMeilleursIndividu).
 *
 * Les t_select premiers individus sont conservés. Chaque individu suivant est
 * remplacé par une copie des individus conservés, pris dans l'ordre et en
 * recommençant au début quand ils sont épuisés.
 *
 * @param population Population triée par qualité décroissante, modifiée en place.
 * @param t_select Nombre d'individus à conserver.
 *
 * @return La population modifiée, de même taille qu'au départ.
 *
 * @pre 1 <= t_select <= population.size.
 * @note Les individus remplacés et la population temporaire sont libérés.
 */
Population population_select_best(Population population, size_t t_select);

/**
 * @brief Croise une population (CroiserPopulation).
 *
 * Deux copies d'individus de p1 sont tirées au hasard, croisées entre elles,
 * puis ajoutées en fin de la nouvelle population. Si la taille demandée est
 * impaire, le second enfant du dernier couple est détruit.
 *
 * @param p1 Population source, non modifiée.
 * @param population_size Nombre d'individus de la nouvelle population.
 * @param p_cross Probabilité de croisement, comprise entre 0 et 1.
 *
 * @return Une nouvelle population de population_size individus.
 *
 * @pre p1 n'est pas vide.
 * @note La nouvelle population ne partage aucun maillon avec p1.
 */
Population population_crossover(Population p1, size_t population_size, float p_cross);

Population population_init_random(size_t size, size_t length){
    Population population = population_create();

    while (size > 0) {
        Individual individual = individual_init_iterative(length);

        population = population_push_front(population, individual);
        size = size - 1;
    }
    return population;
}

PopulationCell *quicksort_partition(PopulationCell *i, PopulationCell *j,
                                    PopulationCell *pivot,
                                    PopulationCell *previous_i,
                                    const QualityConfig *config)
{
    while (j != pivot) {
        if (compute_quality(population_cell_individual(j), config) >=
            compute_quality(population_cell_individual(pivot), config)) {
            swap(&i->individual, &j->individual, sizeof(Individual));
            previous_i = i;
            i = population_cell_next(i);
        }
        j = population_cell_next(j);
    }
    swap(&i->individual, &pivot->individual, sizeof(Individual));
    return previous_i;
}

void quicksort(PopulationCell *begin, PopulationCell *end, PopulationCell *previous_begin, const QualityConfig *config){
    PopulationCell *previous_pivot;
    PopulationCell *pivot;

    if (begin == NULL || begin == end) {
        return;
    } else {
        previous_pivot = quicksort_partition(begin, begin, end, previous_begin, config);

        if (previous_pivot == NULL) {
            pivot = begin;
        } else {
            pivot = population_cell_next(previous_pivot);
        }

        if (begin != pivot) {
            quicksort(begin, previous_pivot, previous_begin, config);
        }

        if (pivot != end) {
            quicksort(population_cell_next(pivot), end, pivot, config);
        }
    }
}

Population population_select_best(Population population, size_t t_select){
    Population best = population_create();
    PopulationCell *p = population_head(population);
    PopulationCell *q;
    size_t i;

    for (i = 1; i <= t_select; ++i) {
        best = population_push_back(best, individual_copy(population_cell_individual(p)));
        p = population_cell_next(p);
    }

    q = population_head(best);

    while (p != NULL) {
        if (q == NULL) {
            q = population_head(best);
        }

        individual_destroy(p->individual);
        p->individual = individual_copy(population_cell_individual(q));
        p = population_cell_next(p);
        q = population_cell_next(q);
    }

    population_destroy(best);
    return population;
}

Population population_crossover(Population p1, size_t population_size, float p_cross){
    Population p2 = population_create();
    size_t i = 0;

    while (i < population_size) {
        Individual child1 = population_random_individual(p1);
        Individual child2 = population_random_individual(p1);

        individual_crossover(child1, child2, p_cross);

        p2 = population_push_back(p2, child1);
        i = i + 1;

        if (i < population_size) {
            p2 = population_push_back(p2, child2);
            i = i + 1;
        } else {
            individual_destroy(child2);
        }
    }
    return p2;
}
