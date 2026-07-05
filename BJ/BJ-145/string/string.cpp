#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=53,K=2e3+10,M=N<<1;
ll c,t,n,k,q,F,h[N],w[N];
bitset<K> f[N][N][2]; char s[N];
void dfs(ll i,ll j,ll g,ll m){
    g|=j>=n,m+=min(j,n-1)+(c>6)*(i-j);
    if(m>k) return;
    if(f[i][j][g][m]) return;
    f[i][j][g][m]=1;
    if(m==k){
        if(i<q) for(ll k=1;k<=i;k++)
        w[k]=h[k]; return;
    }
    dfs(i+1,j+1,g,m),dfs(i+1,0,g,m);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%lld%lld",&c,&t);
    while(t--){
        scanf("%lld%lld",&n,&k);
        if(c<4) scanf("%s",s);
        else scanf("%s",s+1),q=114514;
        for(ll i=0;i<=n;i++) s[i]-='0';
        if(c<4){
            bool F=1;
            for(ll i=n;i<16;i++){
                bool f=0;
                for(ll j=0;j<1<<i;j++){
                    ll p=0; bool q=0;
                    for(ll l=0;l<i&&p<=k;l++)
                    for(ll f=0;f+l<i;f++){
                        ll x=s[f],y=j>>l+f&1;
                        if(y>x) break;
                        else if(y==x){
                            if(f==n-1){q=1; break;}
                            else p++;
                        }else{p+=i-l-f; break;}
                    }
                    if(p==k&&q){
                        for(ll f=0;f<i;f++)
                        printf("%lld",j>>f&1);
                        f=1; break;
                    }
                }
                if(f){F=0; break;}
            }
            if(F) printf("Impossible");
        }else{
            for(ll i=1;i<=105;i++)
            for(ll j=1;j<=105;j++)
            for(ll k=0;k<2;k++) f[i][j][k]=0;
            F=0,dfs(1,0,0,0);
            if(!F) printf("Impossible");
            else for(ll i=1;i<=q;i++)
            printf("%lld ",ll(w[i]));
        }
        printf("\n");
    }
    return 0;
}
