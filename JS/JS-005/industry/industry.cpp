//gan jue shang shi dui x fen ge kuai jiu xing le
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
const int bas=19260817,mod=998244853;
int caso,n,m,q,rt,rt1,rt2;
vector<int> g[100009],pre[100009];
int fa[100009],sk[100009],dep[100009],top,rk[100009],mxd[100009],lb[100009];
bool typ[100009];
array<int,2> mxdd;
void gdep(int u,int f){
    dep[u]=dep[f]+1;fa[u]=f;
    mxdd=max(mxdd,array<int,2>{dep[u],u});
    for(int v:g[u])if(v!=f)gdep(v,u);
}
void pnt(int u,int f,int c){
    typ[u]=c;
    for(int v:g[u])if(v!=f)pnt(v,u,c);
}
void init(int u,int f,int d){
    dep[u]=d;fa[u]=f;mxd[u]=0;
    if(u==rt1||u==rt2)fa[u]=0;
    int p=fa[u],q=lb[p],r=lb[q];
    if(dep[p]-dep[q]==dep[q]-dep[r])lb[u]=r;
    else lb[u]=p;
    if(f)g[u].erase(find(g[u].begin(),g[u].end(),f));
    for(int v:g[u])init(v,u,d+1),mxd[u]=max(mxd[u],mxd[v]+1);
}
int LCA(int u,int v){
    if(typ[u]!=typ[v])return 0;
    if(dep[u]>dep[v])swap(u,v);
    while(dep[v]>dep[u])if(dep[lb[v]]>=dep[u])v=lb[v];else v=fa[v];
    while(u!=v)if(lb[u]!=lb[v])u=lb[u],v=lb[v];else u=fa[u],v=fa[v];
    return u;
}
struct Node{
    int u;
    friend bool operator<(const Node x,const Node y){
        int szx=(int)g[x.u].size(),szy=(int)g[y.u].size();
        int l=0,r=min(szx,szy);
        while(r>l){
            int mid=l+r+1>>1;
            if(pre[x.u][mid-1]==pre[y.u][mid-1])l=mid;
            else r=mid-1;
        }
        if(l<min(szx,szy))return rk[g[x.u][l]]<rk[g[y.u][l]];
        return szx<szy;
    }
    friend bool operator==(const Node x,const Node y){
        int szx=(int)g[x.u].size(),szy=(int)g[y.u].size();
        if(szx!=szy)return false;
        if(!szx||pre[x.u].back()==pre[y.u].back())return true;
        return false;
    }
    friend bool operator>(const Node x,const Node y){
        return !(x<y)&&!(x==y);
    }
};
priority_queue<Node,vector<Node>,greater<Node> > qu;
int deg[100009],ccnt[100009];
void tps(){
    for(int i=1;i<=n;i++)deg[i]=(int)g[i].size();
    for(int i=1;i<=n;i++)if(!deg[i])qu.push({i});
    while(!qu.empty()){
        auto p=qu.top();qu.pop();
        vector<int> vec={p.u};
        while(!qu.empty()&&p==qu.top()){
            vec.push_back(qu.top().u);qu.pop();
        }
        ++m;
        for(int u:vec){
            rk[u]=m;
            // cerr<<u<<' '<<m<<' '<<fa[u]<<' '<<deg[fa[u]]<<endl;
            if(u==rt||u==rt1||u==rt2)continue;
            int v=fa[u];
            if(!--deg[v]){
                int sz=(int)g[v].size();
                sort(g[v].begin(),g[v].end(),[&](int x,int y){
                    return rk[x]>rk[y];
                });
                int cf=0;
                for(int i=0;i<sz;i++){
                    cf=(cf*bas+rk[g[v][i]])%mod;
                    pre[v].push_back(cf);
                }
                qu.push({v});
            }
        }
    }
    for(int i=1;i<=n;i++)ccnt[rk[i]]++;
    for(int i=m;i;i--)ccnt[i]+=ccnt[i+1];
    assert(ccnt[1]==n);
    for(int i=1;i<=n;i++)rk[i]=ccnt[rk[i]+1]+1;
}
int solve1(int u,int v){
    int cnt=0,x=rk[v];
    while(true){
        cnt++;
        if(u==v)return cnt;
        if(rk[u]>=rk[v])x++;
        if(u==rt||u==rt1||u==rt2)return x;
        u=fa[u];
    }
}
vector<int> gpath(int u,int v){
    int lca=LCA(u,v);
    vector<int> vec={};
    if(!lca){
        while(u)vec.push_back(u),u=fa[u];
        while(v)vec.push_back(v),v=fa[v];
    }else{
        while(u!=lca)vec.push_back(u),u=fa[u];
        while(v!=lca)vec.push_back(v),v=fa[v];
        vec.push_back(lca);
    }
    return vec;
}
bool fcur[100009];
int solve2(int u,int v,int o1,int o2,int x){
    int res=0;
    vector<int> v1={},v2={};
    if(o1)v1=gpath(u,v);else v1.push_back(u);
    if(o2)v2=gpath(u,v);else v2.push_back(v);
    sort(v2.begin(),v2.end(),[&](int x,int y){
        return rk[x]<rk[y];
    });
    for(int u:v1){
        vector<int> cc={};
        while(true){
            cc.push_back(u);fcur[u]=1;
            if(u==rt||u==rt1||u==rt2)break;
            u=fa[u];
        }
        reverse(cc.begin(),cc.end());
        int piv=0;
        for(int v:v2){
            int t;
            while(piv<(int)cc.size()&&rk[cc[piv]]<rk[v])piv++;
            if(fcur[v])t=(int)cc.size()-piv;
            else t=rk[v]+(int)cc.size()-piv;
            res+=(t<=x);
        }
        for(int u:cc)fcur[u]=0;
    }
    return res;
}
int rtt[100009];
struct segtree{
    struct Node{
        int ls,rs,sum;
    }tr[100009<<5];int top;
    int insert(int xp,int l,int r,int rt){
        int p=++top;
        tr[p]=tr[rt];tr[p].sum++;
        if(l==r)return p;
        int mid=l+r>>1;
        if(xp<=mid)tr[p].ls=insert(xp,l,mid,tr[p].ls);
        else tr[p].rs=insert(xp,mid+1,r,tr[p].rs);
        return p;
    }
    int qry(int xl,int xr,int l,int r,int p){
        if(!p)return 0;
        if(xl>xr)return 0;
        if(xl<=l&&r<=xr)return tr[p].sum;
        int mid=l+r>>1;
        if(xr<=mid)return qry(xl,xr,l,mid,tr[p].ls);
        if(xl>mid)return qry(xl,xr,mid+1,r,tr[p].rs);
        return qry(xl,xr,l,mid,tr[p].ls)+qry(xl,xr,mid+1,r,tr[p].rs);
    }
}tr;
void gbuild(int u){
    rtt[u]=tr.insert(rk[u],1,n,rtt[fa[u]]);
    for(int v:g[u])if(v!=fa[u])gbuild(v);
}
int chk(int u,int v){
    return rk[v]+tr.qry(rk[v],n,1,n,rtt[u]);
}
int solve3(int u,int v,int x){
    int lca=LCA(u,v);
    int t=(lca?dep[u]-dep[lca]+1:dep[u]);
    if(dep[u]>=x)return min(t,x);
    int w=v;
    while(true){
        if(dep[w]<=dep[lca]||chk(u,w)<=x)break;
        if(dep[lb[w]]>dep[lca]&&chk(u,lb[w])>x)w=lb[w];
        else w=fa[w];
    }
    return t+dep[w]-dep[lca];
}
int solve4(int u,int v,int x){
    int lca=LCA(u,v);
    if(v==lca)return min(dep[u]-dep[v]+1,x);
    if(chk(lca,v)>x)return 1;
    int w1=u,w2=fa[v];
    while(true){
        if(dep[w1]<=dep[lca]||chk(w1,v)<=x)break;
        if(dep[lb[w1]]>dep[lca]&&chk(lb[w1],v)>x)w1=lb[w1];
        else w1=fa[w1];
    }
    while(true){
        if(dep[w2]<=dep[lca]||chk(w2,v)<=x)break;
        if(dep[lb[w2]]>dep[lca]&&chk(lb[w2],v)>x)w2=lb[w2];
        else w2=fa[w2];
    }
    return dep[w1]-dep[lca]+dep[w2]-dep[lca]+1+(!!lca);
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>caso>>n;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    mxdd={-1,-1};gdep(1,0);
    rt=mxdd[1];mxdd={-1,-1};gdep(rt,0);
    rt=mxdd[1];
    top=0;for(int u=rt;u;u=fa[u])sk[++top]=u;
    cin>>q;
    if(top&1){
        rt=sk[top+1>>1];
        init(rt,0,1);
        tps();
        gbuild(rt);
        while(q--){
            int u,v,typ1,typ2,x;cin>>u>>v>>typ1>>typ2>>x;
            if(caso>=3&&caso<=11){cout<<(solve1(u,v)<=x)<<endl;continue;}
            if(caso==1||caso==2){cout<<solve2(u,v,typ1,typ2,x)<<endl;continue;}
            if(caso>=12&&caso<=14){cout<<solve3(u,v,x)<<endl;continue;}
            if(caso>=15&&caso<=17){cout<<solve4(u,v,x)<<endl;continue;}
        }
    }else{
        rt1=sk[top>>1];rt2=sk[top+2>>1];rt=0;
        init(rt1,rt2,1);init(rt2,rt1,1);
        pnt(rt1,rt2,0);pnt(rt2,rt1,1);
        tps();
        gbuild(rt1);gbuild(rt2);
        while(q--){
            int u,v,typ1,typ2,x;cin>>u>>v>>typ1>>typ2>>x;
            if(caso>=3&&caso<=11){cout<<(solve1(u,v)<=x)<<endl;continue;}
            if(caso==1||caso==2){cout<<solve2(u,v,typ1,typ2,x)<<endl;continue;}
            if(caso>=12&&caso<=14){cout<<solve3(u,v,x)<<endl;continue;}
            if(caso>=15&&caso<=17){cout<<solve4(u,v,x)<<endl;continue;}
        }
    }
    return 0;
}