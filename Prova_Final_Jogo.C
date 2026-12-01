#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Função para 'rolar' os dados, gera um número de 1 a 6
int dado() {
    return (rand() % 6) + 1;
}

// Função para gerar a senha, a partir da terceira rodada, com 3 números distintos
void gera_senha(int senha[]) {
    int i = 0;
    while (i < 3) {
        int r = rand() % 10;
        bool repetido = false;
        for (int j = 0; j < i; j++) {
            if (senha[j] == r) {
                repetido = true;
                break;
            }
        }
        if (!repetido) {
            senha[i] = r;
            i++;
        }
    }
}

// Verifica os acertos de cada jogador
int conta_acertos(int palpite[], int senha[]) {
    int acertos = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (palpite[i] == senha[j]) {
                acertos++;
                break;
            }
        }
    }
    return acertos;
}

// Desenha/Preenche o tabuleiro
void desenha_tabuleiro(int tamanho, int posicao[]) {
    int casa_atual = 1;
    printf("\n");
    for (int i = 0; i < tamanho; i++) {
        printf(" ");
        for (int k = 0; k < tamanho; k++) {
            if (casa_atual == posicao[0]) {
                printf("[A] ");
            } else if (casa_atual == posicao[1]) {
                printf("[B] ");
            } else if (casa_atual == posicao[2]) {
                printf("[C] ");
            } else {
                printf("[*] ");
            }
            casa_atual++;
        }
        printf("\n");
    }
}

// Aciona a regra 1, caso seja aplicada impede a regra 2 de ativar
int aplica_regra1(int posicao[], int rodada) {
    if (rodada < 4) {
        return 0;
    }
    int colidiu = 0;
    int pares[3][2] = {{0, 1}, {1, 2}, {0, 2}};
   
    for (int p = 0; p < 3; p++) {
        int j1 = pares[p][0];
        int j2 = pares[p][1];

        if (posicao[j1] == posicao[j2] && posicao[j1] > 1) {
            colidiu = 1;
            char nomes[3] = {'A', 'B', 'C'};
            printf("\n ! Regra 1: Jogadores %c e %c ocuparam a mesma casa (%i)!\n", nomes[j1], nomes[j2], posicao[j1]);
           
            while (1) {
                int d1 = dado();
                int d2 = dado();
                printf(" Desempate (%c: %i | %c: %i)\n", nomes[j1], d1, nomes[j2], d2);

                if (d1 > d2) {
                    posicao[j2] = posicao[j2] - 3;
                    if (posicao[j2] < 1) {
                        posicao[j2] = 1;
                    }
                    printf(" -> Jogador %c perdeu e recua 3 casas (Posicao atual: %i)\n", nomes[j2], posicao[j2]);
                    break;
                } else if (d2 > d1) {
                    posicao[j1] = posicao[j1] - 3;
                    if (posicao[j1] < 1) {
                        posicao[j1] = 1;
                    }
                    printf(" -> Jogador %c perdeu e recua 3 casas (Posicao atual: %i)\n", nomes[j1], posicao[j1]);
                    break;
                } else {
                    printf(" (Empate no dado! Rolando novamente...)\n");
                }
            }
        }
    }
    return colidiu;
}

// Ativa a regra 2 para as senhas
void aplica_regra2(int posicao[], int tamanho, char nomes[]) {
    int senha[3];
    gera_senha(senha);
    int j;
    int max_pos = tamanho * tamanho;
    printf("\n--- Regra 2: Adivinhar a Senha ---\n");

    for (j = 0; j < 3; j++) {
        int palpite[3];
        if (j < 2) { // Jogadores são humanos
            printf("Jogador %c, digite 3 numeros distintos (0 a 9) para a senha: ", nomes[j]);
            scanf("%i %i %i", &palpite[0], &palpite[1], &palpite[2]);
        } else { // O jogador é o computador
            gera_senha(palpite);
            printf("Jogador C (Computador) chutou: %i %i %i\n", palpite[0], palpite[1], palpite[2]);
        }

        int acertos = conta_acertos(palpite, senha);
        printf(" -> Jogador %c acertou %i numero(s).\n", nomes[j], acertos);

        if (acertos == 0) {
            printf("   Nenhum acerto nesta rodada.\n");
        } else if (acertos == 1) {
            posicao[j] = posicao[j] + 1;
            printf("   Avança 1 casa! (Posicao: %i)\n", posicao[j]);
        } else if (acertos == 2) {
            posicao[j] = posicao[j] + 2;
            printf("   Avança 2 casas! (Posicao: %i)\n", posicao[j]);
        } else if (acertos == 3) {
            printf("   ACERTOU TODOS! Ganha rolagem extra e faz um adversario recuar 2 casas!\n");
           
            // Rolagem extra se acertar todos
            int extra = dado();
            posicao[j] = posicao[j] + extra;
            printf("   Rolagem extra gerou %i casas. (Posicao: %i)\n", extra, posicao[j]);

            // Escolha um outro jogador para recuar
            int alvo = -1;
            if (j < 2) {
                printf("   Escolha qual jogador recuar 2 casas (0 para A, 1 para B, 2 para C): ");
                scanf("%i", &alvo);
                while (alvo == j || alvo < 0 || alvo > 2) {
                    printf("   Escolha invalida! Escolha um adversario (0, 1 ou 2 diferente de %i): ", j);
                    scanf("%i", &alvo);
                }
            } else {
                // Computador escolhe o jogador humano que esteja mais na frente
                alvo = (posicao[0] >= posicao[1]) ? 0 : 1;
            }

            posicao[alvo] = posicao[alvo] - 2;
            if (posicao[alvo] < 1) {
                 posicao[alvo] = 1;
            }
            printf("   Jogador %c recuou 2 casas! (Nova posicao: %i)\n", nomes[alvo], posicao[alvo]);
        }
       
        // Impede de passar da posição limite do tabuleiro
        if (posicao[j] > max_pos) {
            posicao[j] = max_pos;
        }
    }
    printf(" A senha correta era: %i %i %i\n", senha[0], senha[1], senha[2]);
}

int main() {
    // Define as variaveis/constantes e inicializa o srand
    srand((unsigned int)time(NULL));
    int tamanho, rolar;
    int posicao[3] = {1, 1, 1}; // todos começam na casa 1
    char nomes[3] = {'A', 'B', 'C'}; // A e B são os jogadores, C é o Computador
    int rodada = 1;

    printf("TABULEIRO\n");
    // Recebe o valor do tabuleiro, até retornar um valor válido entre 6 e 15
    while (1) {
        printf("Qual sera o tamanho do tabuleiro (entre 6x6 a 15x15)?\n");
        scanf("%i", &tamanho);
        if (tamanho >= 6 && tamanho <= 15) break;
        printf("Tamanho invalido, tente novamente.\n");
    }

    int max_pos = tamanho * tamanho;

    while (1) {
        // Em cada rodada permite o jogador continuar ou terminar o jogo
        printf("\nDigite 1 para iniciar a Rodada %i, ou 0 para encerrar: ", rodada);
        scanf("%i", &rolar);

        if (rolar == 0) {
            printf("Jogo encerrado pelo usuario.\n");
            break;
        } else if (rolar != 1) {
            printf("Opção invalida.\n");
            continue;
        }

        printf("\n================ Rodada %i ================\n", rodada);

        // Rolagem de dados
        for (int j = 0; j < 3; j++) {
            int d = dado();
            posicao[j] += d;
            if (posicao[j] > max_pos) posicao[j] = max_pos;

            printf("Turno do Jogador %c: Tirou %i no dado -> Avançou para a casa %i\n", nomes[j], d, posicao[j]);
        }

        // A partir da 4ª rodada ativa a regra 1
        int regra1_ativa = 0;
        if (rodada >= 4) {
            regra1_ativa = aplica_regra1(posicao, rodada);
        }

        // Caso a regra 1 não esteja ativada, aplica a regra 2
        if (rodada >= 4 && !regra1_ativa) {
            aplica_regra2(posicao, tamanho, nomes);
        }

        desenha_tabuleiro(tamanho, posicao);

        // Verifica se alguém venceu, se sim encerra o jogo
        for (int j = 0; j < 3; j++) {
            if (posicao[j] >= max_pos) {
                printf("\n==========================================\n");
                printf(">>> O JOGADOR %c CHEGOU AO FIM E VENCEU! <<<\n", nomes[j]);
                printf("==========================================\n");
                return 0;
            }
        }

        rodada++;
    }

    return 0;
}
