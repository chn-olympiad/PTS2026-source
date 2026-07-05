#include "starmap.h"
#include <bits/stdc++.h>
bool mp[20][20];
void init(int c,int t)
{
    return ;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    memset(mp,0,sizeof mp);
    report(n*(n-1)/2);
    std::vector <int> res;
    bool flg;
    while(p--)
    {
        res.clear();
        for(int i=1;i<=n;i++)
        {
            flg=1;
            if(res.empty())
            {
                for(int j=1;j<=n;j++)
                    if(j!=i&&mp[i][j]==0)
                        res.push_back(i);
                continue;
            }
            for(int j:res)
                if(mp[i][j])
                    flg=0;
            if(flg)
                res.push_back(i);
            if(res.size()==k)
                break;
        }
        if(res.size()<k)
            break;
        invert(res);
        for(int i:res)
            for(int j:res)
                if(i!=j)
                    mp[i][j]=!mp[i][j];
    }
}
//why it isn't called checker.cpp but grader.cpp?
//daitai,ai,nai.
