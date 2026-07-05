#include <bits/stdc++.h>
using namespace std;
#define ll long long
inline ll read(){
    ll x=0; char ch; bool f=0;
    while(((ch=getchar())<'0'||ch>'9')&&ch!='-') ;
    if(ch=='-') f=1;
    else x=(ch^48);
    while((ch=getchar())>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48);
    return f?-x:x;
}
const int N=1e5+55;
int n,m,head[N],tot;
int A;
struct edge{
    int nex,y;
}e[N<<1];
void add(int x,int y){
    e[++tot]={head[x],y}; head[x]=tot;
}
int mx[N];
int dfn[N],ed[N],rnk[N],cdf;
vector<int> son[N];
int ck(int x,int y){//-1, 0 , 1
    if(mx[x]!=mx[y]){
        if(mx[x]>mx[y]) return 1;
        return -1;
    }
    if(!son[x].size()&&!son[y].size()) return 0;
    if(!son[y].size()) return 1;
    if(!son[x].size()) return -1;
    for(int i=0;i<min(son[x].size(),son[y].size());i++){
        int t=ck(son[x][i],son[y][i]);
        if(t) return t;
    }
    if(son[x].size()<son[y].size()) return -1;
    if(son[x].size()==son[y].size()) return 0;
    return 1;
}
bool cmp(int x,int y){
    return ck(x,y)==1;
}
void dfs(int x,int f){
    mx[x]=0; 
    dfn[x]=++cdf,rnk[cdf]=x;
    son[x].clear();
    for(int i=head[x];i;i=e[i].nex){
        int y=e[i].y;
        if(y==f) continue;
        dfs(y,x);
        son[x].push_back(y);
        mx[x]=max(mx[x],mx[y]+1);
    }
    sort(son[x].begin(),son[x].end(),cmp);
    ed[x]=cdf;
}
int p[N];
int f(int x,int y){
    if(A){
        if(x==y) return 1;
        if(x==A) return 2;
        if(y==A) return 2;
        return 3;
    }
    cdf=0;
    dfs(x,0);
    int t=1;
    for(int i=1;i<=n;i++) t=t+(ck(i,y)==1);
    return t;
}
int d[N],mn[25][N<<1],lg[N<<1],cnt,fa[N],pos[N];
void dfs1(int x,int f){
    d[x]=d[f]+1; fa[x]=f;
    mn[0][++cnt]=x,pos[x]=cnt;
    for(int i=head[x];i;i=e[i].nex){
        int y=e[i].y;
        if(y==f) continue;
        // cout<<x<<" "<<y<<"\n";
        dfs1(y,x);
        mn[0][++cnt]=x;
    }
}
void re(){
    dfs1(1,0);
    for(int i=2;i<=cnt;i++) lg[i]=lg[i>>1]+1;
    for(int j=1,g=1;j<=lg[cnt];j++){
        for(int i=1;i<=cnt-g;i++){
            if(d[mn[j-1][i]]<d[mn[j-1][i+g]]) mn[j][i]=mn[j-1][i];
            else mn[j][i]=mn[j-1][i+g];
        }
        g<<=1;
    }
}
int lca(int x,int y){
    int l=pos[x],r=pos[y];
    if(l>r) swap(l,r);
    int k=lg[r-l+1];
    return d[mn[k][l]]<d[mn[k][r-(1<<k)+1]]?mn[k][l]:mn[k][r-(1<<k)+1];
}
int main(){
    // system("diff -wB industry1.ans industry.out"); return 0;
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c=read();
    n=read();
    for(int i=1;i<n;i++){
        int x=read(),y=read();
        add(x,y),add(y,x);
    }
    re();
    m=read();
    for(int x=1;x<=n;x++){
        int c=0;
        for(int i=head[x];i;i=e[i].nex) c++;
        if(c==n-1) A=x;
    }
    int C=0;
    int D=0;
    for(int i=1;i<=n;i++) D=max(D,d[i]);
    // cerr<<"mxdep: "<<D<<"!!\n";
    while(m--){
        C--;
        int s=read(),t=read(),t1=read(),t2=read(),R=read();
        vector<int> v1,v2; v1.clear(),v2.clear();
        int ans=0;
        if(R==1){
            if(t1&&t2) ans=d[s]+d[t]-2*d[lca(s,t)]+1;
            else if(t1||t2) ans=1;
            else if(s==t) ans=1;
            else ans=0;
        }
        else{
            if(t1){
                int x=s,y=t,lc=lca(x,y);
                while(x!=lc) v1.push_back(x),x=fa[x];
                v1.push_back(lc);
                while(y!=lc) v1.push_back(y),y=fa[y];
            }
            else{
                v1.push_back(s);
            }

            if(t2){
                int x=s,y=t,lc=lca(x,y);
                while(x!=lc) v2.push_back(x),x=fa[x];
                v2.push_back(lc);
                while(y!=lc) v2.push_back(y),y=fa[y];
            }
            else{
                v2.push_back(t);
            }
            for(int x:v1){
                for(int y:v2){
                    ans+=(f(x,y)<=R);
                }
            }
        }
        // if(C==0){
        //     cout<<s<<","<<t<<" "<<t1<<" "<<t2<<" "<<R<<"!!\n";
        //     for(int x:v1){
        //         for(int y:v2) cout<<x<<","<<y<<": "<<f(x,y)<<"\n";
        //     }
        // }
        printf("%d\n",ans);
    }
    return 0;
}
/*
a(x,y): x wei gen y zi shu zui da shen du
f(x,y)=1+\sum mx[i]>mx[y]

*/