#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t)
{
    srand(114514);
    srand(rand()+1919810);
    return;
}
//map<vector<int>,bool> mp;
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    //mp.clear();
    bool a[20][20]={};
    int ans=0,ansi=0;
    vector<int> ys[510];
    for(int i=0;i<m;++i)
    {
        a[u[i]][v[i]]=1;
        a[v[i]][u[i]]=1;
    }
    for(int i=1;i<=n;++i)
        for(int j=1;j<=n;++j)ans+=a[i][j];
    ans=ans/2;
    for(int i=1;i<=p;++i)
    {
        bool b[20]={};
        vector<int> c;
        ccf:
        while(c.size()<k)
        {
            int t=rand()%n+1;
            if(b[t]==0)c.push_back(t),b[t]=1;
        }
        //sort(c.begin(),c.end());
        //if(mp[c]==0)mp[c]=1;
        //else goto ccf;
        /*for(auto i:c)
        {
            printf("%lld ",i);
        }
        puts("");*/
        for(auto ii:c)
        {
            for(auto j:c)a[ii][j]=a[ii][j]^1;
        }
        ys[i]=c;
        int res=0;
        for(int ii=1;ii<=n;++ii)
        {
        for(int j=1;j<=n;++j)if(ii!=j)res+=a[ii][j];
        }
        res=res/2;
        if(res>ans)
        {
            ans=res;
            ansi=i;
        }
        /*for(int ii=1;ii<=n;++ii)
        {
            for(int j=1;j<=n;++j)
            {
                printf("%lld ",a[ii][j]);
            }
            puts("");
        }
            puts("");*/
    }
    //printf("%lld\n",ans);
    report(ans);
    for(int i=1;i<=ansi;++i)
    {
        /*for(auto j:ys[i])
        {
            printf("%lld ",j);
        }
        puts("");*/
        invert(ys[i]);
    }
}
