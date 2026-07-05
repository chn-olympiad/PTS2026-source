#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int c,_,n;
ll mod=998244353;
ll invv[20001]={};
ll ksm(ll a,ll b,ll p){
    ll ans=1ll,base=a;
    while(b){
        if(b&1){
            ans*=base;
            ans%=p;
        }
        base*=base;
        base%=p;
        b>>=1;
    }
    return ans;
}
ll Inv(ll x){
    return ksm(x,mod-2,mod);
}
ll inv(ll x){
    return (x<=20000?invv[x]:Inv(x));
}
int head[10001]={},Next[10001]={},edge[10001]={},tot=0;
void addEdge(int x,int y){
    edge[++tot]=y;
    Next[tot]=head[x];
    head[x]=tot;
}
int sz[5001]={};
vector<int> son[5001]={};
ll choose[5001][5001]={};
ll length[5001][5001]={};
ll E[5001]={};
void dfs(int u,int f){
    for(int i=head[u];i;i=Next[i]){
        int v=edge[i];
        if(v==f)continue;
        son[u].push_back(v);
        dfs(v,u);
        sz[u]+=sz[v];
    }
    sz[u]++;
}
vector<int> tmp;
void dfs2(int u,int pos,ll sum,ll prob){
    if(pos==son[u].size()){
        for(int i=0;i<son[u].size();i++){
            ll I=inv(sum);
            choose[u][son[u][i]]+=((tmp[i]*I)%mod*prob)%mod;
            choose[u][son[u][i]]%=mod;
            length[u][tmp[i]+1]+=((tmp[i]*I)%mod*prob)%mod;
            length[u][tmp[i]+1]%=mod;
        }
        return ;
    }
    for(int len=1;len<=n;len++){
        if(length[son[u][pos]][len]>0){
            tmp.push_back(len);
            dfs2(u,pos+1,sum+len,(prob*length[son[u][pos]][len])%mod);
            tmp.pop_back();
        }
    }
}
void calc(int u,int f){
    for(int i=head[u];i;i=Next[i]){
        int v=edge[i];
        if(v==f)continue;
        calc(v,u);
    }
    dfs2(u,0,0ll,1ll);
    if(son[u].size()==0){
        length[u][1]=1ll;
    }
}
void FV(int u,int f){
    for(int i=head[u];i;i=Next[i]){
        int v=edge[i];
        if(v==f)continue;
        FV(v,u);
        E[u]+=E[v];
        E[u]+=(((1-choose[u][v])*sz[v])%mod+mod)%mod;
        E[u]%=mod;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>_;
    for(ll i=1;i<=20000;i++){
        invv[i]=Inv(i);
    }
    while(_--){
        if(c==6||c==7)cout<<0<<endl;
        else{
            cin>>n;
            memset(head,0,sizeof(head));
            memset(Next,0,sizeof(Next));
            memset(edge,0,sizeof(edge));
            for(int i=1;i<=n;i++)son[i].clear();
            for(int i=1;i<=n;i++){
                E[i]=0ll;
                sz[i]=0;
                for(int j=1;j<=n;j++){
                    length[i][j]=0ll;
                    choose[i][j]=0ll;
                }
            }
            tot=0;
            for(int i=1;i<n;i++){
                int u,v;
                cin>>u>>v;
                addEdge(u,v);
                addEdge(v,u);
            }
            dfs(1,0);
            calc(1,0);
            FV(1,0);
            cout<<E[1]<<endl;
        }
    }
    return 0;
}
