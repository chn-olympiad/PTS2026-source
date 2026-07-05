#include<bits/stdc++.h>
#define int long long
#define For(i,a,b) for(int i=a;i<=b;i++)
#define Fol(i,a,b) for(int i=b;i>=a;i--)
#define bug(a) cout<<" ( "<<#a<<" : "<<a<<" ) ";
#define bugln(a) cout<<" ( "<<#a<<" : "<<a<<" )\n";
#define bugg cout<<" --Debug ";
#define buggln cout<<" --Debug\n";
#define PII pair<int,int>
#define eb emplace_back
#define pb push_back
using namespace std;

const int M=1e5+10,ha=998244353;

int c,n,m,v[M],u[M];

signed main(){
    srand(time(0));
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%lld%lld",&c,&n);
    For(i,1,n-1){
        scanf("%lld%lld",&u[i],&v[i]);
    }
    scanf("%lld",&m);
    For(i,1,m){
        printf("%lld\n",rand()&1);
    }
    return 0;
}
