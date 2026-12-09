# TP3 · Chiffrement RSA

Programme en C qui simule un échange chiffré par RSA entre deux
personnes : Sara envoie un message à Lina en utilisant la clé
publique de Lina, et Lina le déchiffre avec sa clé privée.

## Compilation

```bash
gcc -Wall -Wextra -o tp3 tp3.c
```

## Lancement

```bash
./tp3
```

Un mode détaillé, qui affiche le calcul de l'exponentiation modulaire
bit à bit (exposant en binaire, carré et multiplication à chaque
étape), est disponible avec l'option `-v` :

```bash
./tp3 -v
```

Le programme demande, dans l'ordre :

1. **`p`** et **`q`** : deux nombres premiers distincts, inférieurs à
   65536 (ce sont les clés de Lina, la destinataire).
2. **`e`** : l'exposant public, tel que `3 <= e < phi(n)` et
   `pgcd(e, phi(n)) = 1`.
3. **Le message** de Sara (une chaîne de caractères).

Le programme vérifie la validité de `p`, `q` et `e` (primalité,
`p != q`, taille de `n`, condition sur `e`) et s'arrête avec un message
d'erreur explicite si une condition n'est pas respectée.

Exemple d'exécution :

```
=== RSA : Sara envoie un message chiffre a Lina ===

Cles de Lina (la destinataire)
  p (nombre premier) : 61
  q (nombre premier) : 53
  e (exposant public) : 17

--- Generation des cles ---
n = p x q = 61 x 53 = 3233
phi(n) = (p-1)(q-1) = 60 x 52 = 3120
pgcd(e, phi(n)) = 1  (ok)
d = e^-1 mod phi(n) = 2753   (verif : 17 x 2753 mod 3120 = 1)
Cle publique de Lina : (e = 17, n = 3233)
Cle privee de Lina   : (d = 2753, n = 3233)

Message de Sara : HI

--- Chiffrement (cle publique de Lina) : c = m^e mod n ---
  'H' : m =  72   c = 72^17 mod 3233 = 2369
  'I' : m =  73   c = 73^17 mod 3233 = 2976

Sur le reseau (ce que voit un espion) :
  2369 2976

--- Dechiffrement (cle privee de Lina) : m = c^d mod n ---
  c = 2369 : m = 2369^2753 mod 3233 = 72 -> 'H'
  c = 2976 : m = 2976^2753 mod 3233 = 73 -> 'I'

Lina lit : HI
Verification : message retrouve.
```

## Méthode

### Génération des clés

- `n = p * q`
- `phi(n) = (p - 1) * (q - 1)`
- `e` est choisi (ou saisi) tel que `pgcd(e, phi(n)) = 1`.
- `d` est l'inverse de `e` modulo `phi(n)` (`e * d ≡ 1 (mod phi(n))`),
  calculé avec l'**algorithme d'Euclide étendu** (`egcd`), qui trouve
  des entiers `x` et `y` tels que `e*x + phi(n)*y = pgcd(e, phi(n))`.
  Comme `pgcd(e, phi(n)) = 1`, `x` est l'inverse de `e` modulo
  `phi(n)` (ramené dans `[0, phi(n)[`).
- La **clé publique** est `(e, n)` : tout le monde peut l'utiliser pour
  chiffrer un message à destination de Lina.
- La **clé privée** est `(d, n)` : elle seule permet de déchiffrer, et
  Lina ne doit jamais la révéler.

### Chiffrement / déchiffrement

Chaque caractère du message est converti en son code ASCII `m`, puis :

```
chiffrement   : c = m^e mod n
dechiffrement : m = c^d mod n
```

Le calcul `x^y mod n` est fait avec l'**exponentiation rapide**
(`mod_pow`, exponentiation par carrés successifs) : l'exposant est
parcouru bit par bit (du moins significatif au plus significatif), la
base est élevée au carré à chaque étape, et on multiplie le résultat
par la base courante seulement quand le bit vaut 1. Cela évite de
calculer `m^e` directement, ce qui serait bien trop grand, et reste
rapide même pour de grands exposants. Avec l'option `-v`, chaque étape
de ce calcul est affichée (exposant en binaire, bit traité, mise à
jour du résultat et de la base).

### Pourquoi c'est sûr (dans l'idée)

Un espion qui intercepte les nombres chiffrés et connaît la clé
publique `(e, n)` ne peut pas retrouver facilement `d` : il lui
faudrait factoriser `n` en `p * q` pour reconstruire `phi(n)`, ce qui
est très difficile quand `p` et `q` sont de grands nombres premiers.
Dans ce TP, `p` et `q` sont volontairement petits (< 65536) pour que
les calculs restent rapides et compréhensibles, mais cela rend aussi
`n` facile à factoriser : c'est exactement le principe utilisé dans le
challenge « casser RSA » avec la clé publique seule.

## Limites connues

- `p`, `q` et les calculs intermédiaires utilisent des entiers 64 bits
  (`unsigned long long`) ; `p` et `q` sont donc limités à 65535 pour
  éviter tout dépassement de capacité lors du calcul de `n * n` dans
  `mod_pow`.
- Le message est limité à 255 caractères (`char msg[256]`).
- Chaque caractère est chiffré indépendamment (pas de bloc, pas de
  padding) : c'est une version pédagogique de RSA, pas une
  implémentation sûre pour un usage réel.
