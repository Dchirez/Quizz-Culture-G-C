#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure question
typedef struct {
    char question[200];
    char choix[3][100];
    char bonneReponse;
    char theme[50];
    int difficulte;
} Question;

// Fonction pour charger les questions depuis le fichier externe
int chargerQuestions(const char *nomFichier, Question questions[], int maxQuestions) {
    FILE *f = fopen(nomFichier, "r");
    if (!f) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nomFichier);
        return 0;
    }

    char ligne[512];
    int nb = 0;

    while (fgets(ligne, sizeof(ligne), f) && nb < maxQuestions) {
        // Supprimer le \n en fin de ligne
        ligne[strcspn(ligne, "\n")] = 0;

        // Decouper la ligne en parties (separateur = |)
        char *theme = strtok(ligne, "|");
        char *diff = strtok(NULL, "|");
        char *quest = strtok(NULL, "|");
        char *choixA = strtok(NULL, "|");
        char *choixB = strtok(NULL, "|");
        char *choixC = strtok(NULL, "|");
        char *bonneRep = strtok(NULL, "|");

        if (theme && diff && quest && choixA && choixB && choixC && bonneRep) {
            strcpy(questions[nb].theme, theme);
            questions[nb].difficulte = atoi(diff);
            strcpy(questions[nb].question, quest);
            strcpy(questions[nb].choix[0], choixA);
            strcpy(questions[nb].choix[1], choixB);
            strcpy(questions[nb].choix[2], choixC);
            questions[nb].bonneReponse = bonneRep[0]; // 'a', 'b' ou 'c'
            nb++;
        }
    }

    fclose(f);
    return nb;
}

// Fonction pour comparer les questions par difficulté (pour le tri)
int comparerDifficulte(const void *a, const void *b) {
    Question *qa = (Question*)a;
    Question *qb = (Question*)b;
    return qa->difficulte - qb->difficulte;
}

// Fonction pour poser une question et retourner le résultat
// Retourne : 1 si correct, 0 si incorrect, -1 si l'utilisateur veut arrêter
int poserQuestion(Question q, int numeroQuestion) {
    printf("\nQ%d (Difficulte %d): %s\n", numeroQuestion, q.difficulte, q.question);
    printf("a) %s\n", q.choix[0]);
    printf("b) %s\n", q.choix[1]);
    printf("c) %s\n", q.choix[2]);
    printf("Votre reponse (ou '0' pour arreter) : ");

    char rep;
    scanf(" %c", &rep);

    // Vérifier si l'utilisateur veut arrêter
    if (rep == '0') {
        printf("Quiz interrompu par l'utilisateur.\n");
        return -1;
    }

    if (rep == q.bonneReponse || rep == q.bonneReponse - 32) {
        printf("Correct !\n");
        return 1;
    } else {
        printf("Mauvais. Bonne reponse : %c) %s\n",
               q.bonneReponse,
               q.choix[q.bonneReponse - 'a']);
        return 0;
    }
}

int main() {
    srand(time(NULL));
    Question questions[200]; // Prevoir jusqu a 200 questions
    int totalQuestions = chargerQuestions("Questions_Reponses.txt", questions, 200);

    if (totalQuestions == 0) {
        printf("Aucune question chargee.\n");
        return 0;
    }

    printf("=== Quiz avec fichier externe ===\n");
    printf("%d questions chargees avec succes depuis Questions_Reponses.txt !\n", totalQuestions);
    printf("INFO: Tapez '0' a tout moment pour arreter le quiz.\n\n");

    char themeChoisi[50];
    int choixMode;

    // Choix du theme
    printf("Entrez le theme (ex: Culture, Maths, Informatique, JeuxVideos) : ");
    scanf("%s", themeChoisi);

    // Choix du mode de jeu
    printf("\nChoisissez le mode de jeu :\n");
    printf("1 - Difficulte specifique (1=Facile, 2=Moyen, 3=Difficile)\n");
    printf("2 - Toutes les difficultes (de la plus facile a la plus difficile)\n");
    printf("Votre choix : ");
    scanf("%d", &choixMode);

    Question filtres[200];
    int nbFiltres = 0;
    int score = 0;

    if (choixMode == 1) {
        // Mode difficulté spécifique (ancien comportement)
        int difficulteChoisie;
        printf("Choisissez la difficulte (1=Facile, 2=Moyen, 3=Difficile) : ");
        scanf("%d", &difficulteChoisie);

        // Filtrage des questions selon theme et difficulte
        for (int i = 0; i < totalQuestions; i++) {
            if (strcasecmp(questions[i].theme, themeChoisi) == 0 &&
                questions[i].difficulte == difficulteChoisie) {
                filtres[nbFiltres++] = questions[i];
            }
        }

        if (nbFiltres == 0) {
            printf("Pas de questions pour ce theme ou cette difficulte.\n");
            return 0;
        }

        // Demande du nombre de questions
        int nbVoulu;
        printf("Combien de questions voulez-vous (max %d) ? ", nbFiltres);
        scanf("%d", &nbVoulu);
        if (nbVoulu > nbFiltres) nbVoulu = nbFiltres;

        // Melange aleatoire
        for (int i = nbFiltres - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            Question tmp = filtres[i];
            filtres[i] = filtres[j];
            filtres[j] = tmp;
        }

        // Pose des questions
        for (int i = 0; i < nbVoulu; i++) {
            int resultat = poserQuestion(filtres[i], i + 1);
            if (resultat == -1) {
                // L'utilisateur veut arrêter
                nbVoulu = i; // Ajuster le nombre total pour les statistiques
                break;
            }
            score += resultat;
        }

        // Resultats
        printf("\n=== Resultats ===\n");
        printf("Theme : %s | Difficulte : %d\n", themeChoisi, difficulteChoisie);
        printf("Score final : %d / %d\n", score, nbVoulu);

    } else if (choixMode == 2) {
        // Mode toutes les difficultés

        // Filtrage des questions selon le theme uniquement
        for (int i = 0; i < totalQuestions; i++) {
            if (strcasecmp(questions[i].theme, themeChoisi) == 0) {
                filtres[nbFiltres++] = questions[i];
            }
        }

        if (nbFiltres == 0) {
            printf("Pas de questions pour ce theme.\n");
            return 0;
        }

        // Tri des questions par difficulté croissante
        qsort(filtres, nbFiltres, sizeof(Question), comparerDifficulte);

        printf("\n=== Mode progression par difficulte ===\n");
        printf("Vous allez repondre a %d questions du theme '%s'\n", nbFiltres, themeChoisi);
        printf("Les questions sont triees de la plus facile a la plus difficile.\n");
        printf("Appuyez sur Entree pour commencer...");
        getchar(); // Pour consommer le \n restant
        getchar(); // Pour attendre l'appui sur Entrée

        // Pose toutes les questions dans l'ordre de difficulté
        int questionsRepondues = 0;
        for (int i = 0; i < nbFiltres; i++) {
            int resultat = poserQuestion(filtres[i], i + 1);
            if (resultat == -1) {
                // L'utilisateur veut arrêter
                questionsRepondues = i;
                break;
            }
            score += resultat;
            questionsRepondues = i + 1;
        }

        // Resultats détaillés
        printf("\n=== Resultats ===\n");
        printf("Theme : %s | Mode : Toutes difficultes\n", themeChoisi);
        printf("Score final : %d / %d\n", score, questionsRepondues);

        if (questionsRepondues < nbFiltres) {
            printf("Quiz interrompu apres %d questions sur %d disponibles.\n", questionsRepondues, nbFiltres);
        }

        // Calcul du pourcentage par difficulté
        int scoreDiff[4] = {0}; // Index 0 inutilisé, 1=facile, 2=moyen, 3=difficile
        int totalDiff[4] = {0};

        for (int i = 0; i < questionsRepondues; i++) {
            totalDiff[filtres[i].difficulte]++;
        }

        // Affichage des statistiques par difficulté
        printf("\nRepartition des questions repondues par difficulte :\n");
        for (int diff = 1; diff <= 3; diff++) {
            if (totalDiff[diff] > 0) {
                printf("Difficulte %d : %d questions repondues\n", diff, totalDiff[diff]);
            }
        }

    } else {
        printf("Choix invalide. Redemarrez le programme.\n");
        return 0;
    }

    return 0;
}