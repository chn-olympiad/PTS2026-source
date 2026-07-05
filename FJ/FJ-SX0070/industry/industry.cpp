#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define forto(i,a,b) for(int i(a),_##i(b);i<=_##i;i++)
#define forbk(i,a,b) for(int i(a),_##i(b);i>=_##i;i--)
#define forv(i,a) for(int i(0),_##i(a);i<_##i;i++)
#define il inline
#define mkp make_pair
#define eb emplace_back
using namespace std;
il int read(){
    int x=0,f=1;char c=getchar();
    while(c<'0'||'9'<c){if(c=='-')f=-1;c=getchar();}
    while('0'<=c&&c<='9')x=x*10+(c-'0'),c=getchar();
    return x*f;
}

const int N=100005;
int cid,n,m;
vector<int>e[N];

namespace c1{
    int rt;
    il int f(int x,int y){
        if(x==rt){
            if(y==rt)return 1;
            else return 2;
        }else{
            if(y==rt)return 2;
            else if(y==x)return 1;
            else return 3;
        }
    }
    il void work(){
        forto(i,1,n)if(e[i].size()==n-1)rt=i;
        int s,t,ox,oy,mx,ans=0;
        vector<int>l,r;
        while(m--){
            s=read(),t=read(),ox=read(),oy=read(),mx=read();
            ans=0,l.clear(),r.clear();
            if(!ox)l.eb(s);
            else{
                if(s==t)l.eb(s);
                else if(s==rt||t==rt)l.eb(s),l.eb(t);
                else l.eb(s),l.eb(rt),l.eb(t);
            }
            if(!oy)r.eb(t);
            else{
                if(s==t)r.eb(s);
                else if(s==rt||t==rt)r.eb(s),r.eb(t);
                else r.eb(s),r.eb(rt),r.eb(t);
            }
            for(int x:l)for(int y:r)ans+=f(x,y)<=mx;
            printf("%d\n",ans);
        }
    }
};
namespace c2{
    int fa[N],siz[N],top[N],dep[N],son[N];
    il void dfs1(int x,int f){
        dep[x]=dep[f]+1,fa[x]=f,siz[x]=1;
        for(int y:e[x])if(y!=f){
            dfs1(y,x),siz[x]+=siz[y];
            if(siz[y]>siz[son[x]])son[x]=y;
        }
    }
    il void dfs2(int x,int t){
        top[x]=t;
        if(son[x])dfs2(son[x],t);
        for(int y:e[x])if(y!=fa[x]&&y!=son[x])dfs2(y,y);
    }
    il int lca(int x,int y){
        while(top[x]!=top[y]){
            if(dep[top[x]]>dep[top[y]])x=fa[top[x]];
            else y=fa[top[y]];
        }
        return dep[x]<dep[y]?x:y;
    }
    il void work(){
        dfs1(1,0),dfs2(1,1);
        int ans=0,s,t,ox,oy,mx;
        while(m--){
            s=read(),t=read(),ox=read(),oy=read(),mx=read();
            if(!ox&&!oy)ans=(s==t);
            else if(ox&&oy)ans=dep[s]+dep[t]-2*dep[lca(s,t)]+1;
            else ans=1;
            printf("%d\n",ans);
        }
    }
};

namespace force{
    string str[N],a[N];
    il void dfs(int x,int f){
        vector<string>v;
        for(int y:e[x])if(y!=f){
            dfs(y,x),v.eb(str[y]);
        }
        sort(v.begin(),v.end());
        str[x]="(";
        forv(i,v.size())str[x]+=v[i];
        str[x]+=')';
    }
    il void work(){
        int ans=0,s,t,ox,oy,mx;
        while(m--){
            s=read(),t=read(),ox=read(),oy=read(),mx=read();
            dfs(s,0);
            forto(i,1,n)a[i]=str[i];
            sort(a+1,a+n+1);
            int rk=0;
            forto(i,1,n)if(a[i]==str[t]){rk=i;break;}
            printf("%d\n",(int)(rk<=mx));
        }
    }
};

signed main(){
    freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
    cid=read(),n=read();
    int x,y;
    forto(i,2,n)x=read(),y=read(),e[x].eb(y),e[y].eb(x);
    m=read();
    if(cid==1)c1::work();
    else if(cid==2)c2::work();
    else force::work();
    return 0;
}