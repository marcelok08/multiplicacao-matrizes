#include <stdio.h>
#include <limits.h>

#define MAX 100

// Função para imprimir a parentização ótima
void imprimirParenteses(int s[MAX][MAX], int i, int j) {
    if (i == j) {
        printf("A%d", i);
    } else {
        printf("(");

        imprimirParenteses(s, i, s[i][j]);

        printf(" x ");

        imprimirParenteses(s, s[i][j] + 1, j);

        printf(")");
    }
}

// Versão Bottom-Up
void multiplicacaoMatrizes(int p[], int n) {
    int m[MAX][MAX];
    int s[MAX][MAX];

    int i, j, k, L;
    int q;

    // custo zero para uma matriz
    for (i = 1; i <= n; i++) {
        m[i][i] = 0;
    }

    // L = tamanho da cadeia
    for (L = 2; L <= n; L++) {

        for (i = 1; i <= n - L + 1; i++) {

            j = i + L - 1;

            m[i][j] = INT_MAX;

            for (k = i; k < j; k++) {

                q = m[i][k]
                  + m[k + 1][j]
                  + p[i - 1] * p[k] * p[j];

                if (q < m[i][j]) {
                    m[i][j] = q;
                    s[i][j] = k;
                }
            }
        }
    }

    printf("Numero minimo de operacoes: %d\n", m[1][n]);

    printf("Parentizacao otima: ");
    imprimirParenteses(s, 1, n);
    printf("\n");
}

int main() {
    int n;
    int p[MAX];

    printf("Numero de matrizes: ");
    scanf("%d", &n);

    printf("Digite os valores do vetor p:\n");

    for (int i = 0; i <= n; i++) {
        scanf("%d", &p[i]);
    }

    multiplicacaoMatrizes(p, n);

    return 0;
}