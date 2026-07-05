#include "perm.h"
#include <bits/stdc++.h>

int nowc, nn, a[30010], p[30010], que1[30010], que2[30010];

void init(int c, int t) 
{
    nowc = c;
    return;
}

int q(int l, int r)
{
    l--;
    r--;
    if(l < 0 || r > nn - 1 || l > r)
        return -1;
    return query(l, r);
}

/*
pos 1~n
num 0~n-1
*/

std::vector<int> perm(int n) 
{
    nn = n;
    std::queue <int> qu;
    memset(que1, -0x3f, sizeof que1);
    memset(que2, -0x3f, sizeof que2);
    memset(p, -0x3f, sizeof p);
    memset(a, -0x3f, sizeof a);
    que1[1] = n;
    for(int i = 2; i <= n; i++)
    {
        que1[i] = q(i, n);
        if(que1[i] < que1[i - 1])
        {
            a[i - 1] = que1[i];
            p[a[i - 1]] = i - 1;
        }
        if(a[i - 1] == 0 || a[i - 1] == 1)
            break;
    }
    que2[n] = n;
    for(int i = n - 1; i >= 1; i--)
    {
        que2[i] = q(1, i);
        if(que2[i] < que2[i + 1])
        {
            a[i + 1] = que2[i];
            p[a[i + 1]] = i + 1;
        }
        if(a[i + 1] == 0 || a[i + 1] == 1)
            break;
    }
    int l = std::min(p[0], p[1]), r = std::max(p[0], p[1]);
    for(int i = l + 1; i < r; i++)
        qu.push(i);
    for(int i = 2; i < n; i++)
        if(p[i] >= 0)
        {
            if(p[i] < l)
            {
                for(int j = p[i] + 1; j < l; j++)
                    qu.push(j);
                l = p[i];
            }
            else if(p[i] > r)
            {
                for(int j = r + 1; j < p[i]; j++)
                    qu.push(j);
                r = p[i];
            }
        }
        else
        {
            p[i] = qu.front();
            qu.pop();
            a[p[i]] = i;
        }
    std::vector <int> v;
    for(int i = 1; i <= n; i++)
        v.push_back(a[i]);
    return v;
    //扎扎师无敌！
}
