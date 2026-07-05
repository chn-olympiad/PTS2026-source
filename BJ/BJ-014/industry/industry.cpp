#include<bits/stdc++.h>
using namespace std;
const int N=1e5+3;
inline int read(){
    int x=0,w=1;
    char ch=getchar();
    for(;ch<'0'||'9'<ch;ch=getchar())if(ch=='-')w=-1;
    for(;'0'<=ch&&ch<='9';ch=getchar())x=10*x+ch-'0';
    return x*w;
}
struct edge{int to,nxt;}e[N<<1];
int id,n,m,tot,head[N],T,dep[N],fa[N][21];
void add(int u,int v){e[++tot].to=v,e[tot].nxt=head[u],head[u]=tot;}
void S1(){
    int x=e[head[1]].nxt?1:e[head[1]].to;
    //printf("A%d\n",x);
    while(m--){
        int s=read(),t=read(),ox=read(),oy=read(),r=read(),res=0,ta=0,ts=0,tt=0,a[7],S[7],T[7];
        //printf("%d %d %d %d %d\n",s,t,ox,oy,r);
        if(s==t)a[++ta]=s;
        else if(s==x||t==x)a[++ta]=s,a[++ta]=t;
        else a[++ta]=x,a[++ta]=s,a[++ta]=t;
        if(ox)for(int i=1;i<=ta;++i)S[++ts]=a[i];
        else S[++ts]=s;
        if(oy)for(int i=1;i<=ta;++i)T[++tt]=a[i];
        else T[++tt]=t;
        //for(int i=1;i<=ts;++i)printf("%d ",S[i]);puts("S");
        //for(int i=1;i<=tt;++i)printf("%d ",T[i]);puts("T");
        for(int i=1;i<=ts;++i)
            for(int j=1;j<=tt;++j){
                if(S[i]==x)res+=(T[j]==x||r>1);
                else res+=(T[j]==S[i]||T[j]==x&&r>1||r>2);
            }
        printf("%d\n",res);
    }
}
void DFS(int u,int dad){
    for(int i=1;i<=T;++i)fa[u][i]=fa[fa[u][i-1]][i-1];
    for(int i=head[u],v;i;i=e[i].nxt)if((v=e[i].to)!=dad)
        dep[v]=dep[u]+1,fa[v][0]=u,DFS(v,u);
}
int LCA(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    for(int i=T;~i;--i)if(dep[fa[x][i]]>=dep[y])x=fa[x][i];
    if(x==y)return x;
    for(int i=T;~i;--i)if(fa[x][i]!=fa[y][i])
        x=fa[x][i],y=fa[y][i];
    return fa[x][0];
}
void S2(){
    T=log(n)/log(2)+1,dep[1]=1,DFS(1,0);
    while(m--){
        int s=read(),t=read(),ox=read(),oy=read(),xy=read();
        if(ox&&oy)xy=LCA(s,t),printf("%d\n",dep[s]+dep[t]-dep[xy]-dep[fa[xy][0]]);
        else if(!ox&&!oy)puts("0");
        else puts("1");
    }
}
int main()
{
    //system("diff industry8.out industry8.ans");
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    id=read(),n=read();
    for(int i=1,u,v;i<n;++i)u=read(),v=read(),add(u,v),add(v,u);
    m=read();
    if(id==1)S1();
    else S2();
    return 0;
}