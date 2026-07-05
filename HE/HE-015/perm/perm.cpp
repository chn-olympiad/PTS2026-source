#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <vector>
#include <set>
#include "perm.h"
using namespace std;

const int NR = 3e4 + 10;

vector<int> perm(int n)
{
    /*int cntquery = 0;*/
    vector<int> res(n, -1), pos(n, -1);
    int l = 0, r = n - 1;
    int mex = n;
    while (l < r)
    {
        int resl = -1, resr = -1;
        if (res[l] == -1) resl = query(l + 1, r);
        else resl = res[l];
        if (res[r] == -1) resr = query(l, r - 1);
        else resr = res[r];
        if (resl != mex) res[l] = resl;
        if (resr != mex) res[r] = resr;
        if (resl != mex && resr != mex)
        {
            if (resl > resr)
            {
                l ++;
                mex = resl;
            }
            else
            {
                r --;
                mex = resr;
            }
        }
        else
        {
            if (resl == mex) l ++;
            if (resr == mex) r --;
        }
    }
    /*printf("l = %d, r = %d\n", l, r);
    for (int i = 0; i < n; i ++)
    {
        printf("%d ", res[i]);
    }
    puts("");
    printf("cntquery = %d\n", cntquery);*/
    for (int i = 0; i < n; i ++)
    {
        if (res[i] != -1) pos[res[i]] = i;
    }
    set<int> s;
    s.clear();
    for (int i = 0; i < n; i ++)
    {
        s.insert(i);
    }
    for (int i = 0; i < n; i ++)
    {
        if (pos[i] == -1)
        {
            auto it = s.lower_bound(l);
            pos[i] = *it;
            res[pos[i]] = i;
            s.erase(it);
        }
        else
        {
            l = min(l, pos[i]);
            r = max(r, pos[i]);
            s.erase(pos[i]);
        }
    }
    return res;
}

void init(int c, int t)
{
    return;
}