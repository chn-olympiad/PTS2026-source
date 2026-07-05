#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

int cc, tt;

void init(int c, int t)
{
    cc = c;
    tt = t;
}

std::vector<int> perm(int n)
{
    vector<int> V;
    int i;
    for (i = 0; i < n; i++)
    {
        V.push_back(-1);//-1 = unknown
    }
    int o;
    for (i = 0; i < n; i++)
    {
        int q = query(i, i);
        if (q)
        {
            V[i] = 0;
            o = i;
            break;
        }
    }
    int l, r;
    l = r = o;
    for (i = 1; i <= n; i++)
    {
        if (l - 1 >= 0 && query(l - 1, r) == i + 1)
        {
            l--;
            V[l] = i;
        }
        else
        {
            r++;
            V[r] = i;
        }
    }
    return V;
}
/*
0 1
9
6 5 4 1 0 2 3 7 8
*/
