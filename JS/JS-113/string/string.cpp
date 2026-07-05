#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
int c,n,k,shu=0;
char s[205];
string shushushu;
bool cmp(int a,int l){
    string x="";
    for (int i=0;i<l;++i){x+=(((a>>i)&1)^48);}
    return x<shushushu;
}
int shushu(int x,int l,int r){
    ++r;
    return (x&((1<<r)-1))>>(l);
}
bool check(int a,int b,int l){
    bool nok=1;
    for (int i=0;i<=l-n;++i){
        if (shushu(b,i,i+n)==a){nok=0;break;}
    }
    if (nok){return 0;}
    int cnt=0;
    for (int L=0;L<l;++L){
        for (int R=L;R<l;++R){
            if (cmp(shushu(b,L,R),R-L+1)){if (++cnt>k){return 0;}}
        }
    }
    return cnt==k;
}
void solve(){
    scanf("%d%d%s",&n,&k,s+1);shushushu=string(s+1);
    shu=0;for (int i=0;i<n;++i){shu|=((s[i+1]^48)<<i);}
    for (int l=n;l<=15;++l){
        for (int i=0;i<(1<<l);++i){
            if (check(shu,i,l)){
                for (int x=0;x<l;++x){putchar(((i>>x)&1)^48);}putchar('\n');
                return;
            }
        }
    }
    puts("Impossible");
    return;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T;scanf("%d%d",&c,&T);++T;while (--T){solve();}
    return 0;
}
