#include <bits/stdc++.h>
using namespace std;
int main() {
    int c = 0;
    while(true) {
        system("./data && ./test && ./bf");
        if(system("diff industry.out test.out > checker.log")) {
            printf("#%d : WA\n", ++c), exit(0);
        }
        printf("#%d : AC\n", ++c);
    }
    return 0;
}