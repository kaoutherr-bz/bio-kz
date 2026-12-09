# TP2 · Challenge 1 · Chiffrement de Vigenère

Programme en C qui chiffre et déchiffre un message avec le chiffrement
de Vigenère, et qui tente de **casser** un texte chiffré sans connaître
la clé, par analyse de fréquences.

## Compilation

```bash
gcc -Wall -Wextra -o tp2 tp2.c
```

## Lancement

```bash
./tp2
```

Le programme demande, dans l'ordre :

1. **La clé** de chiffrement (des lettres, ex. `CLE`).
2. **Le message en clair** (accents et minuscules autorisés, ex.
   `Ceci est un texte secret`).
3. **La longueur de clé** à tester pour la phase de cassage (si vous
   connaissez la clé réelle, entrez sa longueur pour voir le casseur
   la retrouver).

Exemple d'exécution :

```
Cle de chiffrement (lettres majuscules, ex: CLE) : CLE
Message en clair (accents et minuscules acceptes) : Ceci est un texte secret

Message normalise (majuscules, sans accents) : CECI EST UN TEXTE SECRET
Message chiffre avec la cle "CLE" : EPGK PWV FR VPBVP UIEVTV
Verification (dechiffrement avec la vraie cle) : CECI EST UN TEXTE SECRET

--- Cassage du chiffrement (sans connaitre la cle) ---
Longueur de cle a tester : 3
Cle retrouvee par analyse de frequences : CLE
Message retrouve avec cette cle : CECI EST UN TEXTE SECRET
```

## Méthode

### Chiffrement / déchiffrement (`vigenere`)

Chaque lettre du message (`A`=0 … `Z`=25) est décalée de la valeur de
la lettre correspondante de la clé, répétée en boucle sur toute la
longueur du message :

```
chiffré[i]  = (clair[i] + clé[i mod L]) mod 26        (sens = +1)
clair[i]    = (chiffré[i] - clé[i mod L]) mod 26       (sens = -1)
```

Les caractères qui ne sont pas des lettres majuscules (espaces,
ponctuation, chiffres) sont recopiés tels quels, sans être chiffrés.

### Normalisation (`normaliser`)

Avant de chiffrer, le texte est mis en majuscules et les lettres
accentuées (`é`, `è`, `à`, `ç`, `ô`, …), saisies au clavier en UTF-8,
sont remplacées par leur lettre de base (`é` → `E`, `ç` → `C`, etc.),
afin que seules les 26 lettres `A`-`Z` soient manipulées par
l'algorithme.

### Cassage (`casseur`)

Sans connaître la clé, on exploite le fait qu'en français la lettre la
plus fréquente est le **E**. Pour une longueur de clé `L` supposée, le
texte chiffré est découpé en `L` sous-textes (un par position dans la
clé, comme `L` chiffrements de César indépendants). Dans chaque
sous-texte, on repère la lettre la plus fréquente et on suppose qu'elle
correspond au `E` (index 4) du texte clair : le décalage de César pour
cette position, donc la lettre de la clé, est alors :

```
décalage = (lettre_la_plus_frequente - 4) mod 26
```

Cette méthode fonctionne d'autant mieux que le texte chiffré est long :
sur un texte court, la lettre la plus fréquente d'un sous-texte n'est
pas toujours un `E`, et la clé retrouvée peut alors être légèrement
fausse. Il faut connaître (ou deviner) la longueur de la clé pour
lancer le casseur.

## Limites connues

- La longueur de la clé n'est pas devinée automatiquement (par exemple
  via l'indice de coïncidence) : il faut la fournir au programme.
- La reconnaissance des accents couvre les voyelles accentuées et le
  `ç` du français ; d'autres caractères accentués (autres langues) ne
  sont pas gérés.
