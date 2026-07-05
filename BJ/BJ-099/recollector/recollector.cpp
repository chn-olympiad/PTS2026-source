#include<bits/stdc++.h>
#define int long long
#define mod 998244353
using namespace std;

int CASE,T;
int n,cnt;
int fst[5010];
int hson[5010],hhson[5010],siz[5010];
map<int,int> a[5010];
int f[5010][5010];

int qpow(int b,int w){
    int res=1;
    while(w){
        if(w&1){
            res=(res*b)%mod;
        }
        b=(b*b)%mod;
        w>>=1;
    }
    return res;
}

struct edge{
    int to,nxt,p;//p->light son prob
}e[5010];

void dfs1(int fa,int u){
    siz[u]=1;
    for(int i=fst[u];i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa){
            continue;
        }
        dfs1(u,v);
        if(siz[v]>siz[hson[u]]){
            hson[u]=v;
        }
        else if(siz[v]>siz[hhson[u]]){
            hhson[u]=v;
        }
        siz[u]+=siz[v];
    }
}

void dfs2(int fa,int u,bool hv){
    if(!hson[u]){
        if(hv){
            for(int i=0;i<n;i++){
                f[u][i]=qpow(i+1,mod-2);
            }
        }
        a[u][1]=1;
        return;
    }
    if(!hhson[u]){
        dfs2(u,hson[u],1);
        map<int,int>::iterator it=a[hson[u]].begin();
        for(;it!=a[hson[u]].end();it++){
            a[u][(*it).first+1]=(*it).second;
        }
        if(hv){
            for(int i=0;i<=n-siz[u];i++){
                map<int,int>::iterator it=a[u].begin();
                for(;it!=a[u].end();it++){
                    f[u][i]+=(*it).second*qpow((*it).first+i,mod-2)%mod;
                    f[u][i]%=mod;
                }
            }
        }
        return;
    }
    dfs2(u,hson[u],1);
    dfs2(u,hhson[u],1);
    for(int i=fst[u];i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa||v==hson[u]||v==hhson[u]){
            continue;
        }
        dfs2(u,v,0);
    }
    int now[2][5010]={0};
    for(int i=fst[u];i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa||v==hson[u]){
            continue;
        }
        bool flg=0;
        for(int j=0;j<=n-siz[hson[u]];j++){
            now[flg][j]=f[hson[u]][j];
        }
        int tot=siz[hson[u]];
        for(int j=fst[u];j;j=e[i].nxt){
            int w=e[j].to;
            if(w==fa||w==v||v==hson[u]){
                continue;
            }
            tot+=siz[w];
            for(int t=0;t<=n-tot;t++){
                map<int,int>::iterator it=a[w].begin();
                now[flg^1][t]=(*it).second*now[flg][(*it).first+t]%mod;
                it++;
                for(;it!=a[w].end();it++){
                    now[flg^1][t]+=(*it).second*now[flg][(*it).first+t]%mod;
                    now[flg^1][t]%=mod;
                }
            }
        }
        tot+=siz[v];
        map<int,int>::iterator it=a[v].begin();
        e[i].p=((*it).second*(*it).first%mod)*now[flg][(*it).first]%mod;
        it++;
        for(;it!=a[v].end();it++){
            e[i].p+=((*it).second*(*it).first%mod)*now[flg][(*it).first]%mod;
            e[i].p%=mod;
        }
    }
    for(int i=fst[u];i;i=e[i].nxt){
        if(e[i].to!=hson[u]){
            continue;
        }
        int v=hson[u];
        bool flg=0;
        for(int j=0;j<=n-siz[hhson[u]];j++){
            now[flg][j]=f[hhson[u]][j];
        }
        int tot=siz[hhson[u]];
        for(int j=fst[u];j;j=e[i].nxt){
            int w=e[j].to;
            if(w==fa||w==hhson[u]||v==hson[u]){
                continue;
            }
            tot+=siz[w];
            for(int t=0;t<=n-tot;t++){
                map<int,int>::iterator it=a[w].begin();
                now[flg^1][t]=(*it).second*now[flg][(*it).first+t]%mod;
                it++;
                for(;it!=a[w].end();it++){
                    now[flg^1][t]+=(*it).second*now[flg][(*it).first+t]%mod;
                    now[flg^1][t]%=mod;
                }
            }
        }
        tot+=siz[v];
        map<int,int>::iterator it=a[v].begin();
        e[i].p=((*it).second*(*it).first%mod)*now[flg][(*it).first]%mod;
        it++;
        for(;it!=a[v].end();it++){
            e[i].p+=((*it).second*(*it).first%mod)*now[flg][(*it).first]%mod;
            e[i].p%=mod;
        }
    }
    for(int i=fst[u];i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa){
            continue;
        }
        map<int,int>::iterator it=a[v].begin();
        for(;it!=a[v].end();it++){
            a[u][(*it).first+1]+=(*it).second*e[i].p%mod;
            a[u][(*it).first+1]%=mod;
        }
    }
    if(hv){
        for(int t=0;t<=n-siz[u];t++){
            map<int,int>::iterator it=a[u].begin();
            for(;it!=a[u].end();it++){
                f[u][t]+=(*it).second*qpow((*it).first+t,mod-2)%mod;
                f[u][t]%=mod;
            }
        }
    }
}

int ans=0;

void solve(int fa,int u,int now){
    ans+=now;
    for(int i=fst[u];i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa){
            continue;
        }
        solve(u,v,(now+e[i].p)%mod);
    }
}

void addedge(int u,int v){
    e[++cnt].to=v;
    e[cnt].nxt=fst[u];
    fst[u]=cnt;
    e[++cnt].to=u;
    e[cnt].nxt=fst[v];
    fst[v]=cnt;
}

signed main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>CASE>>T;
    while(T--){
        cin>>n;
        memset(e,0,sizeof(e));
        for(int i=1;i<=n;i++){
			a[i].clear();
			fst[i]=hson[i]=hhson[i]=siz[i]=0;
        }
        cnt=0;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            addedge(u,v);
        }
        dfs1(0,1);
        dfs2(0,1,0);
        ans=0;
        solve(0,1,0);
        cout<<ans<<'\n';
    }

    return 0;
}







//-fsanitize=undefined,leak,address -g -Wall -Wextra -Wshadow -Wconversion
//ulimit -v(memory) -s(stack)
//time ./a < a.in
// /usr/bin/time ./a < a.in
