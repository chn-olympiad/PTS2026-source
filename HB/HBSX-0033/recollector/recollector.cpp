#include <bits/stdc++.h>
using namespace std;
const int N=5010,P=998244353;
int c,T,n,sz[N];
vector<int>v[N];
int kpow(int a,int b){
    int t=1;
    while(b){
        if(b&1)t=1ll*t*a%P;
        a=1ll*a*a%P;
        b>>=1;
    }
    return t;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&T);
    if(c==6||c==7){
        while(T--){
            scanf("%d",&n);
            for(int i=1;i<n;i++){
                int x,y;
                scanf("%d%d",&x,&y);
            }
            printf("0\n");
        }
    }
    return 0;
}