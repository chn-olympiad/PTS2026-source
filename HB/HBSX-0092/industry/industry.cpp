#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
vector<int> G[N],vec[N];
vector<int> X,Y;
int siz[N],rk[N];
int f[2005][2005];
bool tag[N];
int n;
void fnd(int s,int pre,int t)
{
    if(s==t)
    {
        tag[s]=1;
        return ;
    }
    for(auto i:G[s])
    {
        if(i==pre) continue;
        fnd(i,s,t);
        tag[s]|=tag[i];
    }
    return ;
}
void DFS(int x,int pre)
{
    siz[x]=1;
    for(auto i:G[x])
    {
        if(i==pre) continue;
        DFS(i,x);
        siz[x]+=siz[i];
    }
    return ;
}
void solve1()
{
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++) siz[j]=0;
        DFS(i,0);
        for(int j=1;j<=n;j++) rk[j]=j;
        sort(rk+1,rk+n+1,[](int x,int y){return siz[x]>siz[y];});
        f[i][rk[1]]=1;
        int lst=1;
        for(int j=2;j<=n;j++)
        {
            if(siz[rk[j]]<siz[rk[j-1]]) f[i][rk[j]]=f[i][rk[j-1]]+j-lst,lst=j;
            else f[i][rk[j]]=f[i][rk[j-1]];
        }
    }
    /*
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++) cout<<f[i][j]<<" ";
        cout<<endl;
    }
    */
    int m;
    cin>>m;
    while(m--)
    {
        int cnt=0;
        X.clear(),Y.clear();
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(ox==0) X.push_back(s);
        if(oy==0) Y.push_back(t);
        if(ox==1||oy==1)
        {
            for(int i=1;i<=n;i++) tag[i]=0;
            fnd(s,0,t);
            for(int i=1;i<=n;i++)
            {
                if(!tag[i]) continue;
                if(ox==1) X.push_back(i);
                if(oy==1) Y.push_back(i);
            }
        }
        for(auto x:X)
            for(auto y:Y)
                if(f[x][y]<=r) cnt++;
        cout<<cnt<<endl;
    }
    return ;
}
int dep[N],fa[N][20];
void DFSf(int x,int pre)
{
    dep[x]=dep[pre]+1;
    fa[x][0]=pre;
    for(int i=1;(1<<i)<=dep[x];i++) fa[x][i]=fa[fa[x][i-1]][i-1];
    for(auto i:G[x])
    {
        if(i==pre) continue ;
        DFSf(i,x);
    }
    return ;
}
int LCA(int x,int y)
{
    if(dep[x]<dep[y]) swap(x,y);
    for(int i=18;i>=0;i--)
    {
        if(dep[x]-(1<<i)>=dep[y]) x=fa[x][i];
    }
    if(x==y) return x;
    for(int i=18;i>=0;i--)
    {
        if(fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
    }
    return fa[x][0];
}
void solvef()
{
    DFSf(1,0);
    int fl=0;
    for(int i=1;i<=n;i++)
    {
        if(G[i].size()==n-1) fl=i;
    }
    int m;
    cin>>m;
    while(m--)
    {
        int cntx=0,cnty=0;
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(ox==0) cntx=1;
        if(oy==0) cnty=1;
        if(ox==1||oy==1)
        {
            int cnt=dep[s]+dep[t]-2*dep[LCA(s,t)]+1;
            if(ox==1) cntx=cnt;
            if(oy==1) cnty=cnt;
        }
        if(r>=3) cout<<cntx*cnty<<endl;
        else
        {
            if(r==2)
            {
                if(ox==0&&oy==0)
                {
                    if(s==fl||t==fl) cout<<1<<endl;
                    else cout<<0<<endl;
                }
                else if(ox==1&&oy==0) cout<<2<<endl;
                else if(ox==0&&oy==1) cout<<2<<endl;
                else
                {
                    if(s==fl||t==fl) cout<<2<<endl;
                    else cout<<7<<endl;
                }
            }
            else
            {
                if(ox==0&&oy==0)
                {
                    if(s==t) cout<<1<<endl;
                    else cout<<0<<endl;
                }
                else if(ox==0&&oy==1) cout<<1<<endl;
                else if(ox==1&&oy==0) cout<<1<<endl;
                else
                {
                    if(s==fl||t==fl) cout<<2<<endl;
                    else cout<<3<<endl;
                }
            }
        }
    }
    return ;
}
void solvek()
{
    DFSf(1,0);
    int m;
    cin>>m;
    while(m--)
    {
        int cntx=0,cnty=0;
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        int cnt=dep[s]+dep[t]-2*dep[LCA(s,t)]+1;
        if(ox==1) cntx=cnt;
        if(oy==1) cnty=cnt;
        if(ox==0&&oy==0)
        {
            if(s==t) cout<<1<<endl;
            else cout<<0<<endl;
        }
        else if(ox==0&&oy==1) cout<<1<<endl;
        else if(ox==1&&oy==0) cout<<1<<endl;
        else cout<<cntx<<endl;
    }
    return ;
}
void solvec()
{
    DFSf(1,0);
    int m;
    cin>>m;
    while(m--)
    {
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        int dis=dep[s]+dep[t]-2*dep[LCA(s,t)]+1;
        //cout<<s<<" "<<t<<" "<<" "<<LCA(s,t)<<" "<<dis<<endl;
        if(dis==r&&dep[s]>dep[t]) cout<<1<<endl;
        else cout<<0<<endl;
    }
    return ;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;
    cin>>c;
    cin>>n;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        G[u].push_back(v),G[v].push_back(u);
    }
    if(c==1) solvef();
    else if(c==2) solvek();
    else if((c>=3&&c<=4)||(c>=9&&c<=11)) solvec();
    else if(c>=5&&c<=8) solve1();
    else solve1();
    return 0;
}
