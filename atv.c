#include <stdio.h>
#include <string.h>

/*
 * Esta função cria a tabela LPS (maior prefixo que também é sufixo), ela ajuda na busca, dizendo de onde o padrão pode continuar quando algum caractere não combina.
 */

void criarLPS(char padrao[], int tamanhoPadrao, int lps[])
{
    int tamanho = 0; // tamanho do prefixo atual
    int i = 1;

    lps[0] = 0; // O primeiro valor sempre é 0

    while (i < tamanhoPadrao)
    {

        if (padrao[i] == padrao[tamanho])
        {
            // Quando os caracteres são iguais
            tamanho++;
            lps[i] = tamanho;
            i++;
        }
        else
        {
            // quando são diferentes
            if (tamanho != 0)
            {
                // volta para a posição anterior do lps
                tamanho = lps[tamanho - 1];
            }
            else
            {
                // caso não tem nada para voltar
                lps[i] = 0;
                i++;
            }
        }
    }
}

/*
 * Esta função faz a busca KMP. Ela compara o texto com o padrão, usando a tabela LPS para evitar voltar no texto quando der erro.
 */

void buscarKMP(char padrao[], char texto[])
{
    int tamanhoPadrao = strlen(padrao);
    int tamanhoTexto = strlen(texto);

    int lps[tamanhoPadrao];

    // Primeiro criamos a tabela LPS
    criarLPS(padrao, tamanhoPadrao, lps);

    int i = 0; // posição no texto
    int j = 0; // posição no padrão

    while (i < tamanhoTexto)
    {

        // Quando as letras são iguais, avança nos dois
        if (texto[i] == padrao[j])
        {
            i++;
            j++;
        }

        // Se j chegou ao final do padrão, achou!
        if (j == tamanhoPadrao)
        {
            printf("Padrão encontrado no índice %d\n", i - j);
            j = lps[j - 1]; // usa a tabela lps para continuar
        }

        // Quando há diferença
        else if (i < tamanhoTexto && texto[i] != padrao[j])
        {
            if (j != 0)
            {
                j = lps[j - 1]; // volta usando lps
            }
            else
            {
                i++; // Se j == 0, só avança o texto
            }
        }
    }
}

int main()
{
    char texto[] = "ABABAABABCABAB";
    char padrao[] = "ABAB";

    buscarKMP(padrao, texto);

    return 0;
}
