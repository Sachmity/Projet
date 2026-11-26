#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

// ===== Constantes =====
#define LIGNES 15
#define COLONNES 15
#define MORTE 0
#define VIVANTE 1

// Regles de Conway
#define NAISSANCE 3
#define SURVIE_MIN 2
#define SURVIE_MAX 3
#define VOISINAGE 1

// Regles du jeu
#define TOURS_MAX 30
#define NB_POSES 2
#define NB_CATASTROPHES_DEBUT 2
#define TOURS_PAR_PALIER 10

// Depart : des blocs de 4 cellules (formes stables) sur la diagonale
#define NB_BLOCS 3
#define DEBUT_BLOCS 2
#define ECART_BLOCS 4


// ===== Fonctions de logique du jeu =====

// Met toutes les cellules de la grille a MORTE
void vider_grille(int grille[LIGNES][COLONNES])
{
    for (int l = 0; l < LIGNES; l++)
    {
        for (int c = 0; c < COLONNES; c++)
        {
            grille[l][c] = MORTE;
        }
    }
}

// Place un bloc de 2x2 cellules vivantes dont le coin haut-gauche est (l, c)
void placer_bloc(int grille[LIGNES][COLONNES], int l, int c)
{
    grille[l][c] = VIVANTE;
    grille[l][c + 1] = VIVANTE;
    grille[l + 1][c] = VIVANTE;
    grille[l + 1][c + 1] = VIVANTE;
}

// Place les blocs de depart
void placer_depart(int grille[LIGNES][COLONNES])
{
    for (int i = 0; i < NB_BLOCS; i++)
    {
        int position = DEBUT_BLOCS + i * ECART_BLOCS;
        placer_bloc(grille, position, position);
    }
}

// Compte les cellules vivantes de toute la grille
int compter_vivantes(int grille[LIGNES][COLONNES])
{
    int total = 0;
    for (int l = 0; l < LIGNES; l++)
    {
        for (int c = 0; c < COLONNES; c++)
        {
            if (grille[l][c] == VIVANTE)
            {
                total = total + 1;
            }
        }
    }
    return total;
}

// Compte les voisines vivantes de la cellule (l, c)
// La grille est torique : le bord droit touche le bord gauche, le haut touche le bas
int compter_voisins(int grille[LIGNES][COLONNES], int l, int c)
{
    int total = 0;
    for (int dl = -VOISINAGE; dl <= VOISINAGE; dl++)
    {
        for (int dc = -VOISINAGE; dc <= VOISINAGE; dc++)
        {
            // on ne compte pas la cellule elle-meme
            if (dl != 0 || dc != 0)
            {
                int ligneVoisine = (l + dl + LIGNES) % LIGNES;
                int colonneVoisine = (c + dc + COLONNES) % COLONNES;
                if (grille[ligneVoisine][colonneVoisine] == VIVANTE)
                {
                    total = total + 1;
                }
            }
        }
    }
    return total;
}

// Fait evoluer la grille d'une generation (regles de Conway)
void evoluer_grille(int grille[LIGNES][COLONNES])
{
    // On calcule dans une nouvelle grille pour que toutes les cellules
    // changent en meme temps
    int nouvelle[LIGNES][COLONNES];

    for (int l = 0; l < LIGNES; l++)
    {
        for (int c = 0; c < COLONNES; c++)
        {
            int voisins = compter_voisins(grille, l, c);

            if (grille[l][c] == VIVANTE)
            {
                // survie ou mort
                if (voisins == SURVIE_MIN || voisins == SURVIE_MAX)
                {
                    nouvelle[l][c] = VIVANTE;
                }
                else
                {
                    nouvelle[l][c] = MORTE;
                }
            }
            else
            {
                // naissance
                if (voisins == NAISSANCE)
                {
                    nouvelle[l][c] = VIVANTE;
                }
                else
                {
                    nouvelle[l][c] = MORTE;
                }
            }
        }
    }

    // On recopie le resultat dans la grille du jeu
    for (int l = 0; l < LIGNES; l++)
    {
        for (int c = 0; c < COLONNES; c++)
        {
            grille[l][c] = nouvelle[l][c];
        }
    }
}

// Nombre de cellules tuees par la catastrophe au tour donne
int nombre_catastrophes(int tour)
{
    return NB_CATASTROPHES_DEBUT + (tour - 1) / TOURS_PAR_PALIER;
}

// Tue nb cellules vivantes choisies au hasard
void provoquer_catastrophe(int grille[LIGNES][COLONNES], int nb)
{
    int vivantes = compter_vivantes(grille);
    if (nb > vivantes)
    {
        nb = vivantes;
    }

    int tuees = 0;
    while (tuees < nb)
    {
        int l = rand() % LIGNES;
        int c = rand() % COLONNES;
        if (grille[l][c] == VIVANTE)
        {
            grille[l][c] = MORTE;
            tuees = tuees + 1;
        }
    }
}

// Pose une cellule vivante en (l, c) si la case est vide
// Retourne true si la cellule a ete posee
bool poser_cellule(int grille[LIGNES][COLONNES], int l, int c)
{
    if (grille[l][c] == MORTE)
    {
        grille[l][c] = VIVANTE;
        return true;
    }
    return false;
}

// Retourne true si la partie doit continuer
bool partie_en_cours(int tour, int nbVivantes)
{
    return tour <= TOURS_MAX && nbVivantes > 0;
}


// ===== Fonctions d'affichage et de saisie =====

// Affiche la grille avec les numeros de lignes et de colonnes
void afficher_grille(int grille[LIGNES][COLONNES])
{
    printf("\n    ");
    for (int c = 0; c < COLONNES; c++)
    {
        printf("%-3d", c);
    }
    printf("\n");

    for (int l = 0; l < LIGNES; l++)
    {
        printf("%2d  ", l);
        for (int c = 0; c < COLONNES; c++)
        {
            if (grille[l][c] == VIVANTE)
            {
                printf("O  ");
            }
            else
            {
                printf(".  ");
            }
        }
        printf("\n");
    }
}

// Demande un nombre entre min et max, et repete tant que la saisie est erronee
int saisie_nombre(int min, int max)
{
    int nombre;
    bool incorrect;
    do
    {
        printf("(entre %d et %d) : ", min, max);
        scanf("%d", &nombre);
        incorrect = nombre < min || max < nombre;
        if (incorrect)
        {
            printf("Non valide, valeurs de %d à %d acceptées\n", min, max);
        }
    } while (incorrect);
    return nombre;
}

// Le joueur pose NB_POSES cellules vivantes sur des cases vides
void phase_joueur(int grille[LIGNES][COLONNES])
{
    for (int i = 1; i <= NB_POSES; i++)
    {
        bool posee;
        do
        {
            printf("Cellule %d/%d - Ligne ", i, NB_POSES);
            int ligne = saisie_nombre(0, LIGNES - 1);
            printf("Cellule %d/%d - Colonne ", i, NB_POSES);
            int colonne = saisie_nombre(0, COLONNES - 1);

            posee = poser_cellule(grille, ligne, colonne);
            if (!posee)
            {
                printf("Cette case est déjà occupée !\n");
            }
        } while (!posee);
    }
}

// Affiche le bilan de la partie
void afficher_bilan(int tour, int nbVivantes)
{
    printf("\n=== FIN DE LA PARTIE ===\n");
    if (nbVivantes > 0)
    {
        printf("Bravo, votre colonie a survécu aux %d tours !\n", TOURS_MAX);
    }
    else
    {
        printf("Votre colonie a disparu... Vous avez tenu %d tour(s).\n", tour - 1);
    }
}


// ===== Programme principal =====
int main()
{
    int grille[LIGNES][COLONNES];
    int tour = 1;

    // Pour une demo toujours identique, remplacer par srand(42);
    srand(time(NULL));

    printf("=== SURVIE : gardez votre colonie en vie pendant %d tours ===\n", TOURS_MAX);
    printf("O = cellule vivante, . = case vide\n");

    vider_grille(grille);
    placer_depart(grille);

    while (partie_en_cours(tour, compter_vivantes(grille)))
    {
        printf("\n--- Tour %d/%d --- Cellules vivantes : %d ---\n",
               tour, TOURS_MAX, compter_vivantes(grille));
        afficher_grille(grille);

        // 1. le joueur pose des cellules
        phase_joueur(grille);
        // 2. la grille evolue selon Conway
        evoluer_grille(grille);
        // 3. une catastrophe tue des cellules au hasard
        provoquer_catastrophe(grille, nombre_catastrophes(tour));

        tour = tour + 1;
    }

    afficher_bilan(tour, compter_vivantes(grille));
    return 0;
}
