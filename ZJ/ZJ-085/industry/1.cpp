#include<bits/stdc++.h>
#define raed read
#define Spa putchar(' ')
#define Nxt puts("")
#define Pline puts("------------------------")
namespace FastIO{
    int read_x,read_f,write_top;
    char read_char;
    int write_st[20];
    int read(int &x){
        x=0;
        read_f=1;
        read_char=getchar();
        while(!isdigit(read_char)){
            if(read_char=='-')read_f=-1;
            read_char=getchar();
        }
        while(isdigit(read_char)){
            x=(x<<1)+(x<<3)+(read_char-'0');
            read_char=getchar();
        }
        return x=x*read_f;
    }
    int read(){
        read_x=0;
        read_f=1;
        read_char=getchar();
        while(!isdigit(read_char)){
            if(read_char=='-')read_f=-1;
            read_char=getchar();
        }
        while(isdigit(read_char)){
            read_x=(read_x<<1)+(read_x<<3)+(read_char-'0');
            read_char=getchar();
        }
        return read_x*read_f;
    }
    void write(int x){
        if(x<0)putchar('-'),x=-x;
        do{
            write_st[++write_top]=x%10;
            x/=10;
        }while(x);
        while(write_top)putchar(write_st[write_top--]+'0');
    }
    void tomax(int &x,int y){
        if(x<y)x=y;
        return ;
    }
    void tomin(int &x,int y){
        if(x>y)x=y;
        return ;
    }
}
using namespace FastIO;
using namespace std;
const int N=1e5+5;
int n,m;
vector<int>e[N];
struct Query{
    int o1,o2,s,t,r;
}b[N];
bool checkin(int l,int r,int x){
    return l<=x&&x<=r;
}
namespace Subtask1{
int rt;
int getrk(int x,int y){
    if(x==rt){
        if(y==x)return 1;
        return 2;
    }else{
        if(y==x)return 1;
        if(y==rt)return 2;
        return 3;
    }
}
int getans(int x,int s,int t,int r){
    if(s==t)return getrk(x,s)<=r;
    int res=0;
    if(s!=rt)res+=(getrk(x,s)<=r);
    res+=(getrk(x,rt)<=r);
    if(t!=rt)res+=(getrk(x,t)<=r);
    return res;
}
void solve(){
    rt=-1;
    for(int i=1;i<=n;i++)
        if(e[i].size()==n-1)rt=e[i].size();
    //如果 rt=x
    //那么 f(x,x)=1,f(x,v)=2
    //如果 rt \ne x
    //那么 f(x,x)=1,f(x,rt)=2,f(x,v)=3
    for(int i=1;i<=m;i++){
        if(b[i].o1==0&&b[i].o2==0)
            puts(getrk(b[i].s,b[i].t)<=b[i].r?"1":"0");
        else if(b[i].o1==0){
            write(getans(b[i].s,b[i].s,b[i].t,b[i].r)),Nxt;
        }else if(b[i].o2==0){
            int res=0;
            if(b[i].s!=rt)res+=getans(b[i].s,b[i].t,b[i].t,b[i].r);
            if(b[i].s!=b[i].t||b[i].s==rt)res+=getans(rt,b[i].t,b[i].t,b[i].r);
            if(b[i].t!=rt)res+=getans(b[i].t,b[i].t,b[i].t,b[i].r);
            write(res),Nxt;
        }else{
            int res=0;
            if(b[i].s!=rt)res+=getans(b[i].s,b[i].s,b[i].t,b[i].r);
            if(b[i].s!=b[i].t||b[i].s==rt)res+=getans(rt,b[i].s,b[i].t,b[i].r);
            if(b[i].t!=rt)res+=getans(b[i].t,b[i].s,b[i].t,b[i].r);
            write(res),Nxt;
        }
    }
}
}
namespace Subtask2{
#define ull unsigned long long
const int N=2005,base=2333;
int rk[N][N],f[N],fa[N];
vector<int>idx[N];
struct Node{
    int len;
    vector<int>val;
    vector<ull>pre;
    void clear(){
        len=0;
        val.clear();
        pre.clear();
    }
    void insert(int v){
        val.push_back(v);
    }
    void init(){
        len=val.size();
        sort(val.begin(),val.end());
        ull now=0;
        for(int i=0;i<len;i++){
            now=now*base+val[i];
            pre.push_back(now);
        }
    }
    bool operator <(const Node &T)const{
        int l=0,r=min(len,T.len)-1,res=-1;
        while(l<=r){
            int mid=l+r>>1;
            if(pre[mid]!=T.pre[mid]){
                res=mid;
                r=mid-1;
            }else l=mid+1;
        }
        if(~res)return val[res]<T.val[res];
        return len>T.len;
    }
    bool operator ==(const Node &T)const{
        if(len!=T.len)return false;
        return pre.back()==T.pre.back();
    }
}val[N];
void dfs(int u){
    f[u]=1;
    for(int v:e[u]){
        if(v==fa[u])continue;
        fa[v]=u;
        dfs(v);
        tomax(f[u],f[v]+1);
    }
}
bool cmp(int x,int y){
    return val[x]<val[y];
}
void solve(){
    for(int rt=1;rt<=n;rt++){
        fa[rt]=0;
        dfs(rt);
        for(int i=1;i<=n;i++)
            idx[i].clear();
        // if(rt==2){
        //     for(int i=1;i<=n;i++)
        //         write(f[i]),Spa;
        //     Nxt;
        // }
        for(int i=1;i<=n;i++)
            idx[f[i]].push_back(i);
        // if(rt==2){
        //     for(int i=1;i<=n;i++){
        //         for(int x:idx[i])write(x),Spa;
        //         Nxt;
        //     }
        // }
        
        for(int x:idx[1])rk[rt][x]=n;
        int now=n;
        for(int i=2;i<=n;i++){
            if(idx[i].empty())continue;
            for(int x:idx[i]){
                val[x].clear();
                for(int v:e[x]){
                    if(v==fa[x])continue;
                    val[x].insert(rk[rt][v]);
                }
                val[x].init();
            }
            sort(idx[i].begin(),idx[i].end());
            reverse(idx[i].begin(),idx[i].end());
            rk[rt][idx[i][0]]=--now;
            // if(rt==2)cout<<i<<' '<<rk[rt][1]<<'\n';
            for(int j=1;j<idx[i].size();j++){
                // if(rt==2)cout<<idx[i][j]<<' ';
                if(val[idx[i][j]]==val[idx[i][j-1]])rk[rt][idx[i][j]]=now;
                else rk[rt][idx[i][j]]=--now;
            }
        }
        // if(rt==2){
        //     for(int i=1;i<=n;i++)write(rk[2][i]),Spa;
        //     Nxt;
        // }
        int mi=0x3f3f3f3f;
        for(int i=1;i<=n;i++)
            tomin(mi,rk[rt][i]);
        mi--;
        for(int i=1;i<=n;i++)rk[rt][i]-=mi;
    }
    // for(int i=1;i<=n;i++){
    //     for(int j=1;j<=n;j++)write(rk[i][j]),Spa;
    //     Nxt;
    // }
    for(int i=1;i<=m;i++){
        if(rk[b[i].s][b[i].t]<=b[i].r)puts("1");
        else puts("0");
    }
}
}
namespace Subtask3{
int cnt_dfn;
int dep[N],top[N],siz[N],son[N],fa[N],dfn[N];
void dfs(int u){
    siz[u]=1;
    for(int v:e[u]){
        if(v==fa[u])continue;
        fa[v]=u;
        dep[v]=dep[u]+1;
        dfs(v);
        siz[u]+=siz[v];
        if(siz[son[u]]<siz[v])
            son[u]=v;
    }
}
void redfs(int u){
    dfn[++cnt_dfn]=u;
    if(son[u]){
        top[son[u]]=top[u];
        redfs(son[u]);
    }
    for(int v:e[u]){
        if(v==fa[u]||v==son[u])continue;
        top[v]=v;
        redfs(v);
    }
}
int LCA(int u,int v){
    while(top[u]!=top[v]){
        if(dep[top[u]]>dep[top[v]])u=fa[top[u]];
        else v=fa[top[v]];
    }
    return dep[u]<dep[v]?u:v;
}
void solve(){
    dfs(1);
    top[1]=1;
    redfs(1);
    for(int i=1;i<=m;i++){
        if(b[i].o1==1&&b[i].o2==1){
            int lca=LCA(b[i].s,b[i].t);
            write(dep[b[i].s]+dep[b[i].t]-2*dep[lca]+1),Nxt;
        }else puts("1");
    }
}
}
signed main(){
    int type,t;
    read(type);
    read(n);
    for(int i=2,u,v;i<=n;i++){
        read(u),read(v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    read(m);
    for(int i=1;i<=m;i++)
        read(b[i].s),read(b[i].t),read(b[i].o1),read(b[i].o2),read(b[i].r);
    // cout<<b[16].s<<' '<<b[20]
    Subtask1::solve();
}