#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
int n,m,arr[100005],brr[100005];
void solve(){
    scanf("%d%d",&n,&m);int zyltql=0,lzqtql=0;
    for (int i=1;i<=n;++i){scanf("%d",arr+i);zyltql^=arr[i];}
    for (int i=1;i<=m;++i){scanf("%d",brr+i);lzqtql^=brr[i];}
    if (zyltql^lzqtql){puts("No");return;}
    puts("Yes");
    for (int candybartql=1;candybartql<=n-m;++candybartql){putchar('1');putchar(" \n"[candybartql==n-m]);}
    if (n==m){putchar('\n');}
    return;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;scanf("%d%d",&c,&T);++T;while (--T){solve();}
    return 0;
}
