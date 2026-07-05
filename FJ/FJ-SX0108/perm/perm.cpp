#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t)
{
    return ;
}
vector<int> perm(int n)
{
    vector<int> ans(1005);
    int mp[1005][1005];
    int rng[1005][2];
    for(int i=0;i<n;i++)
        for(int j=i;j<n;j++)
            mp[i][j]=query(i,j);
    for(int i=0;i<n;i++)
    {
        if(mp[i][i]>=1)
        {
            ans[i]=0;
            
        }
    }
    return ans;
}