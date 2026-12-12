# RSA en C (version pédagogique)

Programme en C qui montre l'algorithme RSA étape par étape, avec tous les calculs affichés. Il reprend les fonctions de l'interface CryptoBox.

## Fonctions du menu

| Choix | Action |
|-------|--------|
| 1 | Générer une paire de clés à partir de `p`, `q` et `e` : `n = p × q`, `φ(n) = (p−1)(q−1)`, `d = e⁻¹ mod φ(n)` (Euclide étendu), avec vérification `e × d mod φ(n) = 1` |
| 2 | Chiffrer un message avec la clé publique `(e, n)` : `c = m^e mod n` |
| 3 | Déchiffrer des nombres avec la clé privée `(d, n)` : `m = c^d mod n` |
| 4 | Déchiffrer avec `e` et `n` : `d` est calculé automatiquement en factorisant `n` |
| 5 | Détecter la clé privée à partir de la clé publique `(e, n)` : division d'essai, `p`, `q`, `φ(n)`, `d` |
| 6 | Changer le codage des lettres |
| 0 | Quitter |

L'exponentiation modulaire utilise la méthode *square-and-multiply*. L'option `-v` affiche le détail de chaque bit.

## Codage des lettres

- **Texte (code ASCII)** : chaque caractère est chiffré par son code (A = 65). Il faut `n ≥ 256`.
- **Lettres A = 0 … Z = 25** : utile pour les exercices de cours. Il faut `n ≥ 27`. Les caractères qui ne sont pas des lettres sont ignorés.
- **Lettres A = 1 … Z = 26** : même principe avec A = 1.

## Compiler et lancer

```bash
gcc -std=c99 -Wall -Wextra -o rsa rsa.c
./rsa        # calculs résumés
./rsa -v     # détail de l'exponentiation modulaire
```

Sans installer de compilateur, on peut coller `rsa.c` dans un compilateur en ligne (par exemple OnlineGDB ou Programiz).

## Exemple

Clé publique `(e = 13, n = 473)`, avec `n = 11 × 43` :

1. Choix `6`, puis `2` (lettres A = 0).
2. Choix `2` (chiffrer) avec `e = 13`, `n = 473` et le message `GESTE` : on obtient `436 97 244 149 97`.
3. Choix `4` (déchiffrer avec `e` et `n`) avec les mêmes nombres : le programme trouve `d = 97` et retrouve `6 4 18 19 4`, soit `GESTE`.

Attention : déchiffrer avec `d = 13` (la valeur de `e`) donne un résultat faux. Le déchiffrement demande toujours `d`, qui est ici l'inverse de 13 modulo 420.

## Limites

- Génération de clés : `p` et `q` doivent être premiers et inférieurs à 65536.
- Dans toutes les actions, `n` doit rester inférieur à 2^32 pour que les produits tiennent dans 64 bits.
- La détection de clé par division d'essai ne marche que pour de petits `n`. Avec des clés de 2048 bits, elle est hors de portée, et c'est ce qui fait la sécurité de RSA.
- C'est une démonstration pédagogique, **pas un chiffrement sûr** : de petits nombres et un chiffrement caractère par caractère se cassent facilement. En pratique, on utilise des clés de 2048 bits, du padding OAEP et du chiffrement hybride RSA + AES.
