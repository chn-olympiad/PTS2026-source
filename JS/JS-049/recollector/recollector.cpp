#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2005,mod = 998244353;
int Inv[N];
int power(int a,int b){
    int ans=1;
    for(;b;b>>=1){
        if(b&1) ans=ans*a%mod;
        a=a*a%mod;
    }
    return ans;
}
int inv(int x){
    return power(x,mod-2);
}
int n;
vector<int> ver[N];
struct node{
    int val,p;
};
int a[N][N],s[N];
void dfs(int x,int fa){
    int c=0;
    s[x]=1;
    for(int y:ver[x]){
        if(y==fa) continue;
        dfs(y,x);
        s[x]+=s[y];
        c++;
    }
    if(c==0){
        a[x][1]=1;
        return;
    }
    for(int y:ver[x]){
        if(y==fa) continue;

    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    Inv[1]=1;
    for(int i=2;i<N;i++) Inv[i]=Inv[mod%i]*(mod-mod/i)%mod;
    int C,T;
    cin>>C>>T;
    while(T--){
        cin>>n;
        for(int i=1;i<=n;i++) ver[i].clear();
        for(int i=1,u,v;i<n;i++){
            cin>>u>>v;
            ver[u].push_back(v);
            ver[v].push_back(u);
        }

    }
    return 0;
}
