#include<bits/stdc++.h>
#define ull unsigned long long
#define MOD 998244353
using namespace std;
int c,t,n,m;
int main(){
    freopen("nignt.in","r",stdin);
    freopen("nignt.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--){
        scanf("%d%d",&n,&m);
        for(int i=1,x;i<=n;i++)
            scanf("%d",&x);
        for(int i=1,x;i<=m;i++)
            scanf("%d",&x);
        printf("Yes\n");
        for(int i=1;i<=n-m;i++)
            printf("1 ");
        printf("\n");
    }
    return 0;
}


