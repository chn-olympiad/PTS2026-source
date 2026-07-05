#include<iostream>
#include<cstring>
#include<queue>
#define L long long
#include<vector>
#include<algorithm>
#include<map>
using namespace std;
constexpr int Mn=5003;
vector<int> c1[Mn],c2[Mn],X,Y,q;
int n,m,g[Mn][Mn],p[Mn],S[Mn],D[Mn][14],f[Mn];
map<int,int> r[Mn];
int C(int a,int b)
{
    if(r[a].find(b)!=r[a].end())return r[a][b];
    if(c2[a].empty()&&c2[b].empty())return r[a][b]=r[b][a]=2;
    if(c2[a].empty()&&(!c2[b].empty()))
    {
        r[b][a]=3;
        return r[a][b]=1;
    }
    if((!c2[a].empty())&&c2[b].empty())
    {
        r[b][a]=1;
        return r[a][b]=3;
    }
    int i,l1=c2[a].size(),l2=c2[b].size(),w;
    for(i=0;i<l1&&i<l2;i++)
    {
        if(C(c2[a][i],c2[b][i])!=2)
        {
            w=C(c2[a][i],c2[b][i]);
            r[a][b]=w;
            r[b][a]=4-w;
            return r[a][b];
        }
    }
    if(c2[a].size()==c2[b].size())return r[a][b]=r[b][a]=2;
    if(c2[a].size()<c2[b].size())
    {
        r[b][a]=3;
        return r[a][b]=1;
    }
    if(c2[a].size()>c2[b].size())
    {
        r[b][a]=1;
        return r[a][b]=3;
    }
}
bool P(int a,int b)
{// 0 : wei bi jiao.       1 : <     2 : =      3 : >
    if(r[a].find(b)!=r[a].end())
    {
       // cout<<"~~~~~~  a = "<<a<<"       b = "<<b<<"         C = "<<r[a][b]<<'\n';
        return (r[a][b]==3);
    }
    int w=C(a,b);
    r[a][b]=w;
    r[b][a]=4-w;
    // cout<<"!!!      a = "<<a<<"       b = "<<b<<"         C = "<<r[a][b]<<'\n';
    return (r[a][b]==3);
}
void dfs1(int l,int F)
{
    c2[l].clear();
    for(auto &h:c1[l])if(h!=F)
    {
        c2[l].push_back(h);
        dfs1(h,l);
    }
    sort(c2[l].begin(),c2[l].end(),P);
}
void dfs0(int l,int F)
{
    D[l][0]=f[l]=F;
    S[l]=S[F]+1;
    for(auto &h:c1[l])if(h!=F)dfs0(h,l);
}
int lca(int j,int h)
{
    if(S[j]>S[h])swap(j,h);
    int i;
    for(i=13;i>=0;i--)
        if(S[D[h][i]]>=S[j])
            h=D[h][i];
    if(j==h)return h;
    for(i=13;i>=0;i--)
        if(D[j][i]!=D[h][i])
            j=D[j][i],
            h=D[h][i];
    return D[h][0];
}
L y;
int T;
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int i,j,h,k1,k2,o1,o2,w,l,k;
    cin>>T>>n;
    for(i=1;i<n;i++)
    {
        cin>>j>>h;
        c1[j].push_back(h);
        c1[h].push_back(j);
    }
    dfs0(1,0);
    for(i=1;i<14;i++)
        for(h=1;h<=n;h++)
            D[h][i]=D[D[h][i-1]][i-1];
    for(i=1;i<=n;i++)
    {
      //  cout<<" i = "<<i<<'\n';
        for(j=1;j<=n;j++)r[j].clear();
        dfs1(i,0);
        for(j=1;j<=n;j++)p[j]=j;
        sort(p+1,p+n+1,P);
//cout<<"   i = "<<i<<"         ";
      //  for(j=1;j<=n;j++)cout<<p[j]<<' ';
       // cout<<'\n';
        g[i][p[1]]=h=1;
        for(j=2;j<=n;j++)
        {
            if(C(p[h],p[j])==2)g[i][p[j]]=g[i][p[h]];
            else g[i][p[j]]=h=j;
       //     cout<<"      "<<g[i][p[j]];
        }
      //  cout<<'\n';
    }
    cin>>m;
    while(m--)
    {
        cin>>k1>>k2>>o1>>o2>>w;
        l=lca(k1,k2);
        if(o1||o2)
        {
            q.clear();
            k=k1;
            while(k!=l)
            {
                q.push_back(k);
                k=f[k];
            }
            k=k2;
            while(k!=l)
            {
                q.push_back(k);
                k=f[k];
            }
            q.push_back(l);
        }
        X.clear();
        Y.clear();
        if(o1)X=q;
        else X.push_back(k1);
        if(o2)Y=q;
        else Y.push_back(k2);
        y=0;
        for(auto &u1:X)
            for(auto &u2:Y)
                if(g[u1][u2]<=w)y++;
        cout<<y<<'\n';
    }
    return 0;
}






/*

tui yi le shi bu shi ying gai zai zhe li xie yi xie biao bai de hua?


hen yi han wo hai mei xiang hao



*/
