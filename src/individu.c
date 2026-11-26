#include "individu.h"

#include "individual_utils.h"
#include "utils.h"

/**
 * @brief Initialise un individu avec des bits aléatoires, version itérative
 *        (InitialiserIndividuIteratif).
 *
 * Tire length bits équiprobables et les ajoute chacun en tête de la liste.
 *
 * @param length Nombre de bits de l'individu.
 *
 * @return Un individu de length bits aléatoires.
 *
 * @pre length <= 64.
 * @note Les maillons doivent être libérés avec individual_destroy().
 */
Individual individual_init_iterative(size_t length);

/**
 * @brief Initialise un individu avec des bits aléatoires, version récursive
 *        (InitialiserIndividuRecursif).
 *
 * Le cas de base (length = 0) renvoie un individu vide. Sinon un bit est tiré,
 * le reste de l'individu est construit par appel récursif, puis le bit est
 * ajouté en tête.
 *
 * @param length Nombre de bits de l'individu.
 *
 * @return Un individu de length bits aléatoires.
 *
 * @pre length <= 64.
 * @note La profondeur de récursion est égale à length.
 */
Individual individual_init_recursive(size_t length);

/**
 * @brief Décode un individu en entier (DecoderIndividu).
 *
 * Le maillon de rang i (la tête a le rang 0) vaut bit * 2^i.
 *
 * @param individual Individu à décoder.
 *
 * @return La valeur entière représentée par la liste de bits.
 *
 * @pre La longueur de l'individu est inférieure ou égale à 63.
 */
int individual_decode(Individual individual);

/**
 * @brief Croise deux individus (CroiserIndividus).
 *
 * Les deux listes sont parcourues ensemble. À chaque position, un réel est
 * tiré dans [0, 1[ ; si ce tirage est strictement inférieur à p_cross, les
 * deux bits sont échangés.
 *
 * @param individual1 Premier individu, modifié.
 * @param individual2 Second individu, modifié.
 * @param p_cross Probabilité d'échange à chaque position, comprise entre 0 et 1.
 *
 * @pre Les deux individus ont la même longueur.
 * @post Seules les valeurs des bits changent ; les listes gardent leur forme.
 */
void individual_crossover(Individual individual1, Individual individual2, float p_cross);

/**
 * @brief Calcule la qualité d'un individu (CalculerQualite).
 *
 * L'individu est décodé en x, mis à l'échelle par
 * X = (x / 2^longIndiv) * (B - A) + A, puis la fonction de qualité est
 * appliquée à X.
 *
 * @param individual Individu à évaluer.
 * @param config Fonction de qualité f, bornes A et B et longueur longIndiv.
 *
 * @return La qualité f(X).
 *
 * @pre La longueur de l'individu est égale à config->length.
 */
float compute_quality(Individual individual, const QualityConfig *config);

Individual individual_init_iterative(size_t length){
    Individual individual = individual_create();

    while (length > 0) {
        Bit bit = (Bit)random_int(0, 1);

        individual = individual_push_front(individual, bit);
        length = length - 1;
    }
    return individual;
}

Individual individual_init_recursive(size_t length){
    if (length == 0) {
        return individual_create();
    } else {
        Bit bit = (Bit)random_int(0, 1);
        Individual individual = individual_init_recursive(length - 1);

        return individual_push_front(individual, bit);
    }
}

int individual_decode(Individual individual){
    int value = 0;
    unsigned int i = 0;
    BitCell *p = individual_head(individual);

    while (p != NULL) {
        value = value + bit_cell_value(p) * power(2, i);
        p = bit_cell_next(p);
        i = i + 1;
    }
    return value;
}

void individual_crossover(Individual individual1, Individual individual2, float p_cross){
    BitCell *p = individual_head(individual1);
    BitCell *q = individual_head(individual2);

    while (p != NULL) {
        float draw = random_real(0, 1);

        if (draw < p_cross) {
            swap(&p->value, &q->value, sizeof(Bit));
        }
        p = bit_cell_next(p);
        q = bit_cell_next(q);
    }
}

float compute_quality(Individual individual, const QualityConfig *config){
    int x = individual_decode(individual);
    float scaled_value = ((float)x / (float)power(2, (unsigned int)config->length)) *
                         (config->b - config->a) + config->a;

    return config->function(scaled_value);
}
