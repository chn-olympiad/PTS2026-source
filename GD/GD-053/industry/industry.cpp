#include<bits/stdc++.h>
#define mod 998244353
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read(){
    int x=0,fl=1;char ch=getchar();
    while(ch<'0'||ch>'9')ch=getchar();
    while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
    return x*fl;
}
const int maxn=100010;

int cid;
inline int ksm(int a,int b=mod-2){
    int ans=1;
    while(b){
        if(b&1)ans=1ll*ans*a%mod;
        a=1ll*a*a%mod;
        b>>=1;
    }
    return ans;
}
int n,q;
vector<int> e[maxn];
int fa[maxn];
int id1[maxn],id2[maxn],idx;
pii pos[maxn<<1];
int id[maxn<<1],rk[maxn<<1],tot;
inline int get1(int u,int fa){
    if(!id1[u])id1[u]=++idx,pos[idx]={u,fa};
    return id1[u];
}
inline int get2(int u,int fa){
    if(!id2[fa])id2[fa]=++idx,pos[idx]={u,fa};
    return id2[fa];
}
inline int get(int x,int f){
    if(f==fa[x])return get1(x,f);
    else return get2(x,f);
}
int hsh[maxn<<1],x,y,bas,pw[maxn];
bool cmp1(int x,int fx,int y,int fy){
    int xx=hsh[get(x,fx)],yy=hsh[get(y,fy)];
    if(xx==yy)return 0;
    int i=0,j=0;
    if(e[x][i]==fx)i++;
    if(e[y][j]==fy)j++;
    while(i<e[x].size()&&j<e[y].size()){
        if(hsh[get(e[x][i],x)]!=hsh[get(e[y][j],y)]){
            return cmp1(e[x][i],x,e[y][j],y);
        }
        i++,j++;
        if(e[x][i]==fx)i++;
        if(e[y][j]==fy)j++;
    }
    if(i==e[x].size()&&j==e[y].size())return 0;
    return (i!=e[x].size());
}
vector<int> val[maxn];
int calc(vector<int> &a,int l,int r){
    // cout<<a.size()<<" "<<l<<" "<<r<<endl;
    return (a[r]+(l?mod-1ll*a[l-1]*pw[r-l+1]%mod:0))%mod;}
void fdnxt(int u,int v,int &p,int &q){
    int l=0,r=min((int)e[u].size()-1-p,(int)e[v].size()-1-q),res=r+1;
    while(l<=r){
        int mid=l+r>>1;
        if(calc(val[u],p,p+mid)==calc(val[v],q,q+mid))l=mid+1;
        else r=mid-1,res=mid;
    }
    p+=res,q+=res;
    // if(p<e[u].size()&&q<e[v].size()){
    //     for(int i=1;i<=res;i++)assert(hsh[get(e[u][p-i],u)]==hsh[get(e[v][q-i],v)]);
    //     assert(hsh[get(e[u][p],u)]!=hsh[get(e[v][q],v)]);
    // }
}
bool cmp(int x,int fx,int y,int fy){
    int xx=hsh[get(x,fx)],yy=hsh[get(y,fy)];
    if(xx==yy)return 0;
    int i=0,j=0;
    fdnxt(x,y,i,j);
    while(i<e[x].size()&&j<e[y].size()&&(e[x][i]==fx||e[y][j]==fy)){
        if(e[x][i]==fx)i++;
        if(e[y][j]==fy)j++;
        fdnxt(x,y,i,j);
    }
    if(i<e[x].size()&&j<e[y].size()){
        return cmp(e[x][i],x,e[y][j],y);
    }
    if(i==e[x].size()&&j==e[y].size())return 0;
    return (i!=e[x].size());
}
int dd[maxn];
void dfs(int u){
    dd[u]=dd[fa[u]]+1;
    int id=fa[u]?get1(u,fa[u]):0;
    hsh[id]=x;
    for(int v:e[u])if(v!=fa[u]){
        fa[v]=u;dfs(v);
        hsh[id]=1ll*hsh[id]*hsh[get1(v,u)]%mod;
    }
    (hsh[id]+=y)%=mod;
    for(int i=0;i<e[u].size();i++)if(e[u][i]==fa[u])swap(e[u][0],e[u][i]);
    if(fa[u])sort(e[u].begin()+1,e[u].end(),[&](int x,int y){return cmp1(x,u,y,u);});
    else sort(e[u].begin(),e[u].end(),[&](int x,int y){return cmp1(x,u,y,u);});
}
void dfs1(int u){
    int mul=x;
    if(fa[u])mul=1ll*mul*hsh[get2(fa[u],u)]%mod;
    for(int v:e[u])if(v!=fa[u])mul=1ll*mul*hsh[get1(v,u)]%mod;
    for(int v:e[u])if(v!=fa[u]){
        int id=get2(u,v);
        // cout<<u<<" "<<v<<" "<<id<<" "<<mul<<"\n";
        hsh[id]=(1ll*mul*ksm(hsh[get1(v,u)])+y)%mod;
        sort(e[v].begin(),e[v].end(),[&](int x,int y){return cmp1(x,v,y,v);});
        dfs1(v);
    }
}
int siz[maxn],dep[maxn],son[maxn];
void dfs2(int u){
    siz[u]=1;dep[u]=dep[fa[u]]+1;
    for(int v:e[u])if(v!=fa[u]){
        dfs2(v),siz[u]+=siz[v];
        if(siz[v]>siz[son[u]])son[u]=v;
    }
    for(int i=0;i<e[u].size();i++)if(e[u][i]==fa[u])e[u][i]=e[u].back(),e[u].pop_back();
    for(int i=0;i<e[u].size();i++)if(e[u][i]==son[u])swap(e[u][i],e[u][0]);
}
int dfn[maxn],rnk[maxn],tim,top[maxn];
void dfs2(int u,int lst){
    rnk[dfn[u]=++tim]=u;top[u]=lst;
    if(!son[u])return ;dfs2(son[u],lst);
    for(int v:e[u])if(v!=fa[u]&&v!=son[u])dfs2(v,v);
}
int st[maxn],tp;
bool in(int u,int v){return dfn[u]<=dfn[v]&&dfn[v]<dfn[u]+siz[u];}
int gpos(int u,int v){
    return *--upper_bound(e[u].begin(),e[u].end(),v,[&](int x,int y){return dfn[x]<dfn[y];});
}
#define mid ((l+r)>>1)
#define ls lc[nd]
#define rs rc[nd]
int num[maxn<<6],lc[maxn<<6],rc[maxn<<6],tidx;
int rt1[maxn],rt2[maxn];
void modif(int &nd,int l,int r,int p){
    int lst=nd;nd=++tidx;ls=lc[lst],rs=rc[lst],num[nd]=num[lst]+1;
    if(l==r)return ;
    if(p<=mid)modif(ls,l,mid,p);
    else modif(rs,mid+1,r,p);
}
int query(int nd,int l,int r,int p){
    if(!nd)return 0;
    if(r<=p)return num[nd];
    if(p<=mid)return query(ls,l,mid,p);
    else return num[ls]+query(rs,mid+1,r,p);
}
void dfs3(int u){
    if(fa[u]){
        rt1[u]=rt1[fa[u]];
        modif(rt1[u],1,tot,rk[get2(fa[u],u)]);
    }
    for(int v:e[u])if(v!=fa[u])dfs3(v);
}
int que(int l,int r,int v){
    if(l>r)return 0;
    return query(rt2[r],1,tot,v-1)-query(rt2[l-1],1,tot,v-1);}
int calc(int x,int y){
    if(x==y)return 1;
    int ans=2,tt=0;
    if(in(y,x))tt=rk[get(y,gpos(y,x))];
    else tt=rk[get1(y,fa[y])];
    ans+=query(rt1[x],1,tot,tt-1);
    ans+=que(dfn[x]+1,dfn[x]+siz[x]-1,tt);
    // for(int i=dfn[x]+1;i<dfn[x]+siz[x];i++)ans+=rk[get(rnk[i],fa[rnk[i]])]<tt;
    while(x){
        ans+=que(dfn[x]+siz[x],dfn[top[x]]+siz[top[x]]-1,tt);
        x=top[x];
        if(fa[x]){
            ans+=que(dfn[fa[x]]+1,dfn[x]-1,tt);
            ans+=que(dfn[x]+siz[x],dfn[fa[x]]+siz[fa[x]]-1,tt);
        }
        x=fa[x];
    }
    // while(fa[x]){
    //     // ans+=rk[get(fa[x],x)]<tt;
    //     for(int j=dfn[fa[x]]+1;j<dfn[x];j++)ans+=rk[get(rnk[j],fa[rnk[j]])]<tt;
    //     for(int j=dfn[x]+siz[x];j<dfn[fa[x]]+siz[fa[x]];j++)ans+=rk[get(rnk[j],fa[rnk[j]])]<tt;
    //     x=fa[x];
    // }
    return ans;
}
mt19937 rnd(0);
// time_t ST,ED;
void work(){
    // ST=clock();

    n=read();x=rnd()%mod,y=rnd()%mod;bas=rnd()%mod;
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        e[u].pb(v),e[v].pb(u);
    }
    dfs(1);
    dfs1(1);
    
    // pw[0]=1;for(int i=1;i<=n;i++)pw[i]=1ll*pw[i-1]*bas%mod;
    // for(int u=1;u<=n;u++){
    //     val[u].resize(e[u].size());
    //     for(int i=0,h=0;i<val[u].size();i++){
    //         h=(1ll*h*bas+hsh[get(e[u][i],u)])%mod;
    //         val[u][i]=h;
    //     }
    // }
    // for(int i=1;i<=idx;i++)cout<<pos[i].fi<<" "<<pos[i].se<<"\n";
    for(int i=1;i<=idx;i++)id[i]=i;
    stable_sort(id+1,id+idx+1,[&](int u,int v){return cmp1(pos[u].fi,pos[u].se,pos[v].fi,pos[v].se);});
    // for(int i=1;i<=idx;i++)cout<<id[i]<<" ";cout<<"\n";
    // for(int u=1;u<=n;u++){
    //     for(int v:e[u])cout<<u<<" "<<v<<" "<<hsh[get(u,v)]<<"\n";
    // }
    for(int l=1,r;l<=idx;l=r+1){
        r=l;while(r<idx&&!cmp1(pos[id[l]].fi,pos[id[l]].se,pos[id[r+1]].fi,pos[id[r+1]].se))r++;
        ++tot;for(int i=l;i<=r;i++)rk[id[i]]=tot;
    }

    dfs2(1),dfs2(1,1);
    dfs3(1);
    for(int i=2;i<=n;i++){
        modif(rt2[i]=rt2[i-1],1,tot,rk[get1(rnk[i],fa[rnk[i]])]);
    }

    // for(int i=1;i<=n;i++){
    //     for(int j=1;j<=n;j++)cout<<calc(i,j)<<" ";cout<<"\n";
    // }
    // cout<<idx<<"\n";
    // for(int i=1;i<=idx;i++)cout<<pos[i].fi<<" "<<pos[i].se<<" "<<rk[i]<<"\n";
    
    q=read();
    while(q--){
        int s=read(),t=read(),o1=read(),o2=read(),r=read(),ans=0;
        tp=0;
        int u=s,v=t;
        while(u!=v){
            if(dep[u]<dep[v])swap(u,v);
            st[++tp]=u;u=fa[u];
        }
        st[++tp]=u;
        for(int i=1;i<=tp;i++)if(st[i]==s)swap(st[1],st[i]);
        for(int i=1;i<=tp;i++)if(st[i]==t)swap(st[tp],st[i]);
        for(int i=1;i<=(o1?tp:1);i++){
            for(int j=(o2?1:tp);j<=tp;j++)if(calc(st[i],st[j])<=r)++ans;
        }
        printf("%d\n",ans);
    }
}

signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    // time_t st=clock();

    cid=read();
    int T=1;while(T--)work();
}