#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

const int N = 510;
int cid;
bool e[N][N],e1[N][N];
void init(int c, int t)
{
    cid = c;
    return;
}
int X[N],sum;
vector<vector<int>> S;
void solve(int k)
{
    int cnt0=0,cnt1=0;
    for(int i=1;i<=k;i++)
    {
        for(int j=i+1;j<=k;j++)
        {
            if(e[X[i]][X[j]]) cnt1++;
            else cnt0++;
        }
    }
    if(cnt0 > cnt1)
    {
        sum += cnt0-cnt1;
        vector<int> INS;
        for(int i=1;i<=k;i++)
        {
            INS.push_back(X[i]);
            for(int j=i+1;j<=k;j++)
            {
                e[X[i]][X[j]] ^= 1;
            }
        }
        S.push_back(INS);
    }
}
void dfs(int now,int n,int k,int lst)
{
    if(now > k) {solve(k);return;}
    for(int i=lst+1;i<=n;i++)
    {
        X[now] = i;
        dfs(now+1,n,k,i);
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    memset(e,0,sizeof(e));
    sum = m;
    for(int i=0;i<m;i++)
    {
        e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
    }
    vector<vector<int>>().swap(S);
    if(k == 3)
    {
        int ret=0;
        for(int i=1;i<=n;i++)
        {
            for(int j=i+1;j<=n;j++)
            {
                for(int k=j+1;k<=n;k++)
                {
                    int cnt0=0,cnt1=0;
                    if(e[i][j]) cnt1++;
                    if(e[i][k]) cnt1++;
                    if(e[j][k]) cnt1++;
                    if(cnt1 <= 1)
                    {
                        vector<int> INS;
                        INS.push_back(i);
                        INS.push_back(j);
                        INS.push_back(k);
                        S.push_back(INS);
                        e[i][j] ^= 1;
                        e[i][k] ^= 1;
                        e[j][k] ^= 1;
                    }
                }
            }
        }
        for(int i=1;i<=n;i++)
        {
            for(int j=i+1;j<=n;j++)
            {
                for(int k=j+1;k<=n;k++)
                {
                    int cnt0=0,cnt1=0;
                    if(e[i][j]) cnt1++;
                    if(e[i][k]) cnt1++;
                    if(e[j][k]) cnt1++;
                    if(cnt1 <= 1)
                    {
                        vector<int> INS;
                        INS.push_back(i);
                        INS.push_back(j);
                        INS.push_back(k);
                        S.push_back(INS);
                        e[i][j] ^= 1;
                        e[i][k] ^= 1;
                        e[j][k] ^= 1;
                    }
                }
            }
        }
        for(int i=1;i<=n;i++)
        {
            for(int j=i+1;j<=n;j++)
            {
                for(int k=j+1;k<=n;k++)
                {
                    int cnt0=0,cnt1=0;
                    if(e[i][j]) cnt1++;
                    if(e[i][k]) cnt1++;
                    if(e[j][k]) cnt1++;
                    if(cnt1 <= 1)
                    {
                        vector<int> INS;
                        INS.push_back(i);
                        INS.push_back(j);
                        INS.push_back(k);
                        S.push_back(INS);
                        e[i][j] ^= 1;
                        e[i][k] ^= 1;
                        e[j][k] ^= 1;
                    }
                }
            }
        }
        for(int i=1;i<=n;i++)
        {
            for(int j=i+1;j<=n;j++)
            {
                for(int k=j+1;k<=n;k++)
                {
                    int cnt0=0,cnt1=0;
                    if(e[i][j]) cnt1++;
                    if(e[i][k]) cnt1++;
                    if(e[j][k]) cnt1++;
                    if(cnt1 <= 1)
                    {
                        vector<int> INS;
                        INS.push_back(i);
                        INS.push_back(j);
                        INS.push_back(k);
                        S.push_back(INS);
                        e[i][j] ^= 1;
                        e[i][k] ^= 1;
                        e[j][k] ^= 1;
                    }
                }
            }
        }
        for(int i=1;i<=n;i++)
        {
            for(int j=i+1;j<=n;j++)
            {
                if(e[i][j]) ret++;
            }
        }
        report(ret);
        for(auto X:S)
        {
            invert(X);
        }
    }
    else
    {
        memcpy(e1,e,sizeof(e));
        for(int i=1;i<=100;i++)
        {
            dfs(1,n,k,0);
        }
        report(sum);
        for(auto X:S)
        {
            invert(X);
        }
    }
}
