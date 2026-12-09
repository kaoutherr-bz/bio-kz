#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long long u64;
typedef long long i64;


static int is_prime(u64 x) {
    if (x < 2) return 0;
    if (x < 4) return 1;
    if (x % 2 == 0) return 0;
    for (u64 i = 3; i * i <= x; i += 2)
        if (x % i == 0) return 0;
    return 1;
}

static u64 gcd(u64 a, u64 b) {
    while (b != 0) {
        u64 t = a % b;
        a = b;
        b = t;
    }
    return a;
}


static i64 egcd(i64 a, i64 b, i64 *x, i64 *y) {
    if (b == 0) {
        *x = 1;
        *y = 0;
        return a;
    }
    i64 x1, y1;
    i64 g = egcd(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

static u64 mod_inverse(u64 e, u64 phi) {
    i64 x, y;
    egcd((i64)e, (i64)phi, &x, &y);
    i64 r = x % (i64)phi;
    if (r < 0) r += (i64)phi;
    return (u64)r;
}

static void print_binary(u64 v) {
    char buf[65];
    int len = 0;
    if (v == 0) buf[len++] = '0';
    while (v > 0) {
        buf[len++] = (char)('0' + (v & 1));
        v >>= 1;
    }
    for (int i = len - 1; i >= 0; i--) putchar(buf[i]);
}


static u64 mod_pow(u64 base, u64 exp, u64 mod, int verbose) {
    u64 result = 1;
    base %= mod;
    if (verbose) {
        printf("      exposant %llu = ", exp);
        print_binary(exp);
        printf(" en binaire\n");
    }
    while (exp > 0) {
        int bit = (int)(exp & 1);
        if (verbose) printf("      bit %d : ", bit);
        if (bit) {
            u64 r = (result * base) % mod;
            if (verbose) printf("resultat = %llu x %llu mod %llu = %llu ; ", result, base, mod, r);
            result = r;
        } else if (verbose) {
            printf("pas de multiplication ; ");
        }
        u64 sq = (base * base) % mod;
        if (verbose) printf("base = %llu^2 mod %llu = %llu\n", base, mod, sq);
        base = sq;
        exp >>= 1;
    }
    return result;
}


static int read_u64(const char *prompt, u64 *out) {
    char line[128];
    printf("%s", prompt);
    if (!fgets(line, sizeof line, stdin)) return 0;
    char *end;
    unsigned long long v = strtoull(line, &end, 10);
    if (end == line) return 0;
    *out = v;
    return 1;
}

int main(int argc, char **argv) {
    int verbose = (argc > 1 && strcmp(argv[1], "-v") == 0);

    printf("=== RSA : Sara envoie un message chiffre a Lina ===\n\n");
    printf("Cles de Lina (la destinataire)\n");

    u64 p, q, e;
    if (!read_u64("  p (nombre premier) : ", &p) ||
        !read_u64("  q (nombre premier) : ", &q) ||
        !read_u64("  e (exposant public) : ", &e)) {
        fprintf(stderr, "Entree invalide.\n");
        return 1;
    }
    if (!is_prime(p)) { fprintf(stderr, "Erreur : p = %llu n'est pas premier.\n", p); return 1; }
    if (!is_prime(q)) { fprintf(stderr, "Erreur : q = %llu n'est pas premier.\n", q); return 1; }
    if (p == q) { fprintf(stderr, "Erreur : p et q doivent etre differents.\n"); return 1; }
    if (p > 65535 || q > 65535) { fprintf(stderr, "Erreur : p et q doivent etre inferieurs a 65536.\n"); return 1; }

    u64 n = p * q;
    u64 phi = (p - 1) * (q - 1);
    if (n <= 255) { fprintf(stderr, "Erreur : n = %llu est trop petit, il faut n > 255.\n", n); return 1; }
    if (e < 3 || e >= phi) { fprintf(stderr, "Erreur : il faut 3 <= e < phi(n) = %llu.\n", phi); return 1; }
    u64 g = gcd(e, phi);
    if (g != 1) { fprintf(stderr, "Erreur : pgcd(e, phi) = %llu, e doit etre premier avec phi(n).\n", g); return 1; }

    u64 d = mod_inverse(e, phi);

    printf("\n--- Generation des cles ---\n");
    printf("n = p x q = %llu x %llu = %llu\n", p, q, n);
    printf("phi(n) = (p-1)(q-1) = %llu x %llu = %llu\n", p - 1, q - 1, phi);
    printf("pgcd(e, phi(n)) = 1  (ok)\n");
    printf("d = e^-1 mod phi(n) = %llu   (verif : %llu x %llu mod %llu = %llu)\n",
           d, e, d, phi, (e * d) % phi);
    printf("Cle publique de Lina : (e = %llu, n = %llu)\n", e, n);
    printf("Cle privee de Lina   : (d = %llu, n = %llu)\n", d, n);

    char msg[256];
    printf("\nMessage de Sara : ");
    if (!fgets(msg, sizeof msg, stdin)) return 1;
    msg[strcspn(msg, "\r\n")] = '\0';
    size_t len = strlen(msg);
    if (len == 0) { fprintf(stderr, "Message vide.\n"); return 1; }

    u64 cipher[256];

    printf("\n--- Chiffrement (cle publique de Lina) : c = m^e mod n ---\n");
    for (size_t i = 0; i < len; i++) {
        u64 m = (unsigned char)msg[i];
        if (verbose) printf("  '%c' -> code %llu\n", msg[i], m);
        cipher[i] = mod_pow(m, e, n, verbose);
        printf("  '%c' : m = %3llu   c = %llu^%llu mod %llu = %llu\n",
               msg[i], m, m, e, n, cipher[i]);
    }

    printf("\nSur le reseau (ce que voit un espion) :\n  ");
    for (size_t i = 0; i < len; i++) printf("%llu ", cipher[i]);
    printf("\n");

    char plain[256];
    printf("\n--- Dechiffrement (cle privee de Lina) : m = c^d mod n ---\n");
    for (size_t i = 0; i < len; i++) {
        if (verbose) printf("  c = %llu\n", cipher[i]);
        u64 m = mod_pow(cipher[i], d, n, verbose);
        plain[i] = (char)m;
        printf("  c = %llu : m = %llu^%llu mod %llu = %llu -> '%c'\n",
               cipher[i], cipher[i], d, n, m, (char)m);
    }
    plain[len] = '\0';

    printf("\nLina lit : %s\n", plain);
    printf("%s\n", strcmp(plain, msg) == 0 ? "Verification : message retrouve." : "ERREUR : message different.");
    return 0;
}
