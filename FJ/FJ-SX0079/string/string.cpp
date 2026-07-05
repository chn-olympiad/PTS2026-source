#include <bits/stdc++.h>
using namespace std;
const int N = 205;
int c,T;

int n,k;
char s[N];
void init(){
    scanf("%d%d",&n,&k);
    scanf("%s",s);
}
void work(){
    init();
    if(c > 3 && c < 7){
        if(k < ((n * (n + 1)) >> 1) - 1){
            printf("Impossible\n");
            return;
        }else{
            int l = k;
            l -= (n * (n + 1)) >> 1;
            ++l;
            printf("%s",s);
            for( ; l >= n - 1; l -= n - 1) putchar('0');
            for(int i = n - 1; i >= 1; i--){
                while(((i * (i + 1)) >> 1) <= l){
                    putchar('1');
                    for(int j = 0; j < i; j++) putchar('0');
                    l -= (i * (i + 1)) >> 1;
                }
            }
            putchar('\n');
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--) work();
}
// g++ /home/noilinux/FJ-SX0079/string/string.cpp -o /home/noilinux/FJ-SX0079/string/string -std=gnu++14 -O2 -static
// ./home/noilinux/FJ-SX0079/string/string