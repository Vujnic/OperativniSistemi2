#include "kernel/types.h"
#include "kernel/stat.h"
#include "user.h"

int main(int argc, char* argv[]){
    if(argc > 3){
        printf("Previse argumenata");
        exit();
    }
    if(symlink(argv[1], argv[2]) < 0){
        printf("Greska");
        exit();
    }
    exit();
}