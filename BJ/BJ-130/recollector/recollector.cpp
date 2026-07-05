#include<iostream>
#include<cstdio>
#include<vector>
#include<algorithm>
#include<cstring>
using namespace std;

const int N=5005,mod=998244353;

int n;

int qpow(int x,int y){
    int res=1;
    while(y){
        if(y&1)res=1LL*res*x%mod;
        y>>=1;
        x=1LL*x*x%mod;
    }
    return res;
}

int iv[N];
int f[N][N],g[N];
int sz[N];
int sz2[N];
vector<int> G[N];
bool t[N];
vector<int> can[N];

void dfs0(int u,int fa){
    sz[u]=sz2[u]=1;
    if(fa!=0 && G[u].size()==1){
        can[u].push_back(1);
        return;
    }
    for(int v:G[u]){
        if(v==fa)continue;
        dfs0(v,u);
        sz[u]=max(sz[u],sz[v]+1);
        sz2[u]+=sz2[v];
    }
    for(int v:G[u]){
        if(v==fa)continue;
        for(int num:can[v]){
            t[num+1]=true;
        }
    }
    for(int i=0;i<N;++i){
        if(t[i]){
            can[u].push_back(i);
            t[i]=false;
        }
    }
}

int pre[N][N],pst[N][N];

void dfs1(int u,int fa){
    if(u!=1 && G[u].size()==1){
        f[u][1]=1;
        // can[u].push_back(1);
        return;
    }
    int cnt=0,sum=0;
    for(int v:G[u]){
        if(v==fa)continue;
        dfs1(v,u);
    }

    for(int i=0;i<=G[u].size()+3;++i){
        for(int j=0;j<=sz2[u]+3;++j){
            pre[i][j]=pst[i][j]=0;
        }
    }

    pre[0][0]=1;
    for(int v:G[u]){
        if(v==fa)continue;
        cnt++;
        sum+=sz[v];

        for(int j=0;j<=sum;++j){
            // cout<<pre[cnt][j]<<",";
            for(int k:can[v]){
                // cout<<v<<": "<<k<<endl;
                if(k>j)continue;
                pre[cnt][j]+=1LL*pre[cnt-1][j-k]*f[v][k]%mod;
                pre[cnt][j]%=mod;
            }
            // cout<<pre[cnt][j]<<","<<f[v][1]<<"  ";
        }
        // cout<<endl;
    }
    pst[cnt+1][0]=1;
    sum=0;
    for(int i=G[u].size()-1;~i;--i){
        int v=G[u][i];
        if(v==fa)continue;
        sum+=sz[v];
        for(int k:can[v]){
            for(int j=k;j<=sum;++j){
                // if(k>j)continue;
                pst[cnt][j]+=1LL*pst[cnt+1][j-k]*f[v][k]%mod;
                pst[cnt][j]%=mod;
            }
        }
        cnt--;
    }

    for(int v:G[u]){
        if(v==fa)continue;
        cnt++;
        for(int a=0;a<=sum;++a){
            int P=0;
            for(int b=0;b<=a;++b){
                P+=1LL*pre[cnt-1][b]*pst[cnt+1][a-b]%mod;
                P%=mod;
            }
            // cout<<"*"<<u<<","<<v<<": "<<a<<","<<P<<endl;
            for(int j:can[v]){
                ++j;
                if(a+j-1>n)continue;
                f[u][j]+=1LL*f[v][j-1]*(j-1)%mod*iv[a+j-1]%mod*P%mod;
                // if(u==2)cout<<"&&"<<1LL*f[v][j-1]*(j-1)%mod*iv[a+j-1]%mod<<endl;
                f[u][j]%=mod;
            }
        }
        
    }
    // for(int j=1;j<=sz[u];++j){
        // if(f[u][j]){
            // can[u].push_back(j);
        // }
    // }
    // cout<<u<<":"<<f[u][0]<<","<<f[u][1]<<","<<f[u][2]<<","<<f[u][3]<<endl;
}

int ans[N];

void dfs2(const int &u,const int &fa){
    // cout<<u<<endl;
    for(int i=0;i<=G[u].size()+3;++i){
        for(int j=0;j<=sz2[u]+3;++j){
            pre[i][j]=pst[i][j]=0;
        }
    }

    int cnt=0,sum=0;

    pre[0][0]=1;
    for(int v:G[u]){
        if(v==fa)continue;
        cnt++;
        sum+=sz[v];

        for(int k:can[v]){
            // cout<<pre[cnt][j]<<",";
            for(int j=k;j<=sum;++j){
                // cout<<v<<": "<<k<<endl;
                // if(k>j)continue;
                pre[cnt][j]+=1LL*pre[cnt-1][j-k]*f[v][k]%mod;
                pre[cnt][j]%=mod;
            }
            // cout<<pre[cnt][j]<<","<<f[v][1]<<"  ";
        }
        // cout<<endl;
    }
    pst[cnt+1][0]=1;
    sum=0;
    for(int i=G[u].size()-1;~i;i--){
        int v=G[u][i];
        if(v==fa)continue;
        sum+=sz[v];
        for(int k:can[v]){
            for(int j=k;j<=sum;++j){
                // if(k>j)continue;
                pst[cnt][j]+=1LL*pst[cnt+1][j-k]*f[v][k]%mod;
                pst[cnt][j]%=mod;
            }
        }
        cnt--;
    }
    for(int v:G[u]){
        if(v==fa)continue;
        cnt++;
        for(int a=0;a<=sum;++a){
            int P=0;
            for(int b=0;b<=a;++b){
                P+=1LL*pre[cnt-1][b]*pst[cnt+1][a-b]%mod;
                P%=mod;
            }
            for(int j:can[v]){
                g[v]+=1LL*f[v][j]*j%mod*iv[a+j]%mod*P%mod;
                g[v]%=mod;
            }
            // cout<<"Q"<<endl;
        }
    }
    for(int v:G[u]){
        if(v==fa)continue;
        ans[v]=ans[u]+(1-g[v]+mod)%mod;
        ans[v]%=mod;
    }
    for(int v:G[u]){
        if(v==fa)continue;
        dfs2(v,u);
    }
}

void Init(){
    for(int i=0;i<N;++i){
        iv[i]=qpow(i,mod-2);
    }
}

bool cmp(int x,int y){
    return sz[x]<sz[y];
}

void solve(){
    memset(ans,0,sizeof(ans));
    memset(f,0,sizeof(f));
    memset(g,0,sizeof(g));
    memset(sz,0,sizeof(sz));
    for(int i=0;i<N;++i){
        G[i].clear();
        can[i].clear();
    }
    cin>>n;
    for(int i=1,u,v;i<n;++i){
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    dfs0(1,0);
    for(int i=1;i<=n;i++){
        sort(G[i].begin(),G[i].end(),cmp);
    }
    // cout<<0<<endl;
    dfs1(1,0);
    // cout<<1<<endl;
    dfs2(1,0);
    int answer=0;
    for(int i=1;i<=n;++i){
        answer+=ans[i];
        answer%=mod;
    }
    cout<<answer<<'\n';
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    Init();
    int C,T;
    cin>>C>>T;
    while(T--){
        solve();
    }
    return 0;
}
/*

0 1
5
1 2
1 3
2 4
2 5


*/