#include <bits/stdc++.h>
using namespace std;
char pro[1005] = "night";
int main() {
    freopen("test.sh", "w", stdout);
    for(int i : {1, 2}) {
        printf("cp %s%d.in %s.in\n", pro, i, pro);
        printf("./%s\n", pro);
        // printf("diff %s%d.ans %s.out -wqs\n", pro, i, pro);
        printf("./spj %s.in %s.out %s%d.ans\n", pro, pro, pro, i);
    }
    return 0;
}