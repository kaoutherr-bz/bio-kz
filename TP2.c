#include <stdio.h>
#include <string.h>

void vigenere(char msg[], char cle[], char res[], int sens) {
    /* sens = 1 : chiffrer, sens = -1 : dechiffrer */
    int i, j = 0;
    int n = strlen(cle);
    for (i = 0; i < strlen(msg); i++) {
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

/* casseur : trouve la cle de longueur L */
void casseur(char texte[], int L, char cle[]) {
    int freq[50][26];
    int i, c, j = 0;
    for (c = 0; c < L; c++)
        for (i = 0; i < 26; i++)
            freq[c][i] = 0;

    for (i = 0; i < strlen(texte); i++) {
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
        int decalage = lettre - 4;          
        if (decalage < 0) decalage += 26;
        cle[c] = 'A' + decalage;
    }
    cle[L] = '\0';
}
