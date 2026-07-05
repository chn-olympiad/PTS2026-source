#include<bits/stdc++.h>
using namespace std;
#define pii pair<int,int>
#define mpr make_pair
typedef unsigned long long ull;
const ull base=499;
const int N=1e5+5,K=18;

int read(){
    int ans=0;
    char c=getchar();
    bool f=0;
    for(;!isdigit(c);c=getchar())if(c=='-')f=1;
    for(;isdigit(c);c=getchar())ans=(ans<<=1)+(ans<<2)+(c^48);
    return f?-ans:ans;
}

void print(int x){
    if(x<0)x=-x,putchar('-');
    if(x>9)print(x/10);
    putchar(x%10|48);
}

int n,h[N],m;
struct edge{
    int nxt,to;
}e[N<<1];

void adde(int u,int v){
    static int i=0;
    e[++i]={h[u],v};
    h[u]=i;
}

namespace solve2{
    namespace tr{
        int id[N],st[N][K],tot,f[N],d[N],lg[N];

        void dfs(int u,int fa){
            f[u]=fa;d[u]=d[fa]+1;id[u]=++tot;st[tot][0]=u;
            for(int i=h[u],v;i;i=e[i].nxt){
                v=e[i].to;if(v==fa)continue;
                dfs(v,u);
            }
        }

        int dmin(int x,int y){
            return d[x]<d[y]?x:y;
        }

        void init(){
            dfs(1,0);
            for(int i=2;i<=n;++i)
                lg[i]=lg[i>>1]+1;
            for(int j=1;j<=lg[n];++j)
                for(int i=1;i+(1<<j)-1<=n;++i)
                    st[i][j]=dmin(st[i][j-1],st[i+(1<<j-1)][j-1]);
        }
        
        int lca(int x,int y){
            if(x==y)return x;
            x=id[x],y=id[y];
            if(x>y)swap(x,y);++x;
            int k=lg[y-x+1];
            return f[dmin(st[x][k],st[y-(1<<k)+1][k])];
        }
    }

    void solve(){
        n=read();
        for(int i=1,u,v;i<n;++i)
            u=read(),v=read(),adde(u,v),adde(v,u);
        tr::init();
        m=read();
        for(int i=1;i<=m;++i){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            if(!ox&&!oy)
                print(s==t),putchar('\n');
            else if(!ox||!oy)
                puts("1");
            else {
                int l=tr::lca(s,t);
                // cout<<" s:"<<s<<" t:"<<t<<" l:"<<l<<" d:"<<tr::d[s]<<" dt:"<<tr::d[t]<<" dl:"<<tr::d[l]<<endl;
                int ans=tr::d[s]+tr::d[t]-tr::d[l]*2+1;
                print(ans);putchar('\n');
            }
        }
    }
}

namespace solve1{
    int rt=0;

    bool work(int x,int y,int r){
        if(x==rt){
            if(r>=2)return 1;
            else if(x==y)return 1;
            else return 0;
        }
        else{
            if(r>=3)return 1;
            else if(r>=2&&y==rt)return 1;
            else if(y==x)return 1;
            else return 0;
        }
    }

    vector<int> getline(int s,int t){
        vector<int> ans;
        ans.push_back(s);
        if(s==t){
            return move(ans);
        }
        if(s!=rt)ans.push_back(rt);
        if(t!=rt)ans.push_back(t);
        return move(ans);
    }

    void solve(){
        n=read();
        int u1=read(),v1=read(),u2=read(),v2=read();
        if(u1==u2||u1==v2)rt=u1;
        else rt=v1;
        for(int i=3;i<n;++i)read(),read();
        m=read();
        for(int i=1;i<=m;++i){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            vector<int> ss,tt;
            if(ox)ss=getline(s,t);
            else ss.push_back(s);
            if(oy)tt=getline(s,t);
            else tt.push_back(t);
            int ans=0;
            for(int i:ss)
                for(int j:tt)
                    ans+=work(i,j,r);
            print(ans);putchar('\n');
        }
    }
}

namespace solve3{
    struct node{
        int id;
        vector<pii> a;
        bool operator<(const node &n1)const{
            for(int i=0;i<a.size()&&i<n1.a.size();++i){
                if(a[i]!=n1.a[i])return a[i]<n1.a[i];
            }
            return a.size()<n1.a.size();
        }
        bool operator==(const node &n1)const{
            if(a.size()!=n1.a.size())return 0;
            for(int i=0;i<a.size()&&i<n1.a.size();++i){
                if(a[i]!=n1.a[i])return 0;
            }
            return 1;
        }

        void sor(){
            sort(a.begin(),a.end(),[](pii a,pii b){return a>b;});
        }

        void clear(){
            id=0;a.clear();
        }
    }b[N];
    int len[N],f[N],p[N],lp[N],pm[N],ans[N],qr[N],sum[N];
    vector<int> a[N];
    vector<pii> q[N];

    void dfs(int u,int fa){
        f[u]=fa;len[u]=1;
        for(int i=h[u],v;i;i=e[i].nxt){
            v=e[i].to;if(v==fa)continue;
            dfs(v,u);
            len[u]=max(len[u],len[v]+1);
        }
        a[len[u]].push_back(u);
    }

    void init(int rt){
        for(int i=1;i<=n;++i)a[i].clear();
        dfs(rt,0);
        for(int i=1;i<=len[rt];++i){
            int cnt=0;
            for(int u:a[i]){
                b[++cnt].clear();
                b[cnt].id=u;
                for(int i=h[u],v;i;i=e[i].nxt){
                    v=e[i].to;if(v==f[u])continue;
                    b[cnt].a.push_back(mpr(len[v],p[v]));
                }
                b[cnt].sor();
            }
            sort(b+1,b+cnt+1);
            p[b[1].id]=1;
            for(int i=2,pd=1;i<=cnt;++i){
                if(b[i]==b[i-1])p[b[i].id]=pd;
                else p[b[i].id]=++pd;
            }
            lp[i]=p[b[cnt].id];
        }
        for(int i=len[rt],s=0;i>=1;--i){
            int cc=0;
            for(int u:a[i]){
                ++cc;
                sum[p[u]]++;
            }
            for(int j=lp[i]-1;j>=1;--j)sum[j]+=sum[j+1];
            for(int u:a[i]){
                pm[u]=sum[p[u]+1]+s+1;
            }
            for(int j=1;j<=lp[i];++j)sum[j]=0;
            s+=cc;
        }
    }

    void solve(){
        n=read();
        for(int i=1,u,v;i<n;++i)
            u=read(),v=read(),adde(u,v),adde(v,u);
        m=read();
        for(int i=1;i<=m;++i){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            qr[i]=r;
            q[s].push_back(mpr(t,i));
        }
        for(int i=1;i<=n;++i){
            init(i);
            for(pii t:q[i]){
                ans[t.second]=pm[t.first]<=qr[t.second];
            }
        }
        for(int i=1;i<=m;++i){
            print(ans[i]);putchar('\n');
        }
    }
}

signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c=read();
    if(c<=1)
        solve1::solve();
    else if(c==2)
        solve2::solve();
    else
        solve3::solve();
    return 0;
}