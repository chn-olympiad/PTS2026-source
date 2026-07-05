#include <bits/stdc++.h>
#include "perm.h"
#define loop(a,b)  for (int a = 1 ; a <= b ; ++a)
#define lop(a,b,c) for (int a = b ; a <= c ; ++a)
using namespace std;
int T;
void init(int c, int t)
{
    T=c;
}

vector<int> perm(int n)
{
    vector<int> res(n),t(n);
    vector<bool> vis(n);
    res[0]=0;
    t[0]=1;
    int cntin=1,cntnu=1;
    loop(i,n-1)
    {
        t[i]=query(0,i);
        if (t[i-1]!=t[i])
        {
            res[i]=cntnu++;
            vis[i]=1;
            while (cntnu<t[i])
            {
                while (vis[cntin]) cntin++;
                vis[cntin]=1;
                res[cntin]=cntnu++;
            }
        }
    }

    return res;
}
