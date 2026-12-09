# bio-kz
Chiffrement / déchiffrement (vigenere)

Chaque lettre du message (A=0 … Z=25) est décalée de la valeur de la lettre correspondante de la clé, répétée en boucle sur toute la longueur du message :

chiffré[i]  = (clair[i] + clé[i mod L]) mod 26        (sens = +1)
clair[i]    = (chiffré[i] - clé[i mod L]) mod 26       (sens = -1)

Les caractères qui ne sont pas des lettres majuscules (espaces, ponctuation, chiffres) sont recopiés tels quels, sans être chiffrés.

Normalisation (normaliser)

Avant de chiffrer, le texte est mis en majuscules et les lettres accentuées (é, è, à, ç, ô, …), saisies au clavier en UTF-8, sont remplacées par leur lettre de base (é → E, ç → C, etc.), afin que seules les 26 lettres A-Z soient manipulées par l'algorithme.

Cassage (casseur)

Sans connaître la clé, on exploite le fait qu'en français la lettre la plus fréquente est le E. Pour une longueur de clé L supposée, le texte chiffré est découpé en L sous-textes (un par position dans la clé, comme L chiffrements de César indépendants). Dans chaque sous-texte, on repère la lettre la plus fréquente et on suppose qu'elle correspond au E (index 4) du texte clair : le décalage de César pour cette position, donc la lettre de la clé, est alors :

décalage = (lettre_la_plus_frequente - 4) mod 26

Cette méthode fonctionne d'autant mieux que le texte chiffré est long : sur un texte court, la lettre la plus fréquente d'un sous-texte n'est pas toujours un E, et la clé retrouvée peut alors être légèrement fausse. Il faut connaître (ou deviner) la longueur de la clé pour lancer le casseur.

Limites connues
La longueur de la clé n'est pas devinée automatiquement (par exemple via l'indice de coïncidence) : il faut la fournir au programme.
La reconnaissance des accents couvre les voyelles accentuées et le ç du français ; d'autres caractères accentués (autres langues) ne sont pas gérés.
