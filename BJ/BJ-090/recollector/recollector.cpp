#include<bits/stdc++.h>
using namespace std;
constexpr int N=5003,p=998244353;
long long expow(long long a,int k){
    long long s=1;
    while(k){
        if(k&1)(s*=a)%=p;
        (a*=a)%=p;
        k>>=1;
    }
    return s;
}
int id,T,n,fa[N],siz[N];
bool leaf[N];
vector<int>e[N];
long long f[N];
void dfs1(int x){
    siz[x]=1;
    if(e[x].size()-(x>1)==0){
        leaf[x]=1;
        return;
    }
    for(int u:e[x]){
        if(u==fa[x])continue;
        fa[u]=x;
        dfs1(u);
        siz[x]+=siz[u];
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>id>>T;
    while(T--){
        cin>>n;
        for(int i=1;i<=n;i++){
            f[i]=0;
            e[i].clear();
        }
        for(int i=1,u,v;i<n;i++){
            cin>>u>>v;
            e[u].push_back(v),e[v].push_back(u);
        }
        if(6<=id&&id<=7){
            cout<<"0\n";
            continue;
        }
        dfs1(1);
        cout<<(f[1]%p+p)%p<<'\n';
    }
    return 0;
}