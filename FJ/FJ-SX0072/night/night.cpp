#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int MAXN=255;

ll a[MAXN],b[MAXN],tmp[MAXN];
int n,m;
bitset<MAXN> S;
bitset<MAXN> SS;

bool check(){
    int l=n+1,r=2*n;
    for(int i=l;i<=r;++i) tmp[i]=a[i-n];
    for(int i=1;i<=n-m;++i){
        if(S[i]){
            --l;
            tmp[l]=tmp[r]^tmp[r-1];
            r-=2;
        }else{
            ++r;
            tmp[r]=tmp[l]^tmp[l+1];
            l+=2;
        }
    }
    for(int i=1;i<=m;++i) if(tmp[l+i-1]!=b[i]) return 0;
    return 1;
}//

bool dfs(int i){
    if(i>n-m){
        if(check()){
            for(int i=1;i<=n-m;++i) SS[i]=S[i];
            return 1;
        }return 0;
    }
    S[i]=0;if(dfs(i+1)) return 1;
    S[i]=1;if(dfs(i+1)) return 1;
    return 0;
}//

void work(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;++i) scanf("%lld",&a[i]);
    for(int i=1;i<=m;++i) scanf("%lld",&b[i]);
    if(m==1){
        for(int i=2;i<=n;++i) a[1]^=a[i];
        if(a[1]!=b[1]){
            printf("NO\n");
            return ;
        }
        printf("YES\n");
        for(int i=1;i<=n-m;++i) printf("2 ");
        printf("\n");
    }
    if(!dfs(1)) printf("NO\n");
    else{
        printf("YES\n");
        for(int i=1;i<=n-m;++i) printf("%d ",1+(int)SS[i]);
        printf("\n");
    }
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    int c,T;
    scanf("%d%d",&c,&T);
    while(T--) work();
    return 0;
}
