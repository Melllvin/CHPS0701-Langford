/*
 * Nombre de Langford L(2,n) par la méthode algébrique de Godfrey.
 * Version naïve : séquentielle, sans symétrie ni optimisation.
 *
 *   L(2,n) = 1/2^(2n+1) * somme sur x dans {-1,+1}^(2n) de
 *            (x_1 * ... * x_2n)
 *            * produit k=1..n ( somme i=1..2n-k-1 de x_i * x_(i+k+1) )
 *
 * Un arrangement et son miroir sont comptés une seule fois.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
 * Les calculs sont faits modulo 2^128. Le résultat est exact tant que
 * L(2,n) * 2^(2n+1) < 2^128, ce qui est vrai jusqu'à n = 28.
 */
#define N_MAX 28

typedef unsigned __int128 u128;

/* Terme de la somme de Godfrey pour un vecteur x donné. */
static u128 terme(const int *x, int n)
{
    int m = 2 * n;
    int signe = 1;

    for (int i = 0; i < m; i++)
        signe *= x[i];

    /* Un facteur négatif est converti modulo 2^128. */
    u128 produit = (u128)signe;
    for (int k = 1; k <= n; k++) {
        int somme = 0;
        for (int i = 0; i + k + 1 < m; i++)
            somme += x[i] * x[i + k + 1];
        produit *= (u128)somme;
    }
    return produit;
}

static u128 langford(int n)
{
    int m = 2 * n;
    int x[2 * N_MAX];
    u128 total = 0;

    /* Le bit i de v donne le signe de x[i]. */
    for (unsigned long long v = 0; v < (1ULL << m); v++) {
        for (int i = 0; i < m; i++)
            x[i] = ((v >> i) & 1) ? 1 : -1;
        total += terme(x, n);
    }
    return total >> (m + 1);
}

/* printf ne sait pas afficher un entier de 128 bits. */
static void afficher_u128(u128 v)
{
    char buf[40];
    int i = sizeof buf - 1;

    buf[i] = '\0';
    do {
        buf[--i] = (char)('0' + (int)(v % 10));
        v /= 10;
    } while (v > 0);
    printf("%s", &buf[i]);
}

int main(int argc, char **argv)
{
    char *fin = NULL;
    long n = (argc == 2) ? strtol(argv[1], &fin, 10) : 0;

    if (argc != 2 || *fin != '\0' || n < 1 || n > N_MAX) {
        fprintf(stderr, "Usage : %s n   (1 <= n <= %d)\n", argv[0], N_MAX);
        return 2;
    }

    struct timespec debut, arret;
    clock_gettime(CLOCK_MONOTONIC, &debut);
    u128 resultat = langford((int)n);
    clock_gettime(CLOCK_MONOTONIC, &arret);

    double temps = (double)(arret.tv_sec - debut.tv_sec)
                 + (double)(arret.tv_nsec - debut.tv_nsec) * 1e-9;

    printf("L(2,%ld) = ", n);
    afficher_u128(resultat);
    printf("\nTemps : %.6f s\n", temps);
    return 0;
}
