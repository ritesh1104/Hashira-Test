#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

long long baseToDecimal(const char *value, int base) {
    long long result = 0;
    for (int i = 0; value[i]; i++) {
        char ch = value[i];
        int digit;
        if (isdigit(ch)) digit = ch - '0';
        else if (isalpha(ch)) digit = 10 + (tolower(ch) - 'a');
        else continue;
        result = result * base + digit;
    }
    return result;
}

long long computeC(long long root) {
    return -(2 * root * root + root);
}

int main() {
    char buffer[10000];
    size_t len = fread(buffer, 1, sizeof(buffer)-1, stdin);
    buffer[len] = '\0';

    int n = 0, k = 0;
    char *pos = strstr(buffer, "\"n\"");
    if (pos) sscanf(pos, "\"n\": %d", &n);
    pos = strstr(buffer, "\"k\"");
    if (pos) sscanf(pos, "\"k\": %d", &k);

    printf("n = %d, k = %d\n", n, k);

    for (int i = 1; i <= n; i++) {
        char key[10];
        sprintf(key, "\"%d\"", i);
        char *entry = strstr(buffer, key);
        if (!entry) continue;

        int base;
        char value[500];
        if (sscanf(entry, "\"%*d\": { \"base\": \"%d\", \"value\": \"%[^\"]", &base, value) == 2) {
            long long root = baseToDecimal(value, base);
            long long c = computeC(root);
            printf("Root %d (base %d, value %s) => decimal %lld, c = %lld\n",
                   i, base, value, root, c);
        }
    }

    return 0;
}
