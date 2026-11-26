# Projet LO21 - Algorithmes des TAD Individu et Population

## Conventions
- Un individu est une liste chaînée de bits, le bit de poids faible en tête.
- Une population est une liste chaînée d'individus.
- `CreerIndividu()` crée et renvoie une liste de bits vide.
- `CreerPopulation()` crée et renvoie une population vide.
- `AjouterTete(L, x)` ajoute `x` en tête de la liste `L` et renvoie la liste modifiée.
- `AjouterQueue(L, x)` ajoute `x` en fin de la liste `L` et renvoie la liste modifiée.
- `CopierIndividu(i)` réalise et renvoie une copie indépendante de la liste de bits.
- `Echanger(a, b)` échange les valeurs contenues dans `a` et `b`, sans modifier les liens des listes.
- `AleatoireEntier(x, y)` renvoie un entier aléatoire entre x et y.
- `AleatoireReel(x, y)` renvoie un réel aléatoire entre x et y.
- `AleatoireIndividu(population)` renvoie une copie d'un individu choisi aléatoirement dans `population`.
- `Puissance(x, y)` renvoie `x` à la puissance `y`.
- `Afficher` Affiche le resultat.
- `tete(L)` renvoie un pointeur vers le premier maillon de `L`, ou `INDEFINI` si la liste est vide.
- `queue(L)` renvoie un pointeur vers le dernier maillon de `L`, ou `INDEFINI` si la liste est vide.
- `suivant(p)` renvoie un pointeur vers le maillon suivant `p`, ou `INDEFINI` si `p` est le dernier maillon.
- `bit(p)` désigne la valeur binaire contenue dans le maillon `p`.
- `individu(p)` désigne l'individu contenu dans le maillon `p` d'une population.
- `f(x)` applique la fonction de qualité choisie : `f1(x) = -x²` ou `f2(x) = -ln(x)`.
- `INDEFINI` représente un pointeur nul.
- `A` et `B` sont les bornes réelles utilisées pour la mise à l'échelle dans le calcul de la qualité.

## 1. Type abstrait Individu

### 1.1 Initialisation aléatoire itérative

**Profil**
- Données :
  - `longIndiv` Entier, taille de la liste individu.
- Résultat : `individu` List<Bit>, liste contenant exactement `longIndiv` bits aléatoires.
- Lexique :
  - `individu` List<Bit>, liste construite ;
  - `bit` Bit, bit tiré aléatoirement.

**Algorithme**
Fonction InitialiserIndividuIteratif(longIndiv : Entier) -> List<Bit>
    Début
        individu : List<Bit> <- CreerIndividu()

        Tant que longIndiv > 0 faire
            bit : Bit <- AleatoireEntier(0, 1)
            individu <- AjouterTete(individu, bit)
            longIndiv <- longIndiv - 1
        Fait

        InitialiserIndividuIteratif <- individu
    Fin

### 1.2 Initialisation aléatoire récursive

**Profil**
- Données :
  - `longIndiv` Entier, taille de la liste individu.
- Résultat : List<Bit>, liste contenant exactement `longIndiv` bits aléatoires.
- Lexique :
  - `bit` Bit, bit tiré aléatoirement ;
  - `individu` List<Bit>, liste construite.

**Algorithme**
Fonction InitialiserIndividuRecursif(longIndiv : Entier) -> List<Bit>
    Début
        Si longIndiv = 0 alors
            InitialiserIndividuRecursif <- CreerIndividu()
        Sinon
            bit : Bit <- AleatoireEntier(0, 1)
            individu : List<Bit> <- InitialiserIndividuRecursif(longIndiv - 1)
            InitialiserIndividuRecursif <- AjouterTete(individu, bit)
        FinSi
    Fin

### 1.3 Décodage d'un individu

**Profil**
- Données :
  - `individu` List<Bit>, liste de bits de longueur `longIndiv`.
- Résultat : `valeur` Entier, représente la valeur en base 10 de la suite de bits.
- Lexique :
  - `valeur` Entier, accumulateur ;
  - `p` Element<Bit>, pointeur parcourant la liste ;
  - `i` Entier, indice du bit courant.

**Algorithme**
Fonction DecoderIndividu(individu : List<Bit>) -> Entier
    Début
        valeur : Entier <- 0
        i : Entier <- 0
        p : Element<Bit> <- tete(individu)

        Tant que p != INDEFINI faire
            valeur <- valeur + bit(p) * Puissance(2, i)
            p <- suivant(p)
            i <- i + 1
        Fait

        DecoderIndividu <- valeur
    Fin

### 1.4 Croisement de deux individus

**Profil**
- Données :
  - `individu1` List<Bit> et `individu2` List<Bit>, deux individus de même longueur ;
  - `pCroise` Réel, probabilité de croisement comprise entre 0 et 1.
- Résultat : les deux individus sont modifiés par échange de certains bits.
- Lexique :
  - `tirage` Réel, réel aléatoire ;
  - `p` Element<Bit>, pointeur parcourant `individu1` ;
  - `q` Element<Bit>, pointeur parcourant `individu2`.

**Algorithme**
Procedure CroiserIndividus(individu1 : List<Bit>, individu2 : List<Bit>, pCroise : Réel)
    Début
        p : Element<Bit> <- tete(individu1)
        q : Element<Bit> <- tete(individu2)

        Tant que p != INDEFINI faire
            tirage : Réel <- AleatoireReel(0, 1)

            Si tirage < pCroise alors
                Echanger(bit(p), bit(q))
            FinSi

            p <- suivant(p)
            q <- suivant(q)
        Fait
    Fin

### 1.5 Calcul de la qualité

**Profil**
- Données :
  - `individu` List<Bit>, liste de bits de longueur `longIndiv` ;
  - `longIndiv` Entier, longueur de l'individu ;
  - `A` Réel, borne inférieure de l'intervalle de mise à l'échelle ;
  - `B` Réel, borne supérieure de l'intervalle de mise à l'échelle.
- Résultat : Réel, qualité de l'individu.
- Lexique :
  - `x` Entier, valeur décodée ;
  - `X` Réel, valeur mise à l'échelle.

**Algorithme**
    Fonction CalculerQualite(individu : List<Bit>, longIndiv : Entier, A : Réel, B : Réel) -> Réel
    Début
        x <- DecoderIndividu(individu)
        X <- (x / Puissance(2, longIndiv)) * (B - A) + A
        CalculerQualite <- f(X)
    Fin

## 2. Type abstrait Population

### 2.1 Initialisation aléatoire d'une population

**Profil**
- Données :
  - `taillePop` Entier, nombre d'individus ;
  - `longIndiv` Entier, longueur des individus.
- Résultat : `population` List<Individu>, liste contenant exactement `taillePop` individus aléatoires.
- Lexique :
  - `individu` List<Bit>, individu temporaire.

**Algorithme**
    Fonction InitialiserPopulation(taillePop : Entier, longIndiv : Entier) -> List<Individu>
    Début
        population : List<Individu> <- CreerPopulation()

        Tant que taillePop > 0 faire
            individu : List<Bit> <- InitialiserIndividuIteratif(longIndiv)
            population <- AjouterTete(population, individu)
            taillePop <- taillePop - 1
        Fait

        InitialiserPopulation <- population
    Fin

### 2.2 Tri par Quicksort, qualité décroissante

#### 2.2.1 Partitionnement

**Profil**
- Données :
  - `i` Pointeur vers le maillon où placer le prochain individu ayant une qualité supérieure ou égale au pivot ;
  - `j` Pointeur vers le maillon actuellement examiné ;
  - `pivot` Pointeur vers le dernier maillon de la portion à trier ;
  - `precedentI` Pointeur vers le maillon précédant `i`.
- Résultat : `precedentI` Pointeur vers le maillon précédant la position finale du pivot.
- Lexique :
  - `A`, `B` et `longIndiv` Variables globales : `A` et `B` sont les bornes de mise à l'échelle, `longIndiv` est la longueur des individus.

**Algorithme**
Fonction Partitionner(i, j, pivot, precedentI) -> Element<Individu>
    Début
        Tant que j != pivot faire
            Si CalculerQualite(Individu(j), longIndiv, A, B) >= CalculerQualite(Individu(pivot), longIndiv, A, B) alors
                Echanger(Individu(i), Individu(j))
                precedentI <- i
                i <- suivant(i)
            FinSi

            j <- suivant(j)
        Fait

        Echanger(Individu(i), Individu(pivot))
        Partitionner <- precedentI
    Fin

#### 2.2.2 Tri

**Profil**
- Données :
  - `debut` Pointeur vers le premier maillon de la portion à trier ;
  - `fin` Pointeur vers le dernier maillon de la portion à trier ;
  - `precedentDebut` Pointeur vers le maillon précédant `debut`.
- Résultat : aucun, la population est triée directement en modifiant les valeurs des maillons.
- Lexique :
  - `precedentPivot` Pointeur vers le maillon précédant le pivot après son placement ;
  - `pivot` Pointeur vers le maillon contenant le pivot.

**Algorithme**
Procedure Quicksort(debut, fin, precedentDebut)
    Début
        Si debut = INDEFINI OU debut = fin alors
            Retourner
        Sinon
            precedentPivot <- Partitionner(debut, debut, fin, precedentDebut)

            Si precedentPivot = INDEFINI alors
                pivot <- debut
            Sinon
                pivot <- suivant(precedentPivot)
            FinSi

            Si debut != pivot alors
                Quicksort(debut, precedentPivot, precedentDebut)
            FinSi

            Si pivot != fin alors
                Quicksort(suivant(pivot), fin, pivot)
            FinSi
        FinSi
    Fin

### 2.3 Sélection des meilleurs individus

**Profil**
- Données :
  - `population` Population triée par qualité décroissante ;
  - `tSelect` Entier, nombre d'individus à conserver;
- Résultat : `population` modifiée, avec les `tSelect` premiers individus recopiés jusqu'à retrouver sa taille initiale.
- Lexique :
  - `MIndiPop` Population temporaire contenant les copies des meilleurs individus ;
  - `p` Pointeur vers le maillon actuellement examiné dans la population initiale ;
  - `q` Pointeur vers le maillon actuellement examiné dans la population temporaire ;
  - `i` Entier, compteur utilisé pour parcourir les `tSelect` premiers individus.

**Algorithme**
Fonction SelectionnerMeilleursIndividu(population : Population, tSelect : Entier) -> Population
    Début
        MIndiPop : Population <- CreerPopulation()
        p : Element<Individu> <- tete(population)

        Pour i allant de 1 à tSelect faire
            MIndiPop <- AjouterQueue(MIndiPop, CopierIndividu(Individu(p)))
            p <- suivant(p)
        FinPour

        q : Element<Individu> <- tete(MIndiPop)

        Tant que p != INDEFINI faire
            Si q = INDEFINI alors
                q <- tete(MIndiPop)
            FinSi

            Individu(p) <- CopierIndividu(Individu(q))
            p <- suivant(p)
            q <- suivant(q)
        Fait

        SelectionnerMeilleursIndividu <- population
    Fin

### 2.4 Croisement de la population

**Profil**
- Données :
  - `P1` Population source non vide ;
  - `taillePop` Entier, nombre d'individus de `P1` ;
  - `pCroise` Réel, probabilité de croisement.
- Résultat : `P2` Population contenant autant d'individus que `P1`.
- Lexique :
  - `enfant1` et `enfant2` List<Bit>, copies d'individus choisis aléatoirement ;
  - `i` Entier, nombre d'individus déjà ajoutés à `P2`.

**Algorithme**
Fonction CroiserPopulation(P1 : Population, taillePop : Entier, pCroise : Réel) -> Population
    Début
        P2 : Population <- CreerPopulation()
        i : Entier <- 0

        Tant que i < taillePop faire
            enfant1 : List<Bit> <- AleatoireIndividu(P1)
            enfant2 : List<Bit> <- AleatoireIndividu(P1)

            CroiserIndividus(enfant1, enfant2, pCroise)

            P2 <- AjouterQueue(P2, enfant1)
            i <- i + 1

            Si i < taillePop alors
                P2 <- AjouterQueue(P2, enfant2)
                i <- i + 1
            FinSi
        Fait

        CroiserPopulation <- P2
    Fin

## 3 Programme principal

**Profil**
- Données : Aucun.
- Résultat : Affichage du meilleur individu après `nGen` générations.
- Lexique :
  - `longIndiv` : longueur des individus;
  - `pCroise` : probabilité de croisement;
  - `fonction` : fonction de qualité utilisée;
  - `tSelect` : proportion d'individus conservés lors de la sélection;
  - `nGen` : nombre de générations à effectuer;
  - `taillePop` : nombre d'individus dans la population;
  - `population` : population courante;
  - `generation` : compteur de générations.

**Algorithme**
Procedure ProgrammePrincipal()
    Debut
        LongIndiv <- 8
        pCroise <- 0.5
        A <- -1
        B <- 1
        fonction <- f1
        tSelect <- AleatoireReel(0.1, 0.9)
        Gen <- AleatoireEntier(20, 200)
        taillePop <- AleatoireEntier(20, 200)

        InitialiserPopulation( taillePop, longIndiv)

        Pour generation allant de 1 a nGen faire
            population <- CroiserPopulation(population, taillePop, pCroise)
            Quicksort(population, tete(population), queue(population), INDEFINI)
            SelectionnerMeilleursIndividu(population, tSelect)
        FinPour

        Afficher(tete(population))
    Fin