#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t)
{
    return;
}

int a[300010];
bool vis[300010];

std::vector <int> perm(int n)
{
    memset(a, 0, sizeof(a));
    memset(vis, 0, sizeof(vis));
    queue <int> q;
    int nowmexl = n, nowmexr = n, tot = 0;
    int lpos = n - 1, rpos = 0, pos0 = -1;
    while(nowmexl != 0 || nowmexr != 0)
    {
        if(tot == n)break;
        if(nowmexl < nowmexr)
        {
            for(int i = rpos + 1;i < n;i++)
            {
                if(tot == n)break;
                if(i - 1 == pos0)
                {
                    for(int j = nowmexr - 1;j > 0;j--)q.push(j);
                    int k = i - 2;
                    while(k >= 0 && !a[k])
                    {
                        tot++;
                        while(vis[q.front()])q.pop();
                        vis[q.front()] = 1;
                        a[k] = q.front(), q.pop(), k--;
                    }
                    nowmexr = 0;
                    rpos = i;
                    break;
                }
                int x = query(i, n - 1);
                if(x != nowmexr)
                {
                    a[i - 1] = x;
                    tot++;
                    vis[x] = 1;
                    for(int j = nowmexr - 1;j > x;j--)q.push(j);
                    int k = i - 2;
                    while(k >= 0 && !a[k])
                    {
                        tot++;
                        while(vis[q.front()])q.pop();
                        vis[q.front()] = 1;
                        a[k] = q.front(), q.pop(), k--;
                    }
                    nowmexr = x;
                    rpos = i;
                    if(x == 0)pos0 = i - 1;
                    break;
                }
                if(i == n - 1)
                {
                    for(int j = nowmexr - 1;j > 0;j--)q.push(j);
                    int k = i - 1;
                    while(k >= 0 && !a[k])
                    {
                        tot++;
                        while(vis[q.front()])q.pop();
                        vis[q.front()] = 1;
                        a[k] = q.front(), q.pop(), k--;
                    }
                    nowmexr = 0;
                    rpos = i;
                }
            }
        }
        else
        {
            for(int i = lpos - 1;i >= 0;i--)
            {
                if(tot == n)break;
                if(i + 1 == pos0)
                {
                    for(int j = nowmexl - 1;j > 0;j--)q.push(j);
                    int k = i + 2;
                    while(k < n && !a[k])
                    {
                        while(vis[q.front()])q.pop();
                        vis[q.front()] = 1;
                        a[k] = q.front(), q.pop(), k++;
                    }
                    nowmexl = 0;
                    lpos = i;
                    break;
                }
                int x = query(0, i);
                if(x != nowmexl)
                {
                    tot++;
                    a[i + 1] = x;
                    vis[x] = 1;
                    for(int j = nowmexl - 1;j > x;j--)q.push(j);
                    int k = i + 2;
                    while(k < n && !a[k])
                    {
                        while(vis[q.front()])q.pop();
                        vis[q.front()] = 1;
                        a[k] = q.front(), q.pop(), k++;
                        tot++;
                    }
                    nowmexl = x;
                    lpos = i;
                    if(x == 0)pos0 = i + 1;
                    break;
                }
                if(i == 0)
                {
                    for(int j = nowmexl - 1;j > 0;j--)q.push(j);
                    int k = i + 1;
                    while(k < n && !a[k])
                    {
                        tot++;
                        while(vis[q.front()])q.pop();
                        vis[q.front()] = 1;
                        a[k] = q.front(), q.pop(), k++;
                    }
                    nowmexl = 0;
                    lpos = i;
                }
            }
        }
    }
    vector <int> ans;
    for(int i = 0;i < n;i++)ans.push_back(a[i]);
    return ans;
}