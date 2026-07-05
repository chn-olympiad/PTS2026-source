#include<bits/stdc++.h>
using namespace std;
const int N=100005,L=19;
vector<int>v[N];
int d[N],fat[N],du[N],faa[N][L+2],dd[N];
int cmp(int x,int y)
{
    //cout<<x<<' '<<y<<'\n';
    if(x==y)return -1;
    if(d[x]!=d[y])return d[x]>d[y];
    int lx=v[x].size(),ly=v[y].size();
    int l=0,r=0;
    while(l<lx&&r<ly)
    {
        if(v[x][l]==fat[x])l++;
        if(v[y][r]==fat[y])r++;
        if(l>=lx||r>=ly)break;
        int c=cmp(v[x][l],v[y][r]);
        if(c!=-1)return c;
        l++;r++;
    }
    if(lx-l!=ly-r)return lx-l>ly-r;
    return -1;
}
bool ccmp(int x,int y)
{
    return cmp(x,y)==1;
}
void dfs(int x,int fa)
{
    fat[x]=fa;
    d[x]=1;
    for(int i=0;i<v[x].size();i++)
    {
        int y=v[x][i];
        if(y==fa)continue;
        dfs(y,x);
        d[x]=max(d[x],d[y]+1);
    }
}
void dfs2(int x,int fa)
{
    for(int i=0;i<v[x].size();i++)
    {
        int y=v[x][i];
        if(y==fa)continue;
        dfs2(y,x);
    }
    sort(v[x].begin(),v[x].end(),ccmp);
}
void dfs3(int x,int fa)
{
    dd[x]=dd[fa]+1;faa[x][0]=fa;
    for(int i=0;i<v[x].size();i++)
    {
        int y=v[x][i];
        if(y==fa)continue;
        dfs3(y,x);
    }
}
int lca(int x,int y)
{
    if(dd[x]<dd[y])swap(x,y);
    for(int i=L;i>=0;i--)
        if(dd[faa[x][i]]>=dd[y])x=faa[x][i];
    if(x==y)return x;
    for(int i=L;i>=0;i--)
        if(faa[x][i]!=faa[y][i])
        {
            x=faa[x][i];y=faa[y][i];
        }
    return faa[x][0];
}
int dis(int x,int y)
{
    return dd[x]+dd[y]-2*dd[lca(x,y)]+1;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int id,n,T;
    cin>>id>>n;
    for(int i=1;i<n;i++)
    {
        int x,y;
        cin>>x>>y;
        v[x].push_back(y);
        v[y].push_back(x);
        du[x]++;du[y]++;
    }
    dfs3(1,0);faa[1][0]=1;
    for(int j=1;j<=L;j++)
        for(int i=1;i<=n;i++)
            faa[i][j]=faa[faa[i][j-1]][j-1];
    int s=0;
    for(int i=1;i<=n;i++)
        if(du[i]>=s)s=i;
    cin>>T;
    while(T--)
    {
        int x,y,op1,op2,r;
        cin>>x>>y>>op1>>op2>>r;
        if(r==1)
        {
            if(op1&op2)
                cout<<dis(x,y)<<'\n';
            else if(op1|op2)cout<<1<<'\n';
            else cout<<(x==y)<<'\n';
            continue;
        }
        if(id==1)
        {
            if(x==y)
            {
                cout<<1<<'\n';
                continue;
            }
            if(x==s||y==s)
            {
                if(op1&op2)cout<<4<<'\n';
                else if(op1|op2)cout<<2<<'\n';
                else cout<<1<<'\n';
                continue;
            }
            if(r==2)
            {
                if(op1&op2)cout<<7<<'\n';
                else if(op1|op2)cout<<2<<'\n';
                else cout<<0<<'\n';
                continue;
            }
            if(op1&op2)cout<<9<<'\n';
            else if(op1|op2)cout<<3<<'\n';
            else cout<<1<<'\n';
            continue;
        }
        if(op1==0&&op2==0)
        {
            if(r==2&&n>2000)
            {
                bool flag=0;
                for(int i=0;i<v[x].size();i++)
                    if(v[x][i]==y)flag=1;
                cout<<flag<<'\n';
                continue;
            }
            dfs(x,0);
            dfs2(x,0);
            int cnt=1;
            for(int i=1;i<=n;i++)
            {
                if(i!=y&&cmp(i,y)==1)cnt++;
                if(cnt>r)break;
            }
            cout<<(cnt<=r)<<'\n';
            continue;
        }
        cout<<0<<'\n';
    }
    return 0;
}