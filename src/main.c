#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "individu.h"
#include "individual_utils.h"
#include "population.h"
#include "population_utils.h"
#include "utils.h"

#define CROSSOVER_PROBABILITY 0.5f

/**
 * @brief Programme principal (ProgrammePrincipal).
 *
 * Initialise la population, puis répète nGen fois : croiser, trier, sélectionner.
 * Affiche enfin le meilleur individu. Les paramètres non donnés en option sont
 * tirés au hasard dans les intervalles du sujet.
 *
 * @param argc Nombre d'arguments.
 * @param argv Arguments : --size N (20 à 200), --select R (0,10 à 0,90),
 *        --generations N (20 à 200), --function f1|f2, --seed S, --verbose, --help.
 *
 * @return EXIT_SUCCESS si l'exécution se termine normalement, EXIT_FAILURE si
 *         un argument est invalide.
 *
 * @note La graine du générateur est toujours affichée.
 */
int main(int argc, char *argv[]){
    /* 1. Variables */
    QualityConfig quality = {"f1", quality_f1, -1.0, 1.0, 8};
    Population population;
    Population old;
    Individual best;
    int population_size = 0;
    int generations = 0;
    float selection_rate = 0.0f;
    int t_select;
    long seed = -1;
    int use_f2 = 0;
    int verbose = 0;
    int generation;
    long value;
    int i;

    /* 2. Lecture et vérification des arguments */
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            printf("Usage: %s [options]\n", argv[0]);
            printf("  --size N          population size, 20 <= N <= 200\n");
            printf("  --select R        selection rate, 0.10 <= R <= 0.90\n");
            printf("  --generations N   number of generations, 20 <= N <= 200\n");
            printf("  --function f1|f2  quality function (default: f1)\n");
            printf("  --seed S          random seed (same seed = same results; default: current time)\n");
            printf("  --verbose         print the best quality of every generation\n");
            printf("  --help            show this message\n");
            printf("Parameters that are not given are drawn at random.\n");
            return EXIT_SUCCESS;
        }
        if (strcmp(argv[i], "--verbose") == 0) {
            verbose = 1;
        } 
        else if (i + 1 < argc) {
            value = atol(argv[i + 1]);
            if (strcmp(argv[i], "--size") == 0 && value >= 20 && value <= 200) {
                population_size = value;
            } 
            else if (strcmp(argv[i], "--generations") == 0 && value >= 20 && value <= 200) {
                generations = value;
            } 
            else if (strcmp(argv[i], "--seed") == 0 && value >= 0 && value <= 2147483647) {
                seed = value;
            } 
            else if (strcmp(argv[i], "--function") == 0 && strcmp(argv[i + 1], "f1") == 0) {
                use_f2 = 0;
            } 
            else if (strcmp(argv[i], "--function") == 0 && strcmp(argv[i + 1], "f2") == 0) {
                use_f2 = 1;
            } 
            else if (strcmp(argv[i], "--select") == 0 && atof(argv[i + 1]) >= 0.10 && atof(argv[i + 1]) <= 0.90) {
                selection_rate = atof(argv[i + 1]);
            } 
            else {
                fprintf(stderr, "Invalid option or value: %s %s (see --help)\n", argv[i], argv[i + 1]);
                return EXIT_FAILURE;
            }
        i++;
        } 
        else {
            fprintf(stderr, "Invalid option or missing value: %s (see --help)\n", argv[i]);
            return EXIT_FAILURE;
        }
    }

    /* 3. Paramètres non donnés : tirage aléatoire */
    if (seed < 0) {
        seed = time(NULL);
    }
    srand(seed);

    if (population_size == 0) {
        population_size = random_int(20, 200);
    }

    if (generations == 0) {
        generations = random_int(20, 200);
    }

    if (selection_rate == 0.0) {
        selection_rate = random_real(0.10, 0.90);
    }

    t_select = (int)(selection_rate * population_size + 0.000000001);

    if (use_f2) {
        quality.name = "f2";
        quality.function = quality_f2;
        quality.a = 0.1;
        quality.b = 5.0;
        quality.length = 16;
    }

    printf("--- Genetic algorithm simulation ---\n");
    printf("Quality function     : %s (A = %g, B = %g)\n", quality.name, quality.a, quality.b);
    printf("Individual length    : %zu bits\n", quality.length);
    printf("Population size      : %d\n", population_size);
    printf("Selection rate       : %.1f %% (%d individuals kept)\n", selection_rate * 100.0, t_select);
    printf("Crossover probability: %.2f\n", CROSSOVER_PROBABILITY);
    printf("Generations          : %d\n", generations);
    printf("Random seed          : %ld\n\n", seed);

    /* 4. Initialisation de la population */
    population = population_init_random(population_size, quality.length);

    /* 5. Générations : croiser, trier, sélectionner */
    for (generation = 1; generation <= generations; generation++) {
        old = population;
        population = population_crossover(old, population_size, CROSSOVER_PROBABILITY);
        population_destroy(old);
        quicksort(population_head(population), population_tail(population), NULL, &quality);
        population = population_select_best(population, t_select);
        if (verbose) {
            best = population_cell_individual(population_head(population));
            printf("Generation %3d: best quality = %.10f\n", generation, compute_quality(best, &quality));
        }
    }

    /* 6. Meilleur individu */
    best = population_cell_individual(population_head(population));
    printf("Best individual: ");
    individual_print(best, stdout);
    printf("\n  decoded value x : %d\n", individual_decode(best));
    printf("  quality %s(X)   : %.10f\n", quality.name, compute_quality(best, &quality));

    /* 7. Fin */
    population_destroy(population);
    return EXIT_SUCCESS;
}