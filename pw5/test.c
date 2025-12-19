#include <stdio.h>
#include <stdlib.h>

int main(void) {

    printf("PW5 tests\n\n");

    // exercice 1
    printf("ex1: test 1 - normal file (ex1.c)\n");
    system(".\\ex1 ex1.c");
    printf("\n");

    printf("ex1: test 2 - current directory (.)\n");
    system(".\\ex1 .");
    printf("\n");

    printf("ex1: test 3 - non existing path\n");
    system(".\\ex1 does_not_exist_12345");
    printf("\n");

    // exercice 2
    printf("ex2: test 1 - list current directory (.)\n");
    system(".\\ex2 .");
    printf("\n");

    printf("ex2: test 2 - list parent directory (..)\n");
    system(".\\ex2 ..");
    printf("\n");

    // make a small test directory with one visible and one hidden file
    printf("ex2: preparing test directory test_pw5_dir\n");
    system("mkdir test_pw5_dir >nul 2>&1");
    system("echo visible > test_pw5_dir\\visible.txt");
    system("echo hidden > test_pw5_dir\\.hidden.txt");

    printf("ex2: test 3 - directory with normal + hidden file\n");
    printf("(should only show visible.txt, not .hidden.txt)\n");
    system(".\\ex2 test_pw5_dir");
    printf("\n");

    printf("ex2: test 4 - pass a file instead of directory (ex2.c)\n");
    system(".\\ex2 ex2.c");
    printf("\n");

    // clean up
    printf("cleaning test directory...\n");
    system("rmdir /s /q test_pw5_dir >nul 2>&1");

    printf("\ntests done");
    return 0;
}
