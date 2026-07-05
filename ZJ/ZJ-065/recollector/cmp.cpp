#include<bits/stdc++.h>
#define ll long long
#define getchar getchar_unlocked
#define putchar putchar_unlocked
using namespace std;
namespace IO{
    inline ll read(){
        ll res=0;
        bool flg=true;
        char c=getchar();
        while(c<'0'||'9'<c){
            if(c=='-') flg=false;
            c=getchar();
        }
        while('0'<=c&&c<='9'){
            res=(res<<3)+(res<<1)+(c&15);
            c=getchar();
        }return flg?res:-res;
    }
    inline void print(ll num){
        if(num>9) print(num/10);
        putchar('0'+num%10);
        return;
    }
    inline void write(ll num){
        if(num<0) putchar('-'),num=-num;
        print(num);
        putchar('\n');
        return;
    }
}
using namespace IO;
const int M=998244353;
const int kMaxN=5e3+5;
int main(){
    if(system("diff -Bb recollector7.ans recollector.out")) puts("WA");
    else puts("AC");
    return 0;
}
