#include<bits/stdc++.h>
#define ll long long
#define INF 1e9
#define LLINF 1e18
#define inf 0x3f3f3f3f
#define ull unsigned ll
#define ld long double
#define FILE1(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define FILE2(x) freopen(x".in","r",stdin),froepen(x".ans","w",stdout)
#define FILE3(x) freopen(x".in","r",stdin)
#define Mod 998244353
#define N 100005
using namespace std;
int read(){
    int x=0,f=1,ch=getchar();
    for(;!isdigit(ch);ch=getchar()) f=(ch=='-')?-1:1;
    for(;isdigit(ch);ch=getchar()) x=(x<<3)+(x<<1)+(ch^48);
    return x*f;
}
int add(int x,int y){return x+y>=Mod?x+y-Mod:x+y;}
int del(int x,int y){return add(x,Mod-y);}
int mul(int x,int y){return ((ll)x*y)%Mod;}
void Add(int &x,int y){x=add(x,y);}
void Del(int &x,int y){x=del(x,y);}
void Mul(int &x,int y){x=mul(x,y);}
int cid,n,q,head[N],tot,deg[N];
int Size[N],deep[N],dfn[N],pre[N],cnt;
int fa[N],son[N],top[N],mxlen[N];
pair<int,int>w[N];
vector<int>vec[N],sn[N];
struct Edge{int to,nxt;}e[N<<1];
void add_edge(int x,int y){
    e[++tot].to=y;
    e[tot].nxt=head[x];
    head[x]=tot;
}
void dfs1(int x,int f){
    Size[x]=1,fa[x]=f;
    deep[x]=deep[fa[x]]+1;
    for(int i=head[x];i;i=e[i].nxt){
        int y=e[i].to;
        if(y==f) continue;
        dfs1(y,x);
        Size[x]+=Size[y];
        if(!son[x] || Size[y]>Size[son[x]]) son[x]=y;
    }
}
void dfs2(int x,int Top){
    dfn[x]=++cnt,pre[cnt]=x,top[x]=Top;
    if(son[x]) dfs2(son[x],Top);
    for(int i=head[x];i;i=e[i].nxt){
        int y=e[i].to;
        if(y==fa[x] || y==son[x]) continue;
        dfs2(y,y);
    }
}
void dfs3(int x,int f){
    mxlen[x]=1;
    for(int i=head[x];i;i=e[i].nxt){
        int y=e[i].to;
        if(y==f) continue;
        dfs3(y,x);
        sn[x].push_back(y);
        mxlen[x]=max(mxlen[x],mxlen[y]+1);
    }
    vec[mxlen[x]].push_back(x);
}
int LCA(int x,int y){
    while(top[x]!=top[y]){
        if(deep[top[x]]<deep[top[y]]) swap(x,y);
        x=fa[top[x]];
    }
    return deep[x]<deep[y]?x:y;
}
int dist(int x,int y){return deep[x]+deep[y]-2*deep[LCA(x,y)]+1;}
bool cmp(int x,int y){
    return w[x].first==w[y].first?w[x].second<w[y].second:w[x].first>w[y].first;
}
bool cmp1(int x,int y){
    int l=min(sn[x].size(),sn[y].size());
    for(int i=0;i<l;++i){
        if(cmp(sn[x][i],sn[y][i])) return true;
        if(cmp(sn[y][i],sn[x][i])) return false;
    }
    if(sn[x].size()==sn[y].size()) return x<y;
    else return sn[x].size()>sn[y].size();
}
bool cmp2(int x,int y){
    int l=min(sn[x].size(),sn[y].size());
    for(int i=0;i<l;++i){
        if(cmp(sn[x][i],sn[y][i])) return false;
        if(cmp(sn[y][i],sn[x][i])) return false;
    }
    return sn[x].size()==sn[y].size();
}
int main(){
    FILE1("industry");
    cid=read(),n=read();
    for(int i=1;i<n;++i){
        int x=read(),y=read();
        add_edge(x,y);
        add_edge(y,x);
        ++deg[x],++deg[y];
    }
    q=read();
    if(cid==1){
        int rt;
        for(int i=1;i<=n;++i) if(deg[i]==n-1) rt=i;
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            vector<int>X,Y;
            if(!ox || s==t) X.push_back(s);
            else{
                X.push_back(s),X.push_back(t);
                if(s!=rt && t!=rt) X.push_back(rt);
            }
            if(!oy || s==t) Y.push_back(t);
            else{
                Y.push_back(s),Y.push_back(t);
                if(s!=rt && t!=rt) Y.push_back(rt);
            }
            int ans=0;
            for(int x:X){
                for(int y:Y){
                    if(x==rt){
                        int rk;
                        if(y==rt) rk=1;
                        else rk=2;
                        ans+=(rk<=r);
                    }
                    else{
                        int rk;
                        if(y==x) rk=1;
                        else if(y==rt) rk=2;
                        else rk=3;
                        ans+=(rk<=r);
                    }
                }
            }
            printf("%d\n",ans);
        }
    }
    else if(cid==2){
        dfs1(1,0),dfs2(1,1);
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            if(!ox && !oy){
                if(s==t) puts("1");
                else puts("0");
            }
            else if(ox && oy) printf("%d\n",dist(s,t));
            else puts("1");
        }
    }
    else{
        while(q--){
            int s=read(),t=read();
            read(),read();
            int r=read();
            dfs3(s,0);
            for(int i=1;i<=mxlen[s];++i){
                if(i==1) for(int x:vec[i]) w[x]={1,1};
                else{
                    for(int x:vec[i]) sort(sn[x].begin(),sn[x].end(),cmp);
                    sort(vec[i].begin(),vec[i].end(),cmp1);
                    for(int j=0,now=1;j<vec[i].size();++j){
                        int k=j;
                        for(;k+1<vec[i].size() && cmp2(vec[i][j],vec[i][k+1]);++k);
                        for(int t=j;t<=k;++t) w[vec[i][t]]={i,now};
                        now+=k-j+1,j=k;
                    }
                }
            }
            int rk=0;
            for(int i=mxlen[s];i>mxlen[t];--i) rk+=vec[i].size();
            rk+=w[t].second;
            for(int i=1;i<=n;++i) sn[i].clear();
            for(int i=1;i<=mxlen[s];++i) vec[i].clear();
            puts(rk<=r?"1":"0");
        }
    }
    return 0;
}