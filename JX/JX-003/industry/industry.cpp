#include<bits/stdc++.h>
using namespace std;
/*
g++ industry.cpp -std=gnu++14 -O2 -static -o industry
*/
struct FSI{
    template<typename T>
    FSI& operator >> (T &res){
        res=0;T f=1;char ch=getchar();
        while (!isdigit(ch)){if (ch=='-') f=-1;ch=getchar();}
        while (isdigit(ch)){res=res*10+ch-'0';ch=getchar();}
        res*=f;
        return *this;
    }
}scan;
const int N=4010;
int id,T,n,m,i,x,y,last[N],c,s,t,ox,oy,r,cnt;
int dep[N],ma[N],f[N],tmp;
bool vis[N];
struct Node{
    int to,nxt;
}a[N<<1];
struct Num{
    vector<int> G;
    int id;
}p[N];
void add(int u,int v)
{
    a[++c]={v,last[u]};
    last[u]=c;
}
void dfs(int x,int fa)
{
    int i,to;
    f[x]=fa;
    dep[x]=dep[fa]+1;
    ma[x]=0;
    for (i=last[x];i;i=a[i].nxt)
    {
        to=a[i].to;
        if (to==fa) continue;
        dfs(to,x);
        ma[x]=max(ma[x],max(ma[to],to));
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scan>>id;
    scan>>n;
    for (i=1;i<n;i++)
    {
        scan>>x>>y;
        add(x,y);
        add(y,x);
    }
    scan>>m;
    while (m--)
    {
        scan>>s>>t>>ox>>oy>>r;
        dfs(s,0);
        cnt=1;
        for (i=1;i<=n;i++) vis[i]=false;
        tmp=t;
        while (tmp) tmp=f[tmp],vis[tmp]=true;
        cnt=1;
        for (i=1;i<=n;i++)
        {
            if (vis[i]||ma[i]>ma[t]) cnt++;
        }
        if (cnt<=r) puts("1");
        else puts("0");
    }
    return 0;
}