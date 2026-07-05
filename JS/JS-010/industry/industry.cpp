#include <bits/stdc++.h>
#define F(i,l,r) for(int i=(l);i<=(r);i++)
#define DF(i,l,r) for(int i=(l);i>=(r);i--)
#define SZ(x) (int)x.size()-1
#define all(x) x.begin(),x.end()
#define ms(x,y) memset(x,y,sizeof(x))
#define pb push_back
using namespace std;
typedef long long LL;
typedef unsigned long long ull;
typedef pair<int,int> pii;
template<typename T> void chkmin(T &x,T y){ x=min(x,y);}
template<typename T> void chkmax(T &x,T y){ x=max(x,y);}
template<typename T> void read(T &x){
    x=0;int r=1;char ch=getchar();
    for(;!isdigit(ch);ch=getchar()) if(ch=='-') r=-1;
    for(;isdigit(ch);ch=getchar()) x=(x<<1)+(x<<3)+ch-48;
    x*=r;
}
const int N=100010;
int tid,n,m,in[N];
vector<int> G[N],gx[N];
int fa[N],L[N],R[N],clk,rv[N];
void dfs(int u){
    L[u]=++clk,rv[clk]=u;
    for(int v:G[u]) if(v!=fa[u]) fa[v]=u,dfs(v);
    R[u]=clk;
}
vector<int> xl[N];
struct Info{
    int id;
    bool operator <(Info ano)const{
        int l1=xl[id].size(),l2=xl[ano.id].size();
        F(i,0,min(l1,l2)-1){
            if(xl[id][i]<xl[ano.id][i]) return 0;
            if(xl[id][i]>xl[ano.id][i]) return 1;
        }
        if(l1<l2) return 0;if(l1>l2) return 1;
        return id>ano.id;
    }
};
priority_queue<Info> pq;
int ord[N];
bool eq(int x,int y){
    int l1=xl[x].size(),l2=xl[y].size();
    if(l1!=l2) return 0;
    F(i,0,l1-1) if(xl[x][i]!=xl[y][i]) return 0;
    return 1;
}
int val[N],tms[N],qwq[2010][2010];
bool tag[N];
int dep[N],st[N<<1][18],lg[N<<1],fir[N],cnt;
void dfs0(int u){
    dep[u]=dep[fa[u]]+1,st[++cnt][0]=u,fir[u]=cnt;
    for(int v:G[u]) if(v!=fa[u]) fa[v]=u,dfs0(v),st[++cnt][0]=u;
}
int Lca(int x,int y){
    x=fir[x],y=fir[y];
    if(x>y) swap(x,y);
    int k=lg[y-x+1];
    if(dep[st[x][k]]<dep[st[y-(1<<k)+1][k]]) return st[x][k];
    return st[y-(1<<k)+1][k];
}
int Dis(int x,int y){ return dep[x]+dep[y]-2*dep[Lca(x,y)]+1;}
int qryrk(int x,int y,int zx){
    if(x==y) return 1;
    if(x==zx) return 2;
    if(y==zx) return 2;
    return 3;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    read(tid),read(n);
    F(i,1,n-1){
        int x,y;read(x),read(y);
        G[x].pb(y),G[y].pb(x);
    }
    if(tid==1){
        int zx;F(i,1,n) if(G[i].size()==n-1) zx=i;
        read(m);
        while(m--){
            int s,t,ox,oy,r;read(s),read(t),read(ox),read(oy),read(r);
            vector<int> pas;pas.pb(s);
            if(s!=t){
                if(s!=zx&&t!=zx) pas.pb(zx);
                pas.pb(t);
            }
            int ans=0;
            if(!ox&&!oy) ans=qryrk(s,t,zx)<=r;
            else if(!ox&&oy) F(i,0,SZ(pas)) ans+=qryrk(s,pas[i],zx)<=r;
            else if(ox&&!oy) F(i,0,SZ(pas)) ans+=qryrk(pas[i],t,zx)<=r;
            else F(i,0,SZ(pas)) F(j,0,SZ(pas)) ans+=qryrk(pas[i],pas[j],zx)<=r;
            printf("%d\n",ans);
        }
        exit(0);
    }
    if(tid==2){
        dfs0(1);
        F(i,2,cnt) lg[i]=lg[i>>1]+1;
        F(j,1,lg[cnt]) F(i,1,cnt-(1<<j)+1){
            st[i][j]=st[i+(1<<(j-1))][j-1];
            if(dep[st[i][j-1]]<dep[st[i][j]]) st[i][j]=st[i][j-1];
        }
        read(m);
        while(m--){
            int s,t,ox,oy,r;read(s),read(t),read(ox),read(oy),read(r);
            if(!ox&&!oy) printf("%d\n",(int)(s==t));
            else if(ox&&oy) printf("%d\n",Dis(s,t));
            else puts("1");
        }
        exit(0);
    }
    dfs(1);
    F(i,1,n){
        F(j,L[i]+1,R[i]) gx[rv[j]].pb(i);
        if(i>1){
            int cur=fa[i];
            while(cur>1) gx[cur+n].pb(i+n),tag[cur]=1,cur=fa[cur];
            F(j,2,L[i]-1) if(!tag[rv[j]]) gx[rv[j]].pb(i+n);
            F(j,R[i]+1,n) if(!tag[rv[j]]) gx[rv[j]].pb(i+n);
            cur=fa[i];
            while(cur>1) tag[cur]=0,cur=fa[cur];
        }
    }
    F(i,1,n*2) for(int j:gx[i]) in[j]++;
    F(i,1,n*2) if(i!=n+1&&!in[i]) pq.push({i});
    int las=0,cnt=0;
    while(!pq.empty()){
        int u=pq.top().id;pq.pop();
        ord[u]=(!las||!eq(las,u))?++cnt:cnt,las=u;
        for(int v:gx[u]){
            xl[v].pb(ord[u]);
            if(!(--in[v])) reverse(all(xl[v])),pq.push({v});
        }
    }
    F(i,1,n){
        F(j,1,n) val[j]=ord[j];
        int cur=i;
        while(cur>1) val[fa[cur]]=ord[cur+n],cur=fa[cur];
        F(j,1,cnt+1) tms[j]=0;
        F(j,1,n) if(i!=j) tms[val[j]]++;
        DF(j,cnt,1) tms[j]+=tms[j+1];
        qwq[i][i]=1;
        F(j,1,n) qwq[i][j]=tms[val[j]+1]+2;
    }
    read(m);
    while(m--){
        int s,t,ox,oy,r;read(s),read(t),read(ox),read(oy),read(r);
        printf("%d\n",(int)(qwq[s][t]<=r));
    }
    return 0;
}
