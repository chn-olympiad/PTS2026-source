#include <bits/stdc++.h>
using namespace std;
int main() {
    int c = 0;
    while(1) {
        system("./data && ./test && ./bf");
        if(system("./spj night.in night.out test.out")) {
            printf("#%d : WA\n", ++c), exit(0);
        }
        printf("#%d : AC\n", ++c);
    }
    return 0;
}