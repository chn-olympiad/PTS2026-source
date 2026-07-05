#include<bits/stdc++.h>
using namespace std;
int main(){
    system("g++ night.cpp -O2 && g++ bf.cpp -o bf -O2 && g++ gen.cpp -o gen -O2");
    int t=0;
    while(1){
        printf("%d\n",++t);
        system("./gen > data.in && ./a.out < data.in > data.out && ./bf < data.in > data.ans");
        if(system("diff -Zq data.out data.ans")) return puts("WA"),0;
        puts("AC");
    }
}