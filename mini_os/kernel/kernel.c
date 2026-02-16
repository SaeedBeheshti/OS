#include "kernel.h"
#include "../tty/terminal.h"
#include "../libc/stdio.h"

typedef struct {
    const char* s;
    int error;
} parser_t;

static int is_space(char c) {
    return c == ' ' || c == '\t';
}

static void skip_spaces(parser_t* p) {
    while (is_space(*p->s)) {
        p->s++;
    }
}

static int str_eq(const char* a, const char* b) {
    while (*a && *b) {
        if (*a != *b) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == *b;
}

static int parse_expr(parser_t* p);

static int parse_number(parser_t* p) {
    int value = 0;
    int has_digits = 0;

    skip_spaces(p);
    while (*p->s >= '0' && *p->s <= '9') {
        has_digits = 1;
        value = (value * 10) + (*p->s - '0');
        p->s++;
    }

    if (!has_digits) {
        p->error = 1;
        return 0;
    }

    return value;
}

static int parse_factor(parser_t* p) {
    int sign = 1;
    int value;

    skip_spaces(p);

    while (*p->s == '+' || *p->s == '-') {
        if (*p->s == '-') {
            sign = -sign;
        }
        p->s++;
        skip_spaces(p);
    }

    if (*p->s == '(') {
        p->s++;
        value = parse_expr(p);
        skip_spaces(p);
        if (*p->s != ')') {
            p->error = 1;
            return 0;
        }
        p->s++;
        return sign * value;
    }

    value = parse_number(p);
    return sign * value;
}

static int parse_term(parser_t* p) {
    int value = parse_factor(p);

    while (!p->error) {
        int rhs;
        char op;

        skip_spaces(p);
        op = *p->s;
        if (op != '*' && op != '/') {
            break;
        }
        p->s++;

        rhs = parse_factor(p);
        if (p->error) {
            return 0;
        }

        if (op == '*') {
            value *= rhs;
        } else {
            if (rhs == 0) {
                p->error = 2;
                return 0;
            }
            value /= rhs;
        }
    }

    return value;
}

static int parse_expr(parser_t* p) {
    int value = parse_term(p);

    while (!p->error) {
        int rhs;
        char op;

        skip_spaces(p);
        op = *p->s;
        if (op != '+' && op != '-') {
            break;
        }
        p->s++;

        rhs = parse_term(p);
        if (p->error) {
            return 0;
        }

        if (op == '+') {
            value += rhs;
        } else {
            value -= rhs;
        }
    }

    return value;
}

static int evaluate_expression(const char* input, int* out_result, int* out_error) {
    parser_t p;

    p.s = input;
    p.error = 0;

    *out_result = parse_expr(&p);
    skip_spaces(&p);

    if (p.error != 0 || *p.s != '\0') {
        *out_error = p.error == 2 ? 2 : 1;
        return 0;
    }

    *out_error = 0;
    return 1;
}

void kernel_main(void) {
    char input[64];

    clear_screen();
    print("MiniOS Calculator\n");
    print("Press Enter to calculate.\n");
    print("Examples: 1+2, 10+2*3, (8-2)/3\n");
    print("Type 'exit' to halt\n\n");

    while (1) {
        int result;
        int error;

        print("calc> ");
        readline(input, (int)(sizeof(input) / sizeof(input[0])));

        if (input[0] == '\0') {
            continue;
        }

        if (str_eq(input, "exit")) {
            print("System halted.\n");
            while (1) {
                __asm__ volatile("hlt");
            }
        }

        if (!evaluate_expression(input, &result, &error)) {
            if (error == 2) {
                print("Error: divide by zero\n");
            } else {
                print("Invalid expression\n");
            }
            continue;
        }

        print("Result: ");
        print_int(result);
        print("\n");
    }
}
