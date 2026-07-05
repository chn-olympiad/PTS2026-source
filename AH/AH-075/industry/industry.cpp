#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,n,len,a[510][510],m,l;
vector<int> g[510];
vector<int> s[11451];
struct mugun
{
    int num;
    int id;
}dis[500];
vector<int> cf;
inline int gm()
{
    l++;
    return l;
}
inline bool operator <(vector<int> x,vector<int> y)
{
    if(x.size()==0||y.size()==0)
    {
        if(x.size()==0&&y.size()!=0)return 1;
        else return 0;
    }
    for(int i=0;i<min(x.size(),y.size());++i)
    {
        if(s[x[i]]<s[x[i]])return 1;
        if(s[y[i]]<s[x[i]])return 0;
    }
    return x.size()<y.size();
}
/*inline bool operator ==(vector<int> x,vector<int> y)
{
    if(x.num.size()==0&&y.num.size()==0)return 1;
    if(x.num.size()!=y.num.size())return 0;
    for(int i=0;i<x.num.size();++i)
    {
        if(!(s[x.num[i]]==s[y.num[i]]))return 0;
    }
    return 1;
}*/
inline bool cmp(mugun x,mugun y)
{
    return s[x.num]<s[y.num];
}
inline bool cmp1(int x,int y)
{
    return s[y]<s[x];
}
void dfs(int k,int fa)
{
    int len1=len;
    for(auto i:g[k])
    {
        if(i==fa)continue;
        dfs(i,k);
    }
    for(int i=len1;i<len;++i)
    {
        //printf("2:  %lld %lld %lld\n",k,fa,cf[i]);
        s[dis[k].num].push_back(cf[i]);
    }
    sort(s[dis[k].num].begin(),s[dis[k].num].end(),cmp1);
    //printf("%lld %lld %lld\n",k,fa,len);
    cf.push_back(dis[k].num);len++;
}
signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%lld%lld",&c,&n);
    for(int j=1;j<=n;++j)dis[j].num=gm();
    for(int i=1;i<n;++i)
    {
        int t1,t2;
        scanf("%lld%lld",&t1,&t2);
        g[t1].push_back(t2);
        g[t2].push_back(t1);
    }
    for(int i=1;i<=n;++i)
    {
        cf.clear();len=0;
        //printf("%lld:\n",i);
        len=0;
        for(int j=1;j<=n;++j)
        {
            s[dis[j].num].clear(),dis[j].id=j;
        }
        dfs(i,i);
        //for(int j=1;j<=n;++j)
        //{
            //printf("%lld %lld:",j,dis[j].num);
            //for(auto k:s[dis[j].num])printf("%lld ",k);
            //puts("");
       // }
        /*for(int j=1;j<=n;++j)
        {
            for(int k=1;k<=n;++k)
            {
                printf("start %lld %lld\n",j,k);
                (s[dis[j].num]<s[dis[k].num]);
            }
        }*/
        sort(dis+1,dis+1+n,cmp);
        //printf("%lld\n",i);
        reverse(dis+1,dis+1+n);
        a[i][dis[1].id]=1;
        for(int j=2;j<=n;++j)
        {
            if(s[dis[j].num]==s[dis[j-1].num])//in human language,they equal.
            {
                a[i][dis[j].id]=a[i][dis[j-1].id];
            }
            else a[i][dis[j].id]=a[i][dis[j-1].id]+1;
        }
    }
    /*for(int i=1;i<=n;++i)
    {
        for(int j=1;j<=n;++j)printf("%lld ",a[i][j]);
        puts("");
    }*/
    scanf("%lld",&m);
    for(int i=1;i<=m;++i)
    {
        int t1,t2,t3,t4,t5;
        scanf("%lld%lld%lld%lld%lld",&t1,&t2,&t3,&t4,&t5);
        if(a[t1][t2]<=t5)printf("1\n");
        else printf("0\n");
    }
    return 0;
}
