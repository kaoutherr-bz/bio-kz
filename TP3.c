#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef unsigned long long u64;
typedef long long i64;

#define MAX_N 4294967295ULL
#define MAX_ITEMS 256

static int verbose = 0;
static int coding = 0;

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

static u64 mod_pow(u64 base, u64 exp, u64 mod) {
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

static int read_line(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, (int)size, stdin)) return 0;
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

static int read_u64(const char *prompt, u64 *out) {
    char line[128];
    if (!read_line(prompt, line, sizeof line)) return 0;
    char *end;
    unsigned long long v = strtoull(line, &end, 10);
    if (end == line) return 0;
    *out = v;
    return 1;
}

static size_t parse_numbers(const char *line, u64 *out, size_t max) {
    size_t count = 0;
    const char *s = line;
    while (*s != '\0' && count < max) {
        while (*s != '\0' && !isdigit((unsigned char)*s)) s++;
        if (*s == '\0') break;
        char *end;
        out[count++] = strtoull(s, &end, 10);
        s = end;
    }
    return count;
}

static u64 min_modulus(void) {
    return coding == 0 ? 256 : 27;
}

static int check_modulus(u64 n) {
    if (n < min_modulus()) {
        fprintf(stderr, "Erreur : n = %llu est trop petit, il faut n >= %llu avec ce codage.\n", n, min_modulus());
        return 0;
    }
    if (n > MAX_N) {
        fprintf(stderr, "Erreur : n doit etre inferieur a 2^32 dans cette version.\n");
        return 0;
    }
    return 1;
}

static int encode_char(char ch, u64 *m) {
    if (coding == 0) {
        *m = (unsigned char)ch;
        return 1;
    }
    if (!isalpha((unsigned char)ch)) return 0;
    int k = toupper((unsigned char)ch) - 'A';
    *m = (u64)(coding == 1 ? k : k + 1);
    return 1;
}

static char decode_value(u64 m) {
    if (coding == 0) return (m >= 32 && m <= 255) ? (char)m : '?';
    if (coding == 1) return m < 26 ? (char)('A' + m) : '?';
    return (m >= 1 && m <= 26) ? (char)('A' + m - 1) : '?';
}

static const char *coding_name(void) {
    if (coding == 0) return "texte (code ASCII)";
    if (coding == 1) return "lettres A = 0 ... Z = 25";
    return "lettres A = 1 ... Z = 26";
}

static int make_keys(u64 p, u64 q, u64 e, u64 *n, u64 *phi, u64 *d) {
    if (!is_prime(p)) { fprintf(stderr, "Erreur : p = %llu n'est pas premier.\n", p); return 0; }
    if (!is_prime(q)) { fprintf(stderr, "Erreur : q = %llu n'est pas premier.\n", q); return 0; }
    if (p == q) { fprintf(stderr, "Erreur : p et q doivent etre differents.\n"); return 0; }
    if (p > 65535 || q > 65535) { fprintf(stderr, "Erreur : p et q doivent etre inferieurs a 65536.\n"); return 0; }
    *n = p * q;
    *phi = (p - 1) * (q - 1);
    if (e < 3 || e >= *phi) { fprintf(stderr, "Erreur : il faut 3 <= e < phi(n) = %llu.\n", *phi); return 0; }
    u64 g = gcd(e, *phi);
    if (g != 1) { fprintf(stderr, "Erreur : pgcd(e, phi) = %llu, e doit etre premier avec phi(n).\n", g); return 0; }
    *d = mod_inverse(e, *phi);
    return 1;
}

static void generate_keys(void) {
    u64 p, q, e, n, phi, d;
    if (!read_u64("  p (nombre premier) : ", &p) ||
        !read_u64("  q (nombre premier) : ", &q) ||
        !read_u64("  e (exposant public) : ", &e)) {
        fprintf(stderr, "Entree invalide.\n");
        return;
    }
    if (!make_keys(p, q, e, &n, &phi, &d)) return;
    printf("\n--- Generation des cles ---\n");
    printf("n = p x q = %llu x %llu = %llu\n", p, q, n);
    printf("phi(n) = (p-1)(q-1) = %llu x %llu = %llu\n", p - 1, q - 1, phi);
    printf("pgcd(e, phi(n)) = 1  (ok)\n");
    printf("d = e^-1 mod phi(n) = %llu   (verif : %llu x %llu mod %llu = %llu)\n",
           d, e, d, phi, (e * d) % phi);
    printf("Cle publique : (e = %llu, n = %llu)\n", e, n);
    printf("Cle privee   : (d = %llu, n = %llu)\n", d, n);
}

static void encrypt_message(void) {
    u64 e, n;
    if (!read_u64("  e (exposant public) : ", &e) || !read_u64("  n : ", &n)) {
        fprintf(stderr, "Entree invalide.\n");
        return;
    }
    if (!check_modulus(n)) return;
    char msg[MAX_ITEMS];
    if (!read_line("  Message : ", msg, sizeof msg) || msg[0] == '\0') {
        fprintf(stderr, "Message vide.\n");
        return;
    }
    u64 cipher[MAX_ITEMS];
    size_t count = 0;
    printf("\n--- Chiffrement : c = m^e mod n ---\n");
    for (size_t i = 0; msg[i] != '\0'; i++) {
        u64 m;
        if (!encode_char(msg[i], &m)) continue;
        if (m >= n) {
            fprintf(stderr, "Erreur : le code %llu est superieur ou egal a n.\n", m);
            return;
        }
        if (verbose) printf("  '%c' -> code %llu\n", msg[i], m);
        cipher[count] = mod_pow(m, e, n);
        printf("  '%c' : m = %3llu   c = %llu^%llu mod %llu = %llu\n", msg[i], m, m, e, n, cipher[count]);
        count++;
    }
    if (count == 0) {
        fprintf(stderr, "Aucun caractere utilisable avec ce codage.\n");
        return;
    }
    printf("\nNombres chiffres :\n  ");
    for (size_t i = 0; i < count; i++) printf("%llu ", cipher[i]);
    printf("\n");
}

static void decrypt_list(u64 d, u64 n) {
    char line[2048];
    if (!read_line("  Nombres chiffres (separes par des espaces) : ", line, sizeof line)) return;
    u64 c[MAX_ITEMS];
    size_t count = parse_numbers(line, c, MAX_ITEMS);
    if (count == 0) {
        fprintf(stderr, "Aucun nombre saisi.\n");
        return;
    }
    u64 m[MAX_ITEMS];
    char text[MAX_ITEMS + 1];
    printf("\n--- Dechiffrement : m = c^d mod n ---\n");
    for (size_t i = 0; i < count; i++) {
        if (c[i] >= n) {
            fprintf(stderr, "Erreur : %llu est superieur ou egal a n = %llu.\n", c[i], n);
            return;
        }
        if (verbose) printf("  c = %llu\n", c[i]);
        m[i] = mod_pow(c[i], d, n);
        text[i] = decode_value(m[i]);
        printf("  c = %llu : m = %llu^%llu mod %llu = %llu -> '%c'\n", c[i], c[i], d, n, m[i], text[i]);
    }
    text[count] = '\0';
    printf("\nNombres obtenus (m) : ");
    for (size_t i = 0; i < count; i++) printf("%llu ", m[i]);
    printf("\nTexte obtenu (%s) : %s\n", coding_name(), text);
}

static void decrypt_with_private(void) {
    u64 d, n;
    if (!read_u64("  d (exposant prive) : ", &d) || !read_u64("  n : ", &n)) {
        fprintf(stderr, "Entree invalide.\n");
        return;
    }
    if (n < 2 || d < 1 || n > MAX_N) {
        fprintf(stderr, "Erreur : il faut d >= 1 et 2 <= n < 2^32.\n");
        return;
    }
    decrypt_list(d, n);
}

static int crack_key(u64 e, u64 n, u64 *d_out) {
    if (n < 6 || n > MAX_N) {
        fprintf(stderr, "Erreur : il faut 6 <= n < 2^32.\n");
        return 0;
    }
    u64 tries = 1, p = 0;
    if (n % 2 == 0) {
        p = 2;
    } else {
        for (u64 i = 3; i * i <= n; i += 2) {
            tries++;
            if (n % i == 0) {
                p = i;
                break;
            }
        }
    }
    if (p == 0) {
        fprintf(stderr, "Erreur : n = %llu est premier, impossible de le factoriser en p x q.\n", n);
        return 0;
    }
    u64 q = n / p;
    if (!is_prime(p) || !is_prime(q)) {
        fprintf(stderr, "Erreur : n = %llu n'est pas le produit de deux nombres premiers.\n", n);
        return 0;
    }
    if (p == q) {
        fprintf(stderr, "Erreur : n est le carre d'un nombre premier.\n");
        return 0;
    }
    u64 phi = (p - 1) * (q - 1);
    if (e < 2 || e >= phi || gcd(e, phi) != 1) {
        fprintf(stderr, "Erreur : e = %llu n'est pas valide pour phi(n) = %llu.\n", e, phi);
        return 0;
    }
    u64 d = mod_inverse(e, phi);
    printf("\n--- Detection de la cle privee ---\n");
    printf("Cle publique interceptee : (e = %llu, n = %llu)\n", e, n);
    printf("Division d'essai : %llu divise %llu apres %llu essais\n", p, n, tries);
    printf("p = %llu, q = n / p = %llu\n", p, q);
    printf("phi(n) = (p-1)(q-1) = %llu x %llu = %llu\n", p - 1, q - 1, phi);
    printf("d = e^-1 mod phi(n) = %llu   (verif : %llu x %llu mod %llu = %llu)\n",
           d, e, d, phi, (e * d) % phi);
    printf("Cle privee retrouvee : (d = %llu, n = %llu)\n", d, n);
    *d_out = d;
    return 1;
}

static void detect_key(void) {
    u64 e, n, d;
    if (!read_u64("  e (public) : ", &e) || !read_u64("  n (public) : ", &n)) {
        fprintf(stderr, "Entree invalide.\n");
        return;
    }
    crack_key(e, n, &d);
}

static void decrypt_with_public(void) {
    u64 e, n, d;
    if (!read_u64("  e (public) : ", &e) || !read_u64("  n (public) : ", &n)) {
        fprintf(stderr, "Entree invalide.\n");
        return;
    }
    if (!crack_key(e, n, &d)) return;
    decrypt_list(d, n);
}

static void choose_coding(void) {
    u64 c;
    printf("  1 : texte (code ASCII)\n  2 : lettres A = 0 ... Z = 25\n  3 : lettres A = 1 ... Z = 26\n");
    if (!read_u64("  Choix : ", &c) || c < 1 || c > 3) {
        fprintf(stderr, "Choix invalide.\n");
        return;
    }
    coding = (int)c - 1;
    printf("Codage actuel : %s\n", coding_name());
}

int main(int argc, char **argv) {
    verbose = (argc > 1 && strcmp(argv[1], "-v") == 0);
    for (;;) {
        printf("\n=== RSA ===  (codage : %s)\n", coding_name());
        printf("1. Generer une paire de cles (p, q, e)\n");
        printf("2. Chiffrer un message (e, n)\n");
        printf("3. Dechiffrer avec d et n\n");
        printf("4. Dechiffrer avec e et n (d calcule)\n");
        printf("5. Detecter la cle privee (e, n)\n");
        printf("6. Changer le codage\n");
        printf("0. Quitter\n");
        u64 choice;
        if (!read_u64("Choix : ", &choice)) break;
        printf("\n");
        switch (choice) {
            case 1: generate_keys(); break;
            case 2: encrypt_message(); break;
            case 3: decrypt_with_private(); break;
            case 4: decrypt_with_public(); break;
            case 5: detect_key(); break;
            case 6: choose_coding(); break;
            case 0: return 0;
            default: fprintf(stderr, "Choix invalide.\n");
        }
    }
    return 0;
}
