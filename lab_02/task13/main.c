#include "common.h"

int main() {

    char *input = nullptr;
    scanf("%ms", &input);

    int polynome = 0;
    bool primal_polys[256] = {};
    find_primal_polys(primal_polys);

    while (strcmp("stop", input) != 0) {
        if (strcmp("=", input) == 0) {
            scanf("%ms", &input);
            polynome = to_polynome(input);
            print_polynome(polynome);
        }

        else if (strcmp("+", input) == 0) {
            scanf("%ms", &input);
            polynome ^= to_polynome(input);
            print_polynome(polynome);
        }

        else if (strcmp("*", input) == 0) {
            scanf("%ms", &input);
            polynome = mult_polynome(to_polynome(input), polynome);
            printf("mod: ");
            scanf("%ms", &input);
            polynome = mod_polynome(polynome, to_polynome(input));
            print_polynome(polynome);
        }

        else if (strcmp("<", input) == 0) {
            printf("mod: ");
            scanf("%ms", &input);
            polynome = Euclid_alg(to_polynome(input), polynome, 0, 1);
            print_polynome(polynome);
        }

        else if (strcmp("/", input) == 0) {
            scanf("%ms", &input);
            polynome = del_polynome(polynome, to_polynome(input));
            print_polynome(polynome);
        }

        else if (strcmp("!", input) == 0) {
            for (int i = 1; i < 256; i += 2) {
                if (primal_polys[i]) {
                    print_polynome((1 << 8) + i);
                }
            }
        }

        scanf("%ms", &input);
    }
    free(input);
}
