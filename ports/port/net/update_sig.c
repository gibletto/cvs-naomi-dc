/*
 * update_sig.c  A release's package and its signature, checked against the maintainer's public key, which the build has
 * from port/dist/update_key.pub. The secret half is the maintainer's alone (tools/maint/update_sign.c), so a package
 * changed on GitHub doesn't pass
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "update_sig.h"

#ifdef CVSPRO_UPDATE_KEY_STR
#include "monocypher.h"

static int hex(const char* s, unsigned char* out, int n) {
    int i, hi, lo;
    for (i = 0; i < n; i++) {
        hi = s[2 * i], lo = s[2 * i + 1];
        hi = hi >= '0' && hi <= '9' ? hi - '0' : hi >= 'a' && hi <= 'f' ? hi - 'a' + 10 : hi >= 'A' && hi <= 'F' ? hi - 'A' + 10 : -1;
        lo = lo >= '0' && lo <= '9' ? lo - '0' : lo >= 'a' && lo <= 'f' ? lo - 'a' + 10 : lo >= 'A' && lo <= 'F' ? lo - 'A' + 10 : -1;
        if (hi < 0 || lo < 0) {
            return 0;
        }
        out[i] = (unsigned char)(hi << 4 | lo);
    }
    return 1;
}

/* what's signed: "cvspro-update", the package's name and its BLAKE2b-512, each after a newline */
int update_signed(const unsigned char* data, size_t n, const char* name, const char* sig_text) {
    unsigned char key[32], sig[64], hash[64], msg[200];
    int len;
    if (strlen(CVSPRO_UPDATE_KEY_STR) != 64 || !hex(CVSPRO_UPDATE_KEY_STR, key, 32) || strlen(sig_text) < 128 ||
        !hex(sig_text, sig, 64)) {
        return 0;
    }
    len = snprintf((char*)msg, sizeof msg - 64, "cvspro-update\n%s\n", name);
    if (len < 0 || len >= (int)sizeof msg - 64) {
        return 0;
    }
    crypto_blake2b(hash, 64, data, n);
    memcpy(msg + len, hash, 64);
    return crypto_eddsa_check(sig, key, msg, (size_t)len + 64) == 0;
}
#else
int update_signed(const unsigned char* data, size_t n, const char* name, const char* sig_text) {
    (void)data, (void)n, (void)name, (void)sig_text;
    return 0;
}
#endif

#define MOST_FILE (64 * 1024 * 1024)

/* the whole file and a 0 after it, or NULL */
static unsigned char* read_all(const char* path, size_t* n) {
    FILE* f = fopen(path, "rb");
    unsigned char* p = NULL;
    long len;
    if (f == NULL) {
        return NULL;
    }
    if (fseek(f, 0, SEEK_END) == 0 && (len = ftell(f)) >= 0 && len <= MOST_FILE && fseek(f, 0, SEEK_SET) == 0 &&
        (p = malloc((size_t)len + 1)) != NULL) {
        if (fread(p, 1, (size_t)len, f) == (size_t)len) {
            p[len] = 0;
            *n = (size_t)len;
        } else {
            free(p);
            p = NULL;
        }
    }
    fclose(f);
    return p;
}

int update_check_file(const char* package) {
    const char* name = strrchr(package, '/');
    char path[1024];
    unsigned char *data, *sig = NULL;
    size_t n = 0, nsig = 0;
    int result = 2;
    if (snprintf(path, sizeof path, "%s.sig", package) >= (int)sizeof path) {
        return 2;
    }
    data = read_all(package, &n);
    if (data != NULL && (sig = read_all(path, &nsig)) != NULL) {
        result = update_signed(data, n, name != NULL ? name + 1 : package, (char*)sig) ? 0 : 1;
    }
    free(data);
    free(sig);
    printf("%s: %s\n", package, result == 0 ? "good" : result == 1 ? "BAD" : "can't be read, or has no signature");
    return result;
}
