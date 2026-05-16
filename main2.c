#include <stdio.h>
#include <string.h>

#define MAX 100

// Função para encontrar a SCM usando Bottom-Up
void SCM(char X[], char Y[]) {

    int m = strlen(X);
    int n = strlen(Y);

    int dp[MAX][MAX];

    // Inicializa primeira linha e coluna com 0
    for (int i = 0; i <= m; i++) {
        dp[i][0] = 0;
    }

    for (int j = 0; j <= n; j++) {
        dp[0][j] = 0;
    }

    // Preenche a tabela
    for (int i = 1; i <= m; i++) {

        for (int j = 1; j <= n; j++) {

            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else {

                if (dp[i - 1][j] > dp[i][j - 1]) {
                    dp[i][j] = dp[i - 1][j];
                }
                else {
                    dp[i][j] = dp[i][j - 1];
                }
            }
        }
    }

    // Tamanho da maior subsequência
    int tamanho = dp[m][n];

    // Vetor para armazenar a SCM
    char scm[MAX];

    scm[tamanho] = '\0';

    int i = m;
    int j = n;

    // Reconstrução da subsequência
    while (i > 0 && j > 0) {

        if (X[i - 1] == Y[j - 1]) {

            scm[tamanho - 1] = X[i - 1];

            i--;
            j--;
            tamanho--;
        }

        else if (dp[i - 1][j] > dp[i][j - 1]) {
            i--;
        }

        else {
            j--;
        }
    }

    printf("Tamanho da maior subsequencia comum: %d\n", dp[m][n]);

    printf("SCM(X, Y) = %s\n", scm);
}

int main() {

    char X[MAX];
    char Y[MAX];

    printf("Digite a sequencia X: ");
    scanf("%s", X);

    printf("Digite a sequencia Y: ");
    scanf("%s", Y);

    SCM(X, Y);

    return 0;
}