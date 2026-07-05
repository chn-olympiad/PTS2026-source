#include <bits/stdc++.h>
#define int long long
#define vector basic_string
#define pii array<int,2>
using namespace std;
int read(){
    int s=0,f=1;
    char ch=getchar();
    while(!isdigit(ch)){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        s=s*10+(ch-'0');
        ch=getchar();
    }
    return s*f;
}
int c,n,rt,q;
vector<int>e[100010];
namespace s1{
    vector<int>qs,qt;
    int ans;
    void solve1(){
        for(int i=1;i<=n;i++) if(e[i].size()+1==n) rt=i;
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            ans=0;
            qs.clear(),qt.clear();
            if(!ox) qs+=s;
            else{
                if(s==t) qs+=s;
                else{
                    qs+=s,qs+=t;
                    if(s!=rt&&t!=rt) qs+=rt;
                }
            }
            if(!oy) qt+=t;
            else{
                if(s==t) qt+=s;
                else{
                    qt+=s,qt+=t;
                    if(s!=rt&&t!=rt) qt+=rt;
                }
            }
            for(int u:qs) for(int v:qt){
                int rk=0;
                if(u==v) rk=1;
                else if(rt==u||rt==v) rk=2;
                else rk=3;
                ans+=(rk<=r);
            }
            printf("%lld\n",ans);
        }
    }
}
namespace s2{
    int st[18][100010],dep[100010],dfn[100010],tot;
    void dfs(int u,int fa){
        st[0][dfn[u]=++tot]=fa;
        dep[u]=dep[fa]+1;
        for(int v:e[u]){
            if(v==fa) continue;
            dfs(v,u);
        }
    }
    inline int gx(int u,int v){return dep[u]<dep[v]?u:v;}
    int lca(int u,int v){
        if(u==v) return u;
        if((u=dfn[u])>(v=dfn[v])) swap(u,v);
        int len=__lg(v-u);
        return gx(st[len][u+1],st[len][v-(1<<len)+1]);
    }
    int dis(int u,int v){return dep[u]+dep[v]-2*dep[lca(u,v)]+1;}
    void solve2(){
        dfs(1,0);
        for(int i=1;1<<i<=n;i++)
            for(int j=1;j+(1<<i)-1<=n;j++)
                st[i][j]=gx(st[i-1][j],st[i-1][j+(1<<i-1)]);
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            if(!ox&&!oy){
                printf("%lld\n",(int)(s==t));
                continue ;
            }
            if(ox&&oy){
                printf("%lld\n",dis(s,t));
                continue;
            }
            puts("1");
        }
    }
}
namespace s3{
    const int mod1=984703763,mod2=809648263;
    const int bas1=945209,bas2=1037963;
    pii operator *(pii a,pii b){return {a[0]*b[0]%mod1,a[1]*b[1]%mod2};}
    pii operator +(pii a,pii b){return {(a[0]+b[0])%mod1,(a[1]+b[1])%mod2};}
    pii operator -(pii a,pii b){return {(a[0]+mod1-b[0])%mod1,(a[1]+mod2-b[1])%mod2};}
    pii ma(int x,int y){return {x,y};}
    vector<int> h[100010];
    vector<pii> hs[100010];
    vector<int> pd[100010];
    pii pw[100010];
    int g[2010][2010],p[100010],rk[100010];
    int fa[100010],dep[100010];
    void dfs(int u,int fat){
        fa[u]=fat,dep[u]=1;
        for(int v:e[u]){
            if(v==fat) continue;
            dfs(v,u),dep[u]=max(dep[u],dep[v]+1);
        }
    }
    pii query(int u,int l,int r){
        return (hs[u][r]-(l==0?ma(0ll,0ll):hs[u][l-1]))*pw[n-l];
    }
    bool cmp(int u,int v){
        if(dep[u]!=dep[v]) return dep[u]>dep[v];
        if(dep[u]==1) return 0;
        int len=min(h[u].size(),h[v].size());
        if(query(u,0,len-1)==query(v,0,len-1)) return h[u].size()>h[v].size();
        static int l,r,res,mid;
        l=0,r=len-1,res=0;
        while(l<=r){
            mid=l+r>>1;
            if(query(u,0,mid)==query(v,0,mid)) res=mid,l=mid+1;
            else r=mid-1;
        }
        return h[u][res+1]<h[v][res+1];
    }
    void solve(int rt,int op){
        dfs(rt,0);
        for(int i=0;i<=n+1;i++) p[i]=rk[i]=0,pd[i].clear(),h[i].clear(),hs[i].clear();
        for(int i=1;i<=n;i++) p[dep[i]]++,pd[dep[i]]+=i;
        for(int i=n;~i;i--) p[i]+=p[i+1];
        for(int v:pd[1]) rk[v]=p[2]+1;
        for(int i=2;i<=n;i++){
            if(pd[i].empty()) continue;
            for(int u:pd[i]){
                for(int v:e[u])
                    if(v!=fa[u])
                        h[u]+=rk[v];
                sort(h[u].begin(),h[u].end());
                hs[u].resize(h[u].size());
                for(int j=0;j<h[u].size();j++){
                    if(j) hs[u][j]=hs[u][j-1];
                    else hs[u][j]=ma(0ll,0ll);
                    hs[u][j]=hs[u][j]+ma(h[u][j]+1,h[u][j]+1)*pw[j];
                }
            }
            sort(pd[i].begin(),pd[i].end(),cmp);
            for(int j=0;j<pd[i].size();j++){
                ++p[i+1];
                if(j&&query(pd[i][j-1],0,hs[pd[i][j-1]].size()-1)==query(pd[i][j],0,hs[pd[i][j]].size()-1))
                    rk[pd[i][j]]=rk[pd[i][j-1]];
                else rk[pd[i][j]]=p[i+1];
            }
        }
        if(op==1)
            for(int i=1;i<=n;i++)
                g[rt][i]=rk[i];
    }
    void dfs2(int u,int fat){
        fa[u]=fat,dep[u]=dep[fat]+1;
        for(int v:e[u]){
            if(v==fat) continue;
            dfs2(v,u);
        }
    }
    void solve3(){
        dfs2(1,0);
        int ss=max_element(dep+1,dep+1+n)-dep;
        dfs(ss,0);
        int st=max_element(dep+1,dep+1+n)-dep;
        int rt=0,pc=dep[st]/2;
        if(dep[st]&1){
            int ee=dep[st]>>1;
            while(ee--) st=fa[st];
            rt=st;
            solve(rt,0);
        }
        dfs(1,0);
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            if(s==t) puts("1");
            else{
                if(s==rt) printf("%lld\n",(int)(rk[t]<=r));
                else{
                    if(t==fa[s]) printf("%lld\n",(int)(dep[s]<=pc));
                    else printf("%lld\n",(int)(dep[t]>pc));
                }
            }
        }
    }
    void solve4(){
        pw[0]={1,1};
        for(int i=1;i<=n;i++) pw[i]=pw[i-1]*ma(bas1,bas2);
        for(int i=1;i<=n;i++) solve(i,1);
        // for(int i=1;i<=n;i++,puts(""))
        //     for(int j=1;j<=n;j++)
        //         printf("%lld ",g[i][j]);
        // return ;
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            printf("%lld\n",(int)(g[s][t]<=r));
        }
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=read(),n=read();
    for(int i=1,u,v;i<n;i++){
        u=read(),v=read();
        e[u]+=v,e[v]+=u;
    }
    q=read();
    if(c==1){s1::solve1();return 0;}
    if(c==2){s2::solve2();return 0;}
    if(c<=4){s3::solve3();return 0;}
    if(c<=8){s3::solve4();return 0;}
    return 0;
}