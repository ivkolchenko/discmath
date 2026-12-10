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

void operator_push(StrStack *operators_stack, StrStack *result, char *operator) {
    //Перемещаем в результат все операторы с более высоким приоритетом
    while (!strstack_empty(operators_stack) &&
            operator_priory(operator) >= operator_priory(strstack_top(operators_stack)))
        strstack_push(result, strstack_pop(operators_stack));

    //Закидываем в стэк операторов токен
    strstack_push(operators_stack, operator);
}

void buffer_end(StrStack *operators_stack, StrStack *result, StringBuffer *buffer) {
    char *buffer_result = buffer_stop(buffer);
    //Если > 100 - функция, если меньше - оператор
    if (check_string(buffer_result) > 100)
        operator_push(operators_stack, result, buffer_result);
    else
        strstack_push(result, buffer_result);
}

StrStack postfix_form_transformation(const char *expression) {
    StrStack operators_stack;
    strstack_init(&operators_stack);

    StrStack result;
    strstack_init(&result);

    bool active_buffer = false;
    StringBuffer buffer = {NULL, 0, 0};
    for (int i = 0; expression[i] != '\0'; i++) {
        char token = expression[i];

        //Если символ является пробелом - пропускаем
        if (isspace(token)) continue;

        //Обрабатываем буквы и цифры
        if (isalnum(token) || token == '_' || token == '.') {
            if (!active_buffer) {
                buffer_init(&buffer);
                active_buffer = true;
            }
            buffer_push(&buffer, token);
        }

        //Обрабатываем опреаторы
        else {
            //Закидываем буфер в результат
            if (active_buffer) {
                active_buffer = false;
                buffer_end(&operators_stack, &result, &buffer);
            }

            if (token == '(')
                strstack_push(&operators_stack, "(");

            //Перемещаем все операторы до открывающей скобки в результат
            else if (token == ')') {
                while (strcmp(strstack_top(&operators_stack), "(") != 0)
                    strstack_push(&result, strstack_pop(&operators_stack));

                strstack_pop(&operators_stack);
            }

            else {
                char *operator = calloc(2, sizeof(char));
                operator[0] = token;
                operator_push(&operators_stack, &result, operator);
            }
        }
    }
    if (active_buffer) {
        active_buffer = false;
        buffer_end(&operators_stack, &result, &buffer);
    }
    //Закидываем все оставщиеся операторы в результат
    while (!strstack_empty(&operators_stack))
        strstack_push(&result, strstack_pop(&operators_stack));

    strstack_clear(&operators_stack);
    return result;
}

TreeNode *find_node(TreeNode *cur_node) {
    while (!(cur_node->type < 3 && cur_node->left == NULL ||
        cur_node->type == BINARY_FUNC_NODE && cur_node->right == NULL)) {
        cur_node = cur_node->parent;
    }
    return cur_node;
}

TreeNode *add_node(TreeNode *cur_node, char *cur_value) {
    node_type type = check_node_type(cur_value);
    TreeNode *new_node = malloc(sizeof(TreeNode));
    if (new_node == NULL)
        return NULL;

    new_node->type = type;
    new_node->left = NULL;
    new_node->right = NULL;
    cur_node = find_node(cur_node);
    if (cur_node->left == NULL)
        cur_node->left = new_node;
    else
        cur_node->right = new_node;
    new_node->parent = cur_node;

    if (type == NUM_NODE) {
        if (strcmp(cur_value, "c_pi") == 0)
            new_node->value = M_PI;
        else if (strcmp(cur_value, "c_e") == 0)
            new_node->value = M_E;
        else
            new_node->value = atof(cur_value);
        free(cur_value);
    }
    else if (type == UNARY_FUNC_NODE || type == BINARY_FUNC_NODE) {
        new_node->func = check_string(cur_value);
        free(cur_value);
    }
    else
        new_node->var = cur_value;
    return new_node;
}


void create_tree(Tree *tree, char *expression) {
    StrStack postfix_stack = postfix_form_transformation(expression);
    TreeNode *main_node = malloc(sizeof(TreeNode));
    TreeNode *cur_node = main_node;
    tree->main_node = main_node;

    while (!strstack_empty(&postfix_stack)) {
        char *cur_value = strstack_pop(&postfix_stack);
        cur_node = add_node(cur_node, cur_value);
    }
    strstack_clear(&postfix_stack);
}