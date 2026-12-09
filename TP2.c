#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ---------- Vigenere : chiffrement / dechiffrement ---------- */
void vigenere(char msg[], char cle[], char res[], int sens) {
    /* sens = 1 : chiffrer, sens = -1 : dechiffrer */
    int i, j = 0;
    int n = strlen(cle);
    for (i = 0; i < (int)strlen(msg); i++) {
        if (msg[i] >= 'A' && msg[i] <= 'Z') {
            int m = msg[i] - 'A';
            int k = cle[j % n] - 'A';
            res[i] = 'A' + (m + sens * k + 26) % 26;
            j++;
        } else {
            res[i] = msg[i];
        }
    }
    res[i] = '\0';
}

/* ---------- casseur : trouve la cle de longueur L par analyse de frequences ---------- */
void casseur(char texte[], int L, char cle[]) {
    int freq[50][26];
    int i, c, j = 0;
    for (c = 0; c < L; c++)
        for (i = 0; i < 26; i++)
            freq[c][i] = 0;

    for (i = 0; i < (int)strlen(texte); i++) {
        if (texte[i] >= 'A' && texte[i] <= 'Z') {
            freq[j % L][texte[i] - 'A']++;
            j++;
        }
    }
    for (c = 0; c < L; c++) {
        int max = 0, lettre = 0;
        for (i = 0; i < 26; i++) {
            if (freq[c][i] > max) {
                max = freq[c][i];
                lettre = i;
            }
        }
        /* on suppose que la lettre la plus frequente du texte chiffre
           correspond a la lettre la plus frequente du francais : le 'E' (index 4) */
        int decalage = lettre - 4;
        if (decalage < 0) decalage += 26;
        cle[c] = 'A' + decalage;
    }
    cle[L] = '\0';
}

/* ---------- mise en majuscules + suppression des accents ----------
   Le texte saisi au clavier est suppose encode en UTF-8 : les lettres
   accentuees francaises (a-e-i-o-u-y, minuscules et majuscules) sont
   codees sur 2 octets, le premier valant 0xC3. On les remplace par la
   lettre de base correspondante. Les caracteres qui ne sont ni des
   lettres ni des lettres accentuees (espaces, ponctuation...) sont
   recopies tels quels : vigenere() les laissera inchanges. */
void normaliser(const char src[], char dst[]) {
    int i = 0, j = 0;
    while (src[i] != '\0') {
        unsigned char c = (unsigned char)src[i];
        if (c == 0xC3 && src[i + 1] != '\0') {
            unsigned char c2 = (unsigned char)src[i + 1];
            char base = 0;
            if (c2 <= 0x85) base = 'A';                 /* A a A A A A */
            else if (c2 == 0x87) base = 'C';             /* C */
            else if (c2 >= 0x88 && c2 <= 0x8B) base = 'E'; /* E E E E */
            else if (c2 >= 0x8C && c2 <= 0x8F) base = 'I'; /* I I I I */
            else if (c2 == 0x91) base = 'N';             /* N */
            else if ((c2 >= 0x92 && c2 <= 0x96) || c2 == 0x98) base = 'O';
            else if (c2 >= 0x99 && c2 <= 0x9C) base = 'U';
            else if (c2 == 0x9D) base = 'Y';
            else if (c2 >= 0xA0 && c2 <= 0xA5) base = 'A';
            else if (c2 == 0xA7) base = 'C';
            else if (c2 >= 0xA8 && c2 <= 0xAB) base = 'E';
            else if (c2 >= 0xAC && c2 <= 0xAF) base = 'I';
            else if (c2 == 0xB1) base = 'N';
            else if ((c2 >= 0xB2 && c2 <= 0xB6) || c2 == 0xB8) base = 'O';
            else if (c2 >= 0xB9 && c2 <= 0xBC) base = 'U';
            else if (c2 == 0xBD || c2 == 0xBF) base = 'Y';
            if (base != 0) {
                dst[j++] = base;
            }
            i += 2;
        } else {
            dst[j++] = (char)toupper(c);
            i += 1;
        }
    }
    dst[j] = '\0';
}

int main(void) {
    char saisie[1024], msg[1024];
    char cle[64];
    char chiffre[1024];
    char dechiffre[1024];
    char cle_trouvee[64];
    int L;

    printf("=== TP2 - Chiffrement de Vigenere ===\n\n");

    printf("Cle de chiffrement (lettres majuscules, ex: CLE) : ");
    if (!fgets(cle, sizeof cle, stdin)) return 1;
    cle[strcspn(cle, "\r\n")] = '\0';
    for (int i = 0; cle[i]; i++) cle[i] = (char)toupper((unsigned char)cle[i]);

    printf("Message en clair (accents et minuscules acceptes) : ");
    if (!fgets(saisie, sizeof saisie, stdin)) return 1;
    saisie[strcspn(saisie, "\r\n")] = '\0';

    normaliser(saisie, msg);
    printf("\nMessage normalise (majuscules, sans accents) : %s\n", msg);

    vigenere(msg, cle, chiffre, 1);
    printf("Message chiffre avec la cle \"%s\" : %s\n", cle, chiffre);

    vigenere(chiffre, cle, dechiffre, -1);
    printf("Verification (dechiffrement avec la vraie cle) : %s\n", dechiffre);

    printf("\n--- Cassage du chiffrement (sans connaitre la cle) ---\n");
    printf("Longueur de cle a tester : ");
    if (!fgets(saisie, sizeof saisie, stdin)) return 1;
    L = atoi(saisie);
    if (L <= 0 || L >= 50) {
        fprintf(stderr, "Longueur invalide.\n");
        return 1;
    }

    casseur(chiffre, L, cle_trouvee);
    printf("Cle retrouvee par analyse de frequences : %s\n", cle_trouvee);

    vigenere(chiffre, cle_trouvee, dechiffre, -1);
    printf("Message retrouve avec cette cle : %s\n", dechiffre);

    return 0;
}
