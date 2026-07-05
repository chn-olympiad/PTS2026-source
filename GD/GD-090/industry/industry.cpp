#include<bits/stdc++.h>
using namespace std;
const int N=1e5,W=17;
using ll=long long;
namespace DS{
    mt19937 rnd(time(0));
    struct node{ll v;int num;int hv,ls,rs,sz;}tn[N+5];
    int cnt;vector<int> bin;
    #define ls(x) tn[x].ls
    #define rs(x) tn[x].rs
    int newnode(ll v){
        int x;
        if(!bin.empty())x=bin.back(),bin.pop_back();
        else x=++cnt;
        tn[x]={v,1,(int)rnd(),0,0,1};
        return x;
    }
    void pushup(int x){tn[x].sz=tn[ls(x)].sz+tn[rs(x)].sz+(x!=0);}
    void spilt(int rt,ll v,int &x,int &y){
        if(!rt)return void(x=y=0);
        if(tn[rt].v<=v)x=rt,spilt(rs(rt),v,rs(x),y);
        else y=rt,spilt(ls(rt),v,x,ls(y));
        pushup(rt);
    }
    int merge(int x,int y){
        if(!x||!y)return x|y;
        if(tn[x].hv<tn[y].hv)return rs(x)=merge(rs(x),y),pushup(x),x;
        return ls(y)=merge(x,ls(y)),pushup(y),y;
    }
    int fnd(int rt,ll vl){
        if(!rt)return -1;
        if(tn[rt].v==vl){
            return rt;
        }
        if(tn[rt].v<vl)return fnd(rs(rt),vl);
        else return fnd(ls(rt),vl);
    }
    int rnk(int rt,ll vl){
        if(tn[rt].v==vl)return tn[rs(rt)].sz+1;
        if(tn[rt].v<vl)return rnk(rs(rt),vl);
        return rnk(ls(rt),vl)+tn[rs(rt)].sz+1;
    }
    void ins(int &rt,int x){
        if(!rt||tn[x].hv<tn[rt].hv){
            spilt(rt,tn[x].v,ls(x),rs(x));
            rt=x;
            pushup(rt);
            return;
        }
        if(tn[rt].v<=tn[x].v)return ins(rs(rt),x),pushup(rt);
        return ins(ls(rt),x),pushup(rt);
    }
    void Ins(int &rt,ll vl){
        int d=fnd(rt,vl);
        if(d==-1)ins(rt,newnode(vl));
        else tn[d].num++;
    }
    void del(int &rt,ll vl){
        if(tn[rt].v==vl){
            bin.push_back(rt);
            rt=merge(ls(rt),rs(rt));
            pushup(rt);
            return;
        }
        if(tn[rt].v<vl)return del(rs(rt),vl),pushup(rt);
        else return del(ls(rt),vl),pushup(rt);
    }
    void Del(int &rt,ll vl){
        int d=fnd(rt,vl);
        if(tn[d].num==1)del(rt,vl);
        else tn[d].num--;
    }
}using namespace DS;
int n,m;
vector<int> to[N+5];
namespace sub1{
    int fa[N+5],sz[N+5];
    ll f[N+5];
    int bz[N+5][W+1];
    int rt;
    void gen(int x=1,int da=0){
        fa[x]=bz[x][0]=da;
        for(int i=1;i<=W;i++)bz[x][i]=bz[bz[x][i-1]][i-1];
        for(int i=0,si=(int)to[x].size();i<si;i++){
            if(to[x][i]==da){
                to[x].erase(to[x].begin()+i);
                break;
            }
        }
        sz[x]=1;
        for(auto ed:to[x]){
            gen(ed,x);
            sz[x]+=sz[ed];
        }
        Ins(rt,sz[x]);
    }
    struct Que{int t,r,id;};
    vector<Que> Q[N+5];
    int ans[N+5];
    void sol(int x=1){
        for(auto ed:Q[x])ans[ed.id]+=(rnk(rt,sz[ed.t])<=ed.r);
        for(auto ed:to[x]){
            Del(rt,sz[x]);Del(rt,sz[ed]);
            sz[x]-=sz[ed];sz[ed]+=sz[x];
            Ins(rt,sz[x]);Ins(rt,sz[ed]);
            sol(ed);
            Del(rt,sz[x]);Del(rt,sz[ed]);
            sz[ed]-=sz[x];sz[x]+=sz[ed];
            Ins(rt,sz[x]);Ins(rt,sz[ed]);
        }
    }
    void pf1(){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            to[u].push_back(v);
            to[v].push_back(u);
        }
        int p=1;
        for(int i=1;i<=n;i++)if((int)to[i].size()>1){p=i;break;}
        gen();
        cin>>m;
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==1){
                if(oy==1){
                    if(s==p||t==p){
                        Q[s].push_back({s,r,i});
                        if(s!=t)Q[t].push_back({s,r,i}),Q[s].push_back({t,r,i}),Q[t].push_back({t,r,i});
                    }
                    else{
                        Q[s].push_back({s,r,i});
                        if(s!=t)
                            Q[s].push_back({p,r,i}),
                            Q[s].push_back({t,r,i}),
                            Q[p].push_back({s,r,i}),
                            Q[p].push_back({p,r,i}),
                            Q[p].push_back({t,r,i}),
                            Q[t].push_back({s,r,i}),
                            Q[t].push_back({p,r,i}),
                            Q[t].push_back({t,r,i});
                    }
                }
                else{
                    if(s==p||t==p){
                        Q[s].push_back({t,r,i});
                        if(s!=t)Q[t].push_back({t,r,i});
                    }
                    else{
                        Q[s].push_back({t,r,i});
                        if(s!=t)
                            Q[p].push_back({t,r,i}),
                            Q[t].push_back({t,r,i});
                    }
                }
            }
            else{
                if(oy==1){
                    if(s==p||t==p){
                        Q[s].push_back({s,r,i});
                        if(s!=t)Q[s].push_back({t,r,i});
                    }
                    else{
                        Q[s].push_back({s,r,i});
                        if(s!=t)
                            Q[s].push_back({p,r,i}),
                            Q[s].push_back({t,r,i});
                    }
                }
                else{
                    Q[s].push_back({t,r,i});
                }
            }
        }
        sol();
        for(int i=1;i<=m;i++)cout<<ans[i]<<'\n';
    }
}
namespace sub2{
    int bz[N+5][W+1],dep[N+5];
    void gen(int x=1,int da=0){
        bz[x][0]=da;
        for(int i=1;i<=W;i++)bz[x][i]=bz[bz[x][i-1]][i-1];
        dep[x]=dep[da]+1;
        for(auto ed:to[x]){
            if(ed==da)continue;
            gen(ed,x);
        }
    }
    int lca(int x,int y){
        if(dep[x]<dep[y])swap(x,y);
        if(dep[x]!=dep[y])for(int i=W;i>=0;i--)if(dep[bz[x][i]]>=dep[y])x=bz[x][i];
        if(x==y)return x;
        for(int i=W;i>=0;i--)if(bz[x][i]!=bz[y][i])x=bz[x][i],y=bz[y][i];
        return bz[x][0];
    }
    int dis(int x,int y){
        return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
    }
    void pf2(){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            to[u].push_back(v);
            to[v].push_back(u);
        }
        gen();
        cin>>m;
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==1){
                if(oy==1){
                    cout<<dis(s,t)<<'\n';
                }
                else cout<<"1\n";
            }
            else{
                if(oy==1)cout<<"1\n";
                else cout<<"0\n";
            }
        }
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int c;
    cin>>c;
    sub1::pf1();
}