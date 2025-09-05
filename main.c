#include <stdio.h>
#include <stdlib.h>
#include <string.h>


enum MathOperation {
    ADD,
    SUB,
    MUL,
    DIV,
    MOD,
    UNKNOWN
};

struct NeededParameters {
    double a;
    double b;
};

enum MathOperation get_operation(const char *op) {
    if (strcmp(op, "-add") == 0) return ADD;
    if (strcmp(op, "-sub") == 0) return SUB;
    if (strcmp(op, "-mul") == 0) return MUL;
    if (strcmp(op, "-div") == 0) return DIV;
    if (strcmp(op, "-mod") == 0) return MOD;
    return UNKNOWN;  
}


int validate_num_of_args(const int argc, const char *program_name) {
    if (argc != 4) {
        printf("Correct usage: %s -add|-sub|-mul|-div|-mod number1 number2\n", program_name);
        exit(EXIT_FAILURE);
    }

    return 0;
}


double prepare_operation(const enum MathOperation operation, struct NeededParameters param) {
    double result;

    switch (operation)
    {
    case ADD:
        result = param.a + param.b;    
        break;
    case SUB:
        result = param.a - param.b;    
        break;
    case MUL:
        result = param.a * param.b;    
        break;
    case DIV:
        if (param.b == 0) {
            perror("Dividing by 0 is not possible");
            // printf("Error: Dividing by 0 is not possible\n"); 
            exit(EXIT_FAILURE);
        }
        result = param.a / param.b;    
        break;
    case MOD:
        printf("Number 1 AND Number2 were converted into INT\n");
        result = (int)param.a % (int)param.b;    
        break;
    default:
        printf("Unknown Operation\n");
        return 1;
    }

    return result;
}

void parse_parameters(struct NeededParameters *np, char *argv[]) {
    np->a = atof(argv[2]);
    np->b = atof(argv[3]);
}

int main(int argc, char *argv[]) {  
    validate_num_of_args(argc, argv[0]);


    enum MathOperation operation = get_operation(argv[1]);
    struct NeededParameters params;

    
    parse_parameters(&params, argv);
    
    printf("Variables: %.3lf, %.3lf\n", params.a, params.b);
    

    printf("Result: %.1lf\n", prepare_operation(operation, params));

    return 0;
}