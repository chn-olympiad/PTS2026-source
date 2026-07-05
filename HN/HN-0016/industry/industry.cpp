#include<iostream>
#include<algorithm>
#include<vector>

using namespace std;

int n,m;
vector<int>vec[100005];

int f[100005];
int dep[100005];
int siz[100005];
int son[100005];
int top[100005];
int dfn[100005],dfn_clock;
static inline void dfs(int u,int fa){
    f[u]=fa;
    dep[u]=dep[fa]+1;
    siz[u]=1;
    for(auto v:vec[u]){
        if(v==fa)
            continue;
        dfs(v,u);
        siz[u]+=siz[v];
        if(siz[v]>siz[son[u]])
            son[u]=v;
    }
}
static inline void dfs(int u){
    dfn[u]=++dfn_clock;
    if(!son[u])
        return;
    top[son[u]]=top[u];
    dfs(son[u]);
    for(auto v:vec[u]){
        if(v==f[u]||v==son[u])
            continue;
        top[v]=v;
        dfs(v);
    }
}
static inline int LCA(int u,int v){
    while(top[u]!=top[v]){
        if(dep[top[u]]<dep[top[v]])
            swap(u,v);
        u=f[top[u]];
    }
    return dep[u]<dep[v]?u:v;
}

int ans[2005][2005];
int sta[2005],tp;
vector<int>val[2005];
static inline bool eq(int x,int y){
    if(!x&&!y)
        return true;
    if(!x||!y)
        return false;
    if(val[x].size()!=val[y].size())
        return false;
    for(int i=0;i<(int)val[x].size();++i)
        if(!eq(val[x][i],val[y][i]))
            return false;
    return true;
}
static inline bool cmp(int x,int y){
    if(!x&&!y)
        return false;
    if(!x)
        return true;
    if(!y)
        return false;
    int p=(int)min(val[x].size(),val[y].size());
    for(int i=0;i<p;++i)
        if(!eq(val[x][i],val[y][i]))
            return cmp(val[x][i],val[y][i]);
    return val[x].size()>val[y].size();
}
static inline void dfs2(int u,int fa){
    int o=tp;
    for(auto v:vec[u])
        if(v!=fa)
            dfs2(v,u);
    val[u].clear();
    for(int i=o+1;i<=tp;++i)
        val[u].push_back(sta[i]);
    sort(val[u].begin(),val[u].end(),cmp);
    sta[++tp]=u;
}

signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    int _id;
    cin>>_id;
    cin>>n;
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        vec[u].push_back(v);
        vec[v].push_back(u);
    }
    cin>>m;
    if(_id==1){
        int rt;
        for(int i=1;i<=n;++i)
            if((int)vec[i].size()==n-1)
                rt=i;
        for(int i=1;i<=n;++i)
            if(i!=rt)
                f[i]=rt;
        auto foo=[&](int x,int y){
            if(x==rt){
                return y==rt?1:2;
            }else{
                if(x==y)
                    return 1;
                return y==rt?2:3;
            }
        };
        while(m--){
            int st,ed,ox,oy,r;
            cin>>st>>ed>>ox>>oy>>r;
            vector<int>X,Y,Z;
            if(st!=rt&&ed!=rt){
                Z.push_back(st);
                Z.push_back(ed);
                Z.push_back(rt);
            }else if(st!=rt){
                Z.push_back(st);
                Z.push_back(rt);
            }else if(ed!=rt){
                Z.push_back(ed);
                Z.push_back(rt);
            }else
                Z.push_back(rt);
            if(ox)
                X=Z;
            else
                X.push_back(st);
            if(oy)
                Y=Z;
            else
                Y.push_back(ed);
            int ret=0;
            for(auto u:X)
                for(auto v:Y)
                    if(foo(u,v)<=r)
                        ++ret;
            cout<<ret<<'\n';
        }
    }else if(_id==2){
        dfs(1,0);
        top[1]=1;
        dfs(1);
        while(m--){
            int st,ed,ox,oy,r;
            cin>>st>>ed>>ox>>oy>>r;
            vector<pair<int,int>>X,Y,Z;
            {
                int u=st,v=ed;
                while(top[u]!=top[v]){
                    if(dep[top[u]]<dep[top[v]])
                        swap(u,v);
                    Z.push_back({dfn[top[u]],dfn[u]});
                    u=f[top[u]];
                }
                if(dep[u]>dep[v])
                    swap(u,v);
                Z.push_back({dfn[u],dfn[v]});
            }
            if(ox)
                X=Z;
            else
                X.push_back({dfn[st],dfn[st]});
            if(oy)
                Y=Z;
            else
                Y.push_back({dfn[ed],dfn[ed]});
            int ret=0;
            for(auto p:X)
                for(auto q:Y){
                    int L=max(p.first,q.first),R=min(p.second,q.second);
                    if(L<=R)
                        ret+=R-L+1;
                }
            cout<<ret<<'\n';
        }
    }else if(3<=_id&&_id<=4){
        dfs(1,0);
        top[1]=1;
        dfs(1);
        while(m--){
            int u,v,ox,oy,r;
            cin>>u>>v>>ox>>oy>>r;
        }
    }else{
        for(int u=1;u<=n;++u){
            tp=0;
            dfs2(u,0);
            ans[u][u]=1;
            for(int i=0;i+1<n;++i){
                if(i&&eq(val[u][i],val[u][i-1]))
                    ans[u][val[u][i]]=ans[u][val[u][i-1]];
                else
                    ans[u][val[u][i]]=i+2;
            }
        }
        dfs(1,0);
        while(m--){
            int u,v,ox,oy,r;
            cin>>u>>v>>ox>>oy>>r;
            if(ox||oy){
                vector<int>X,Y,Z;
                if(!ox)
                    X.push_back(u);
                if(!oy)
                    Y.push_back(v);
                while(dep[u]>dep[v]){
                    Z.push_back(u);
                    u=f[u];
                }
                while(dep[u]<dep[v]){
                    Z.push_back(v);
                    v=f[v];
                }
                while(u!=v){
                    Z.push_back(u);
                    Z.push_back(v);
                    u=f[u];
                    v=f[v];
                }
                Z.push_back(u);
                if(ox)
                    X=Z;
                if(oy)
                    Y=Z;
                int ret=0;
                for(auto x:X)
                    for(auto y:Y)
                        if(ans[x][y]<=r)
                            ++ret;
                cout<<ret<<'\n';
            }else{
                if(ans[u][v]<=r)
                    cout<<"1\n";
                else
                    cout<<"0\n";
            }
        }
    }
    return 0;
}