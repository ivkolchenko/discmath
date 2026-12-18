#include "common.h"

int operator_priory(char *operator) {
    static char* operators[] = {
        "sin", "cos", "tg", "ctg",
        "ln", "log",
        "^", "`",
        "~", "#",
        "*", "/",
        "+", "-"
    };
    for (int i = 0; i < 14; i++)
        if (strcmp(operator, operators[i]) == 0) {
            if (i < 6) return 0;
            if (i < 7) return 1;
            if (i < 8) return 2;
            if (i < 10) return 3;
            if (i < 12) return 4;
            if (i < 14) return 5;
        }
    return 6;
}

static bool move_token(PointerStack *from, PointerStack *to) {
    if (!pstack_push(to, pstack_top(from))) return false;
    pstack_pop(from);
    return true;
}

static bool operator_push(PointerStack *operators_stack, PointerStack *result, char *operator) {
    //Перемещаем в результат все операторы с более высоким приоритетом
    while (!pstack_empty(operators_stack) &&
            operator_priory(operator) >= operator_priory(pstack_top(operators_stack))) {
        if (!move_token(operators_stack, result)) return false;
    }

    //Закидываем в стэк операторов токен
    return pstack_push(operators_stack, operator);
}

static bool buffer_end(PointerStack *operators_stack, PointerStack *result, StringBuffer *buffer,
                       bool *expect_operand) {
    char *buffer_result = buffer_stop(buffer);
    if (buffer_result == NULL) return false;
    func_const token = check_string(buffer_result);
    *expect_operand = token > 100;
    bool pushed;
    if (token > 100)
        pushed = operator_push(operators_stack, result, buffer_result);
    else {
        if (token == 0 && check_node_type(buffer_result) == NUM_NODE) {
            char *end;
            strtod(buffer_result, &end);
            if (end == buffer_result || *end != '\0') {
                free(buffer_result);
                return false;
            }
        }
        pushed = pstack_push(result, buffer_result);
    }
    if (!pushed) free(buffer_result);
    return pushed;
}

static bool is_exponent_sign(const StringBuffer *buffer, unsigned char token, unsigned char next) {
    if ((token != '+' && token != '-') || buffer->len < 2 || !isdigit(next))
        return false;
    char last = buffer->string[buffer->len - 1];
    unsigned char first = (unsigned char)buffer->string[0];
    return (last == 'e' || last == 'E') && (isdigit(first) || first == '.');
}

PointerStack postfix_form_transformation(const char *expression) {
    PointerStack operators_stack;
    pstack_init(&operators_stack);

    PointerStack result;
    pstack_init(&result);

    bool active_buffer = false;
    bool expect_operand = true;
    StringBuffer buffer;
    buffer_init(&buffer);
    for (int i = 0; expression[i] != '\0'; i++) {
        unsigned char token = (unsigned char)expression[i];

        //Обрабатываем буквы и цифры
        if (isalnum(token) || token == '_' || token == '.' ||
            (active_buffer && is_exponent_sign(&buffer, token, (unsigned char)expression[i + 1]))) {
            if (!buffer_push(&buffer, (char)token)) {
                buffer_clear(&buffer);
                pstack_clear(&operators_stack);
                pstack_clear(&result);
                return result;
            }
            active_buffer = true;
        }

        //Обрабатываем опреаторы
        else {
            //Закидываем буфер в результат
            if (active_buffer) {
                active_buffer = false;
                if (!buffer_end(&operators_stack, &result, &buffer, &expect_operand)) {
                    buffer_clear(&buffer);
                    pstack_clear(&operators_stack);
                    pstack_clear(&result);
                    return result;
                }
            }

            if (isspace(token)) continue;

            //Перемещаем все операторы до открывающей скобки в результат
            if (token == ')') {
                while (!pstack_empty(&operators_stack) && strcmp(pstack_top(&operators_stack), "(") != 0) {
                    if (!move_token(&operators_stack, &result)) {
                        buffer_clear(&buffer);
                        pstack_clear(&operators_stack);
                        pstack_clear(&result);
                        return result;
                    }
                }

                if (pstack_empty(&operators_stack)) {
                    buffer_clear(&buffer);
                    pstack_clear(&operators_stack);
                    pstack_clear(&result);
                    return result;
                }
                free(pstack_pop(&operators_stack));
                expect_operand = false;
            }

            else {
                if (token == '+' && expect_operand) continue;
                char symbol[] = {token == '-' && expect_operand ? '~' : (char)token, '\0'};
                if (token != '(' && check_string(symbol) == 0) {
                    buffer_clear(&buffer);
                    pstack_clear(&operators_stack);
                    pstack_clear(&result);
                    return result;
                }
                char *operator = malloc(sizeof symbol);
                if (operator == NULL) {
                    buffer_clear(&buffer);
                    pstack_clear(&operators_stack);
                    pstack_clear(&result);
                    return result;
                }
                memcpy(operator, symbol, sizeof symbol);
                bool push_directly = token == '(' || (expect_operand && (symbol[0] == '~' || symbol[0] == '#'));
                bool pushed = push_directly ? pstack_push(&operators_stack, operator)
                                            : operator_push(&operators_stack, &result, operator);
                if (!pushed) {
                    free(operator);
                    buffer_clear(&buffer);
                    pstack_clear(&operators_stack);
                    pstack_clear(&result);
                    return result;
                }
                expect_operand = true;
            }
        }
    }
    if (active_buffer && !buffer_end(&operators_stack, &result, &buffer, &expect_operand)) {
        buffer_clear(&buffer);
        pstack_clear(&operators_stack);
        pstack_clear(&result);
        return result;
    }
    //Закидываем все оставщиеся операторы в результат
    while (!pstack_empty(&operators_stack)) {
        if (strcmp(pstack_top(&operators_stack), "(") == 0) {
            buffer_clear(&buffer);
            pstack_clear(&operators_stack);
            pstack_clear(&result);
            return result;
        }
        if (!move_token(&operators_stack, &result)) {
            buffer_clear(&buffer);
            pstack_clear(&operators_stack);
            pstack_clear(&result);
            return result;
        }
    }

    pstack_clear(&operators_stack);
    return result;


}
