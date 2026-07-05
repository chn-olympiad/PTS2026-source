#include<bits/stdc++.h>
using namespace std;
int main(){
    system("g++ gen.cpp -o gen && g++ grader.cpp perm.cpp -std=gnu++14 -O2 -static");
    int t=0;
    while(1){
        printf("%d\n",++t);
        system("./gen > 1.in && ./a.out < 1.in > 1.out");
        if(system("diff -Zq 1.out 1.ans")) return puts("WA"),0;
        puts("AC");
    }
}