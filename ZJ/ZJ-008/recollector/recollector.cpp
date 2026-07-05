#include<bits/stdc++.h>
using namespace std;
typedef uint32_t u32;
typedef uint64_t u64;
typedef pair<u32,u32> pii;
constexpr int N=5005,P=998244353;
inline u32 dec(const u32 x){return min(x,x-P);}

inline pii operator+(const pii&u,const pii&v){
    return pii(dec(u.first+v.first),dec(u.second+v.second));
}
inline pii operator*(const pii&u,const pii&v){
    return pii((u64)u.first*v.first%P,((u64)u.first*v.second+(u64)u.second*v.first)%P);
}
inline pii operator+(const pii&u,const u32 x){
    return pii(u.first,(u.second+(u64)u.first*x)%P);
}
inline pii operator*(const pii&u,const u32 x){
    return pii((u64)u.first*x%P,(u64)u.second*x%P);
}

int n,siz[N],mind[N],maxd[N];
vector<int> G[N];
pii f[N][N];
u32 inv[N];

inline string trans(const u32 x){
    if(x==0)return "0";
    for(int i=1;i<N;i++){
        for(int j=1;j<=i;j++){
            if((u64)i==(u64)x*j%P)return to_string(i)+"/"+to_string(j);
            if((u64)j==(u64)x*i%P)return to_string(j)+"/"+to_string(i);
        }
    }
    return "unknown("+to_string(x)+")";
}

struct info{
    pii a[N];
    int l,r;
    inline void clear(){
        l=0,r=0;
        a[0]=pii(1,0);
    }
    inline void load(pii *b,int x,int y){
        l=x,r=y;
        copy(b+l,b+r+1,a+l);
    }
    inline void merge(info&o){
        static pii tmp[N];
        fill(tmp+l+o.l,tmp+r+o.r+1,pii(0,0));
        for(int i=l;i<=r;i++)for(int j=o.l;j<=o.r;j++)
            tmp[i+j]=tmp[i+j]+a[i]*o.a[j];
        l+=o.l,r+=o.r;
        copy(tmp+l,tmp+r+1,a+l);
    }
    inline void merge(info&u,info&v){
        l=u.l+v.l,r=u.r+v.r;
        fill(a+l,a+r+1,pii(0,0));
        for(int i=u.l;i<=u.r;i++)
            for(int j=v.l;j<=v.r;j++)
                a[i+j]=a[i+j]+u.a[i]*v.a[j];
    }
}pre[N],suf[N],h;

void init(int u){
    for(int v:G[u])G[v].erase(find(G[v].begin(),G[v].end(),u)),init(v);
}

void dfs(int u){
    if(G[u].empty()){
        siz[u]=1;
        maxd[u]=1;
        mind[u]=1;
        f[u][1]=pii(1,0);
        return;
    }
    int&L=mind[u]=N,&R=maxd[u]=0;
    siz[u]=1;
    for(int v:G[u]){
        dfs(v);
        siz[u]+=siz[v];
        L=min(L,mind[v]+1);
        R=max(R,maxd[v]+1);
    }
    sort(G[u].begin(),G[u].end(),[&](int x,int y){return maxd[x]-mind[x]<maxd[y]-mind[y];});
    size_t m=G[u].size();
    suf[m].clear();
    pre[0].clear();
    for(size_t i=0;i<m;i++){
        const int v=G[u][i];
        if(i){
            suf[i].load(f[v],mind[v],maxd[v]);
        }
        if(i+1<m){
            pre[i+1].load(f[v],mind[v],maxd[v]);
            pre[i+1].merge(pre[i]);
        }
    }
    for(size_t i=m-1;i;i--){
        suf[i].merge(suf[i+1]);
    }
    fill(f[u]+L,f[u]+R+1,pii(0,0));
    for(size_t i=0;i<m;i++){
        const int v=G[u][i];
        h.merge(pre[i],suf[i+1]);
        for(int x=mind[v];x<=maxd[v];x++)
            for(int y=h.l;y<=h.r;y++){
                f[u][x+1]=(f[u][x+1]+(f[v][x]+(u32)(siz[u]-siz[v]-1))*h.a[y]*(u32)((u64)inv[x+y]*x%P));
            }
    }
    // for(int i=mind[u];i<=maxd[u];i++){
    //     fprintf(stderr,"f[%d][%d] = (%s, %s)\n",u,i,trans(f[u][i].first).c_str(),trans(f[u][i].second).c_str());
    // }
}

void solve(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++)vector<int>().swap(G[i]);
    for(int i=1,u,v;i<n;i++)scanf("%d%d",&u,&v),G[u].push_back(v),G[v].push_back(u);
    init(1);
    dfs(1);
    u32 ans=0;
    for(int i=mind[1];i<=maxd[1];i++){
        ans=dec(ans+f[1][i].second);
    }
    printf("%u\n",ans);
}

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[0]=inv[1]=1;
    for(int i=2;i<N;i++)inv[i]=(u64)(P-P/i)*inv[P%i]%P;
    int T; scanf("%*d%d",&T);
    while(T--)solve();
    return 0;
}