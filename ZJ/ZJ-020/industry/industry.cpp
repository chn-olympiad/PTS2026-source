#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef vector<int> vi;
const int N=300005,p1=1e9+7,p2=1e9+9,bs=N;
int c,n,m,f[N],cn,g[N],h[N],an[N],id[N],po[N],t[N],in[N],ot[N],dfc,ft[N][20],de[N];
int pe[N];
vi vc[N],ve[N],h1[N],h2[N];
unordered_map<LL,int>mp;unordered_map<int,int>m1[N];
int cmp(int x,int y){//x>y?1:0
    if(x==y)return 0;
    if(!x)return 0;if(!y)return 1;
    if(pe[x]!=pe[y])return pe[x]>pe[y];
    // if(pe[x]&&pe[y]&&in[y]>=in[x]&&in[y]<=ot[x])return 1;
    // if(pe[x]&&pe[y]&&in[x]>=in[y]&&in[x]<=ot[y])return 0;
    if(m1[x].count(y))return m1[x][y];
    int l=0,r=min(ve[x].size(),ve[y].size());
    while(l<r){
        int md=l+r>>1;
        if(h1[x][md]!=h1[y][md]||h2[x][md]!=h2[y][md])r=md;else l=md+1;
    }
    m1[x][y]=cmp(ve[x][l],ve[y][l]);
    //printf("%d %d %d\n",x,y,m1[x][y]);
    return m1[x][y];
}
int get(vi o,int z){
    o.push_back(0);sort(o.begin(),o.end(),cmp);int s1=0,s2=0;
    for(int i=0;i<o.size();++i)s1=(1ll*s1*bs+o[i]+1)%p1,s2=(1ll*s2*bs+o[i]+1)%p2;
    if(mp.count(1ll*s1*p2+s2))return mp[1ll*s1*p2+s2];
    mp[1ll*s1*p2+s2]=++cn;
    for(int i=0;i<o.size();++i)pe[cn]=max(pe[cn],pe[o[i]]+1);
    ve[cn]=o;s1=s2=0;h1[cn].resize(o.size());h2[cn].resize(o.size());
    for(int i=0;i<o.size();++i)s1=(1ll*s1*bs+o[i])%p1,
    s2=(1ll*s2*bs+o[i])%p2,h1[cn][i]=s1,h2[cn][i]=s2;
    //for(auto i:ve[cn])printf("%d ",i);printf("[%d]\n",cn);
    return cn;
}
void dfs(int x,int fa){
    ft[x][0]=fa;vi o={};in[x]=++dfc;de[x]=de[fa]+1;
    for(int i=1;i<=18;++i)ft[x][i]=ft[ft[x][i-1]][i-1];
    for(auto y:vc[x])if(y!=fa)dfs(y,x),o.push_back(f[y]);
    f[x]=get(o,x);ot[x]=dfc;
}
void df(int x,int fa){
    vi o={};
    for(auto y:vc[x])o.push_back(y==fa?g[x]:f[y]);
    h[x]=get(o,0);
    for(auto y:vc[x])if(y!=fa){
        o={};
        for(auto z:vc[x])if(z!=y)o.push_back(z==fa?g[x]:f[z]);
        g[y]=get(o,0);df(y,x);
    }
}
void add(int x,int y){for(;x<=cn;x+=x&-x)t[x]+=y;}
int qr(int x){int y=0;for(;x;x-=x&-x)y+=t[x];return y;}
struct nd{int t,r,id;};vector<nd>q[N];
int gt(int x,int y){
    for(int i=18;i>=0;--i)if(de[ft[x][i]]>de[y])x=ft[x][i];
    return x;
}
int get(int x,int y){
    if(x==y)return po[h[x]];
    if(in[x]>=in[y]&&in[x]<=ot[y])return po[g[gt(x,y)]];
    return po[f[y]];
}
void ds(int x,int fa){
    for(auto i:q[x])an[i.id]=qr(get(x,i.t)-1)<i.r;
    for(auto y:vc[x])if(y!=fa){
        add(get(x,y),-1);add(get(y,y),1);
        add(get(y,x),1);add(get(x,x),-1);
        ds(y,x);
        add(get(x,y),1);add(get(y,y),-1);
        add(get(y,x),-1);add(get(x,x),1);
    }
}
void dfs1(int x,int fa){
    ft[x][0]=fa;in[x]=++dfc;de[x]=de[fa]+1;
    for(int i=1;i<=18;++i)ft[x][i]=ft[ft[x][i-1]][i-1];
    for(auto y:vc[x])if(y!=fa)dfs1(y,x);ot[x]=dfc;
}
int lca(int x,int y){
    if(de[x]<de[y])swap(x,y);
    for(int i=18;i>=0;--i)if(de[ft[x][i]]>=de[y])x=ft[x][i];
    if(x==y)return x;
    for(int i=18;i>=0;--i)if(ft[x][i]!=ft[y][i])x=ft[x][i],y=ft[y][i];
    return ft[x][0];
}
int len(int x,int y){return de[x]+de[y]-2*de[lca(x,y)];}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin>>c>>n;
    for(int i=1,x,y;i<n;++i)cin>>x>>y,vc[x].push_back(y),vc[y].push_back(x);
    if(c==2){
        dfs1(1,0);
        cin>>m;
        for(int s,t,ox,oy,r;m--;){
            cin>>s>>t>>ox>>oy>>r;
            if(ox+oy==1)printf("1\n");
            else if(ox&&oy)printf("%d\n",len(s,t)+1);
            else printf("%d\n",s==t);
        }
        return 0;
    }
    mp[0]=0;dfs(1,0);g[1]=0;df(1,0);
    for(int i=1;i<=cn;++i)id[i]=i;
    sort(id+1,id+1+cn,cmp);
    for(int i=1;i<=cn;++i)po[id[i]]=i;
    for(int i=1;i<=n;++i)add(get(1,i),1);
    cin>>m;
    for(int i=1,s,t,ox,oy,r;i<=m;++i)cin>>s>>t>>ox>>oy>>r,q[s].push_back({t,r,i});
    ds(1,0);
    for(int i=1;i<=m;++i)printf("%d\n",an[i]);
    return 0;
}