#include "common.h"

func_const check_string(const char *s) {
    static char* func_constants[] = {
        "c_e", "c_pi",
        "sin", "cos", "tg", "ctg",
        "ln", "log",
        "+", "-",
        "*", "/",
        "^", "`",
        "~", "#"
    };
    static int const_values[] = {
        C_E, C_PI, // "c_e", "c_pi",
        SIN, COS, TG, CTG, // "sin", "cos", "tg", "ctg",
        LN, LOG, // "ln", "log",
        ADD, SUB, // "+", "-",
        MULT, DIV, // "*", "/",
        POW, DIF, // "^", "`",
        ADD_INVERSE,  MULT_INVERSE // "~", "#"
    };

    for (int i = 0; i < 16; i++) {
        if (strcmp(s, func_constants[i]) == 0) {
            return const_values[i];
        }
    }
    return 0;
}

char *check_int(func_const s) {
    static char* func_constants[] = {
        "c_e", "c_pi",
        "sin", "cos", "tg", "ctg",
        "ln", "log",
        "+", "-",
        "*", "/",
        "^", "`",
        "~", "#"
    };
    static int const_values[] = {
        C_E, C_PI, // "c_e", "c_pi",
        SIN, COS, TG, CTG, // "sin", "cos", "tg", "ctg",
        LN, LOG, // "ln", "log",
        ADD, SUB, // "+", "-",
        MULT, DIV, // "*", "/",
        POW, DIF, // "^", "`",
        ADD_INVERSE,  MULT_INVERSE // "~", "#"
    };

    for (int i = 0; i < 16; i++) {
        if (s == const_values[i]) {
            return func_constants[i];
        }
    }
    return NULL;
}

node_type check_node_type(char *s) {
    func_const constant = check_string(s);
    if (constant > 200) return BINARY_FUNC_NODE;
    else if (constant > 100) return UNARY_FUNC_NODE;
    else if (constant > 0) return NUM_NODE;
    else {
        if (isdigit((unsigned char)s[0]) || s[0] == '.') {
            char *end;
            strtod(s, &end);
            if (end != s && *end == '\0') return NUM_NODE;
        }
        for (int i = 0; s[i] != 0; i++) {
            if (isalpha(s[i])) return VAR_NODE;
        }
        return NUM_NODE;
    }
}

