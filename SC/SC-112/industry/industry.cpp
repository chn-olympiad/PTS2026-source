#include<bits/stdc++.h>
using namespace std;
#define db(x...) fprintf(stderr,x)
const int N=1e5+5;
int n,m,tid;
vector<int> e[N];
namespace flw{
    int rt;
    bool check(){
        for(int i=1;i<=n;++i)
            if((int)e[i].size()==n-1) return 1;
        return 0;
    }
    int f(int x,int y){
        if(x!=rt){
            if(y==x) return 1;
            if(y==rt) return 2;
            return 3;
        }
        if(y==x) return 1;
        return 2;
    }
    int x[N],a,y[N],b;
    void slv(){
        for(int i=1;i<=n;++i)
            if((int)e[i].size()==n-1) rt=i;
        cin>>m;
        int s,t,p,q,r;
        while(m--){
            cin>>s>>t>>p>>q>>r;
            a=b=0;
            // db("%d %d,%d %d,%d,rt=%d\n",s,t,p,q,r,rt);
            if(p==1){
                if(s==rt&&t==rt) x[++a]=rt;
                else if(s==rt||t==rt) x[++a]=s,x[++a]=t;
                else x[++a]=s,x[++a]=t,x[++a]=rt;
            }else x[++a]=s;
            if(q==1){
                if(s==rt&&t==rt) y[++b]=rt;
                else if(s==rt||t==rt) y[++b]=s,y[++b]=t;
                else y[++b]=s,y[++b]=t,y[++b]=rt;
            }else y[++b]=t;
            // for(int i=1;i<=a;++i) db("%d%c",x[i]," \n"[i==a]);
            // for(int i=1;i<=b;++i) db("%d%c",y[i]," \n"[i==b]);
            int ans=0;
            for(int i=1;i<=a;++i)
                for(int j=1;j<=b;++j) ans+=(f(x[i],y[j])<=r);
            printf("%d\n",ans);
        }
    }
}
namespace R1{
    int st[20][N],dfn[N],ct,lg[N],dep[N];
    int gmn(int u,int v){ return dfn[u]<dfn[v]?u:v; }
    void dfs(int u,int fa){
        st[0][++ct]=fa,dfn[u]=ct;
        dep[u]=dep[fa]+1;
        for(auto v:e[u])
            if(v^fa) dfs(v,u);
    }
    void build(){
        dfs(1,0);
        lg[0]=-1;
        for(int i=1;i<=n;++i) lg[i]=lg[i>>1]+1;
        int l=lg[n];
        for(int i=1;i<=l;++i)
            for(int j=1;j+(1<<i)-1<=n;++j)
                st[i][j]=gmn(st[i-1][j],st[i-1][j+(1<<(i-1))]);
    }
    int lca(int u,int v){
        if(u==v) return u;
        if((u=dfn[u])>(v=dfn[v])) swap(u,v);
        int g=lg[v-(++u)+1];
        return gmn(st[g][u],st[g][v-(1<<g)+1]);
    }
    void slv(){
        build();
        cin>>m;
        int s,t,p,q,r;
        while(m--){
            cin>>s>>t>>p>>q>>r;
            if(!p&&!q) printf("%d\n",(int)(s==t));
            else if(!p||!q) printf("1\n");
            else{
                int l=lca(s,t);
                printf("%d\n",dep[s]+dep[t]-(dep[l]<<1)+1);
            }
        }
    }
}
namespace BF{
    const int M=25;
    struct node{
        int id;
        string s;
    }s[M];
    int f[M][M];
    bool cmp(const node &a,const node &b){ return a.s<b.s; }
    int dfn[N],ct;
    vector<string> tmp;
    void dfs(int u,int fa){
        dfn[++ct]=u;
        int st=ct;
        s[u].id=u;
        for(auto v:e[u])
            if(v^fa) dfs(v,u);
        int ed=ct;
        for(int i=st+1;i<=ed;++i) tmp.push_back(s[dfn[i]].s);
        sort(tmp.begin(),tmp.end());
        s[u].s="(";
        for(auto &c:tmp) s[u].s+=c;
        s[u].s.push_back(')');
        tmp.clear();
    }
    void init(int rt){
        dfs(rt,0);
        // for(int i=1;i<=n;++i){
        //     db("%d:",i),cerr<<s[i].s<<"\n";
        // }
        sort(s+1,s+1+n,cmp);
        // db("---- %d------\n",rt);
        for(int i=1;i<=n;++i){
            int j=i;
            while(j<n&&s[j].s==s[j+1].s) ++j;
            for(int k=i;k<=j;++k) f[rt][s[k].id]=i;
            // for(int k=i;k<=j;++k) db("%d%c",s[k].id," \n"[k==j]);
            i=j;
        }
    }
    int dep[N],fath[N];
    void get(int u,int fa){
        dep[u]=dep[fa]+1,fath[u]=fa;
        for(auto v:e[u])
            if(v^fa) get(v,u);
    }
    int x[M],cx,y[M],cy;
    void slv(){
        for(int i=1;i<=n;++i) init(i);
        get(1,0);
        cin>>m;
        int s,t,p,q,r;
        while(m--){
            cin>>s>>t>>p>>q>>r;
            cx=cy=0;
            if(p){
                int u=s,v=t;
                while(u^v){
                    if(dep[u]<dep[v]) swap(u,v);
                    x[++cx]=u,u=fath[u];
                }
                x[++cx]=u;
            }else x[++cx]=s;
            if(q){
                int u=s,v=t;
                while(u^v){
                    if(dep[u]<dep[v]) swap(u,v);
                    y[++cy]=u,u=fath[u];
                }
                y[++cy]=u;
            }else y[++cy]=t;
            // for(int i=1;i<=cx;++i) db("%d%c",x[i]," \n"[i==cx]);
            // for(int i=1;i<=cy;++i) db("%d%c",y[i]," \n"[i==cy]);
            int ans=0;
            for(int i=1;i<=cx;++i)
                for(int j=1;j<=cy;++j) ans+=(f[x[i]][y[j]]<=r);
            printf("%d\n",ans);
        }
    }
}
namespace BF2{
    const int M=2005;
    struct node{
        int id;
        string s;
    }s[M];
    int f[M][M];
    bool cmp(const node &a,const node &b){ return a.s<b.s; }
    vector<string> tmp;
    void dfs(int u,int fa){
        s[u].id=u;
        for(auto v:e[u])
            if(v^fa) dfs(v,u);
        for(auto v:e[u])    
            if(v^fa) tmp.push_back(s[v].s);
        sort(tmp.begin(),tmp.end());
        s[u].s="(";
        for(auto &c:tmp) s[u].s+=c;
        s[u].s.push_back(')');
        tmp.clear();
    }
    void init(int rt){
        dfs(rt,0);
        // for(int i=1;i<=n;++i){
        //     db("%d:",i),cerr<<s[i].s<<"\n";
        // }
        sort(s+1,s+1+n,cmp);
        // db("---- %d------\n",rt);
        for(int i=1;i<=n;++i){
            int j=i;
            while(j<n&&s[j].s==s[j+1].s) ++j;
            for(int k=i;k<=j;++k) f[rt][s[k].id]=i;
            // for(int k=i;k<=j;++k) db("%d%c",s[k].id," \n"[k==j]);
            i=j;
        }
    }
    int dep[N],fath[N];
    void get(int u,int fa){
        dep[u]=dep[fa]+1,fath[u]=fa;
        for(auto v:e[u])
            if(v^fa) get(v,u);
    }
    int x[M],cx,y[M],cy;
    void slv(){
        for(int i=1;i<=n;++i) init(i);
        get(1,0);
        cin>>m;
        int s,t,p,q,r;
        while(m--){
            cin>>s>>t>>p>>q>>r;
            cx=cy=0;
            if(p){
                int u=s,v=t;
                while(u^v){
                    if(dep[u]<dep[v]) swap(u,v);
                    x[++cx]=u,u=fath[u];
                }
                x[++cx]=u;
            }else x[++cx]=s;
            if(q){
                int u=s,v=t;
                while(u^v){
                    if(dep[u]<dep[v]) swap(u,v);
                    y[++cy]=u,u=fath[u];
                }
                y[++cy]=u;
            }else y[++cy]=t;
            // for(int i=1;i<=cx;++i) db("%d%c",x[i]," \n"[i==cx]);
            // for(int i=1;i<=cy;++i) db("%d%c",y[i]," \n"[i==cy]);
            int ans=0;
            for(int i=1;i<=cx;++i)
                for(int j=1;j<=cy;++j) ans+=(f[x[i]][y[j]]<=r);
            printf("%d\n",ans);
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0);
    cin>>tid>>n;
    int u,v;
    for(int i=1;i<n;++i){
        cin>>u>>v;
        e[u].push_back(v),e[v].push_back(u);
    }
    if(flw::check()) flw::slv();
    else if(tid==2) R1::slv();
    else if(n<=10) BF::slv();
    else BF2::slv();
    fclose(stdin);
    fclose(stdout);
    return 0;
}
//11:45