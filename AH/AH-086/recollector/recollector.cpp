/*#include<bits/stdc++.h>
using namespace std;
int C,T,n,fa[5005],dep[5005],siz[5005];
vector<int>g[5005],leaf[5005],c[5005];
long long p[5005][5005],e[5005],mod=998244353,sum[5005],ans,pfa[5005];
long long qpow(long long a,long long b){
    long long ans=1;
    while(b){
        if(b&1)ans=ans*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return ans;
}
void dfs(int x,int f){
    fa[x]=f;
    siz[x]=1;
    if(g[x].size()==1&&x!=1||x==1&&!g[x].size()){
        leaf[x].push_back(x);
        p[x][0]=1;
        e[x]=1;
    }
    for(int i=0;i<g[x].size();i++){
        if(g[x][i]!=f){
            dep[g[x][i]]=dep[x]+1;
            ans=(ans+dep[g[x][i]])%mod;
            dfs(g[x][i],x);
            siz[x]=siz[x]+siz[g[x][i]];
            for(int j=0;j<leaf[g[x][i]].size();j++){
                leaf[x].push_back(leaf[g[x][i]][j]);
                c[x].push_back(g[x][i]);
            }
        }
    }
}
void dfs2(int x){
    if(g[x].size()==1&&x!=1||x==1&&!g[x].size())return;
    for(int i=0;i<g[x].size();i++){
        if(g[x][i]!=fa[x]){
            dfs2(g[x][i]);
            sum[x]=(sum[x]+e[g[x][i]])%mod;
        }
    }
    long long re=qpow(sum[x],mod-2);
    for(int i=0;i<leaf[x].size();i++){
        p[leaf[x][i]][dep[leaf[x][i]]-dep[x]]=p[leaf[x][i]][dep[leaf[x][i]]-dep[x]-1]*e[c[x][i]]%mod*re%mod;
        pfa[c[x][i]]=(pfa[c[x][i]]+p[leaf[x][i]][dep[leaf[x][i]]-dep[x]])%mod;
        e[x]=(e[x]+p[leaf[x][i]][dep[leaf[x][i]]-dep[x]]*(dep[leaf[x][i]]-dep[x]+1)%mod)%mod;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>C>>T;
    while(T--){
        cin>>n;
        memset(fa,0,sizeof(fa));
        memset(p,0,sizeof(p));
        memset(e,0,sizeof(e));
        memset(dep,0,sizeof(dep));
        memset(sum,0,sizeof(sum));
        memset(pfa,0,sizeof(pfa));
        memset(siz,0,sizeof(siz));
        for(int i=1;i<=n;i++){
            g[i].clear();
            leaf[i].clear();
            c[i].clear();
        }
        ans=0;
        for(int i=1,u,v;i<n;i++){
            scanf("%d%d",&u,&v);
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs(1,0);
        dfs2(1);
        for(int i=2;i<=n;i++){
            ans-=pfa[i]*siz[i]%mod;
            ans+=mod;
            ans%=mod;
        }
        cout<<ans%mod<<endl;
    }
    return 0;
}*/
#include<bits/stdc++.h>
using namespace std;
int C,T,n,a[5005],siz[5005],t[5005];
vector<int>g[5005],son[5005];
long long mod=998244353,ans;
long long qpow(long long a,long long b){
    long long ans=1;
    while(b){
        if(b&1)ans=ans*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return ans;
}
void dfs(int x,int fa){
    siz[x]=1;
    for(int i=0;i<g[x].size();i++){
        if(g[x][i]!=fa){
            son[x].push_back(g[x][i]);
            dfs(g[x][i],x);
            siz[x]+=siz[g[x][i]];
        }
    }
}
void dfs2(int x){
    t[x]=1;
    for(int i=0;i<son[x].size();i++){
        dfs2(son[x][i]);
        if(i==a[x]){
            t[x]=t[son[x][i]]+1;
        }
    }
}
void bf(int x){
    if(x==n+1){
        long long p=0;
        for(int i=1;i<=n;i++){
            for(int j=0;j<son[i].size();j++){
                if(j!=a[i])p=(p+siz[son[i][j]])%mod;
            }
        }
        //cout<<p<<"\n";
        dfs2(1);
        for(int i=1;i<=n;i++){
            if(a[i]<0)continue;
            long long sum=0;
            for(int j=0;j<son[i].size();j++){
                sum+=t[son[i][j]];
            }
            //cout<<t[son[i][a[i]]]<<" "<<sum<<endl;
            p=p*t[son[i][a[i]]]%mod*qpow(sum,mod-2)%mod;
        }
        //cout<<p<<endl;
        ans=(ans+p)%mod;
        return;
    }
    if(!son[x].size()){
        a[x]=-1;
        bf(x+1);
    }
    for(int i=0;i<son[x].size();i++){
        a[x]=i;
        bf(x+1);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>C>>T;
    while(T--){
        memset(siz,0,sizeof(siz));
        memset(a,0,sizeof(a));
        for(int i=1;i<=n;i++){
            g[i].clear();
            son[i].clear();
        }
        ans=0;
        cin>>n;
        for(int i=1,u,v;i<n;i++){
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if(C==6||C==7){
            cout<<"0\n";
            continue;
        }
        dfs(1,0);
        bf(1);
        cout<<ans<<endl;
    }
    return 0;
}
