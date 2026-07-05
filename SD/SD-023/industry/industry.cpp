#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define L(i,l,r) for(int i(l);i<=(r);++i)
#define R(i,r,l) for(int i(r);i>=(l);--i)
using namespace std;
const int N=1e5+10,mod=998244353,inf=0x7fffffff;
int tid,n,q;
vector<int>e[N];
namespace sub1{
    void main(){
        cin>>n;
        L(i,1,n-1){
            int u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        int rt=0;
        L(i,1,n)if(e[i].size()>e[rt].size())rt=i;
        auto f=[&](int x,int y){
            if(x==rt){
                if(y==rt)return 1;
                return 2;
            }
            else{;
                if(x==y)return 1;
                if(y==rt)return 2;
                return 3;
            }
        };
        cin>>q;
        while(q--){
            int s,t,ox,oy,r,ans=0;
            cin>>s>>t>>ox>>oy>>r;
            vector<int>vec;
            if(s!=rt&&t!=rt&&s!=t)vec.push_back(rt);
            vec.push_back(s);
            if(s!=t)vec.push_back(t);
            vector<int>vs,vt;
            if(!ox)vs={s};
            else vs=vec;
            if(!oy)vt={t};
            else vt=vec;
            for(auto x:vs)for(auto y:vt)
                if(f(x,y)<=r)++ans;
            cout<<ans<<'\n';
        }
    }
};
namespace sub2{
    int up[N][20],dep[N];
    void dfs(int u,int fa){
        up[u][0]=fa;
        dep[u]=dep[fa]+1;
        L(i,1,19)up[u][i]=up[up[u][i-1]][i-1];
        for(auto v:e[u])if(v!=fa)dfs(v,u);
    }
    int lca(int u,int v){
        if(dep[u]<dep[v])swap(u,v);
        int len=dep[u]-dep[v];
        L(i,0,19)if(len>>i&1)u=up[u][i];
        if(u==v)return u;
        R(i,19,0)if(up[u][i]!=up[v][i]){
            u=up[u][i],v=up[v][i];
        }
        return up[u][0];
    }
    void main(){
        cin>>n;
        L(i,1,n-1){
            int u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1,0);
        cin>>q;
        while(q--){
            int s,t,ox,oy,r,ans=0;
            cin>>s>>t>>ox>>oy>>r;
            if(r!=1){
                cout<<"giao\n";
                continue;
            }
            if(!ox&&!oy){
                if(s==t)cout<<"1\n";
                else cout<<"0\n";
            }   
            else if(!ox){
                cout<<"1\n";
            }   
            else if(!oy){   
                cout<<"1\n";
            } 
            else{
                int z=lca(s,t);
                cout<<dep[s]+dep[t]-dep[z]*2+1<<'\n';
            }
        }
    }
};  
namespace sub3{
    const int N=2e3+10;
    int f[N],up[N],g[N][N],dep[N],mxd[N],sum[N];
    vector<int>Vec[N];
    vector<int>pr[N];
    void dfs(int u,int fa){
        dep[u]=dep[fa]+1;
        up[u]=fa;
        mxd[u]=dep[u];
        for(auto v:e[u])if(v!=fa){
            dfs(v,u);
            mxd[u]=max(mxd[u],mxd[v]);
        }
    }
    int cmp(vector<int>x,vector<int>y){
        if(x.size()&&y.size()){
            L(i,0,min(x.size(),y.size())-1){
                if(x[i]<y[i])return -1;
                if(x[i]>y[i])return 1;
            }
            if(x.size()==y.size())return 0;
            if(x.size()<y.size())return -1;
            return 1;
        }
        if(!x.size()&&!y.size())return 0;
        if(!x.size())return -1;
        return 1;
    }
    void main(){
        cin>>n;
        L(i,1,n-1){
            int u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        // cerr<<"giao\n";
        L(s,1,n){
            dfs(s,0);
            L(i,0,n)Vec[i].clear();
            L(i,1,n)pr[i].clear();
            L(i,1,n)Vec[mxd[i]-dep[i]].push_back(i);
            int cnt=0;
            L(i,0,n){
                if(!Vec[i].empty()){
                    auto vec=Vec[i];
                    for(auto x:vec){
                        sort(pr[x].begin(),pr[x].end(),[&](int x,int y){
                            return x>y;
                        }); 
                    }
                    sort(vec.begin(),vec.end(),[&](int x,int y){
                        return (cmp(pr[x],pr[y])<0);
                    });
                    L(i,0,vec.size()-1){
                        if(i==0)
                            f[vec[i]]=1;
                        else if(cmp(pr[vec[i]],pr[vec[i-1]])==0)
                            f[vec[i]]=f[vec[i-1]];
                        else f[vec[i]]=i+1;
                    }
                    for(auto x:vec)f[x]+=cnt;
                    cnt+=vec.size();
                    for(auto x:vec)pr[up[x]].push_back(f[x]);
                }
            }
            L(i,1,n)sum[i]=0;
            L(i,1,n)++sum[f[i]];
            L(i,1,n)sum[i]+=sum[i-1];
            L(i,1,n)g[s][i]=sum[n]-sum[f[i]]+1;
        }
        // L(i,1,n){
        //     L(j,1,n){
        //         cerr<<i<<" "<<j<<" "<<g[i][j]<<"\n";
        //     }
        // }
        cin>>q;
        L(o,1,q){
            int s,t,ox,oy,r,ans=0;
            cin>>s>>t>>ox>>oy>>r;
            if(g[s][t]<=r)cout<<1<<'\n';
            else cout<<0<<'\n';
        }
    }
};
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>tid;
    if(tid==1)sub1::main();
    else if(tid==2)sub2::main();
    else sub3::main();
    cerr<<fixed<<setprecision(4)<<(double)clock()/CLOCKS_PER_SEC<<'\n';
    return 0;
}
