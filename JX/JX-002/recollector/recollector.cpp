#include<bits/stdc++.h>
using namespace std;
const int N=1503,M=998244353;
int t,n,u,v,res;
int head[N],Next[N<<1],ver[N<<1],tot;
bool tmp;
vector<int> kid[N];
int qpow(int a,int b){
    long long res=1,d=a%M;
    for(;b;b>>=1){
        if(b&1)res=res*d%M;
        d=d*d%M;
    }
    return res;
}
void add(int u,int v){
    ver[++tot]=v;
    Next[tot]=head[u]; head[u]=tot;
}
void dfs(int u,int f){
    for(int i=head[u];i;i=Next[i]){
        int y=ver[i];
        if(y==f)continue;
        kid[u].push_back(y);
        dfs(y,u);
    }
}
int wc[N],len[N],lig[N],p[N];
void calc(int u,int f){
    for(int i=head[u];i;i=Next[i]){
        int y=ver[i];
        if(y==f)continue;
        lig[y]+=lig[u];
        calc(y,u);
    }
}
void solve(int u,int f){
    p[u]=len[u]=1;
    if(wc[u]){
        solve(wc[u],u);
        len[u]+=len[wc[u]];
        p[u]=1ll*p[u]*p[wc[u]]%M;
    }
    else return ;
    int al=len[wc[u]],tl=len[wc[u]];
    for(int i=head[u];i;i=Next[i]){
        int y=ver[i];
        if(y==f||y==wc[u])continue;
        solve(y,u);
        p[u]=1ll*p[u]*p[y]%M;
        tl+=len[y];
        lig[y]=1;
    }
    p[u]=1ll*qpow(tl,M-2)*al%M*p[u]%M;
}
void div(int k){
    if(k>n){
        for(int i=1;i<=n;i++)lig[i]=0;
        solve(1,0);
        if(p[1]){
            calc(1,0);
            for(int i=1;i<=n;i++)res=(res+1ll*p[1]*lig[i]%M)%M;
        }
        return ;
    }
    if(!kid[k].size())div(k+1);
    else{
        for(int i=0;i<kid[k].size();i++){
            wc[k]=kid[k][i];
            div(k+1);
        }
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>t>>t;
    while(t--){
        cin>>n;
        tot=res=0;
        tmp=1;
        for(int i=1;i<=n;i++)head[i]=0,kid[i].clear();
        for(int i=1;i<n;i++){
            cin>>u>>v;
            tmp&=(u==i&&v==i+1);
            add(u,v),add(v,u);
        }
        if(tmp){
            cout<<"0\n";
            continue;
        }
        dfs(1,0);
        for(int i=1;i<=n;i++)wc[i]=0;
        div(1);
        cout<<res<<"\n";
    }
    return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/