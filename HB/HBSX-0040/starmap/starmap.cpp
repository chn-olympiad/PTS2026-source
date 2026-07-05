#include<cstdio>
#include<vector>
#include<algorithm>
#include"starmap.h"
using namespace std;
const int N=520;

struct Node
{
    vector <int> a;
    int add;
    bool operator < (const Node &x) const
    {
        return add>x.add;
    }
};
int mp[N][N];
vector <Node> ans;

void init(int abc,int t)
{
    return ;
}

void starmap(int n,int m,int k,int p,vector <int> u,vector <int> v)
{
    ans.clear();
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++) mp[i][j]=0;
    for(int i=0;i<m;i++) mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
    if(k==2)
    {
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                if(!mp[i][j]) invert(vector <int> {i,j});
    }
    else if(k==3)
    {
        int cnt=0;
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                for(int k=j+1;k<=n;k++)
                {
                    cnt+=mp[i][j];
                    cnt+=mp[i][k];
                    cnt+=mp[j][k];
                    if(cnt<=1)
                    {
                        mp[i][j]^=1;
                        mp[j][k]^=1;
                        mp[i][k]^=1;
                        if(cnt==1) ans.push_back({{i,j,k},1});
                        else ans.push_back({{i,j,k},3});
                    }
                    cnt=0;
                }
        sort(ans.begin(),ans.end());
        int num=min(p,(int)ans.size());
        for(int i=0;i<num;i++) m+=ans[i].add;
        report(m);
        for(int i=0;i<num;i++) invert(ans[i].a);
    }
    else if(k==4)
    {
        int cnt=0;
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                for(int k=j+1;k<=n;k++)
                    for(int ii=k+1;ii<=n;ii++)
                    {
                        cnt+=mp[i][j];
                        cnt+=mp[i][k];
                        cnt+=mp[j][k];
                        cnt+=mp[i][ii];
                        cnt+=mp[j][ii];
                        cnt+=mp[k][ii];
                        if(cnt<=2)
                        {
                            mp[i][j]^=1;
                            mp[j][k]^=1;
                            mp[i][k]^=1;
                            mp[i][ii]^=1;
                            mp[j][ii]^=1;
                            mp[k][ii]^=1;
                            if(cnt==1) ans.push_back({{i,j,k,ii},1});
                            else if(cnt==2) ans.push_back({{i,j,k,ii},2});
                            else ans.push_back({{i,j,k,ii},6});
                        }
                        cnt=0;
                    }
        sort(ans.begin(),ans.end());
        int num=min(p,(int)ans.size());
        for(int i=0;i<num;i++) m+=ans[i].add;
        report(m);
        for(int i=0;i<num;i++) invert(ans[i].a);
    }
    else report(m);
}