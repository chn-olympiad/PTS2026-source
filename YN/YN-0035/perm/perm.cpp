#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

int id;
int mex[110][110];

void init(int c, int t) 
{
    id = c;
    return;
}

int bkt[30010], vis[30010];
int N;

int calc(const vector<int> &res, int l, int r)
{
    for(int i = 0; i <= N + 1; i++)
    {
        bkt[i] = 0;
    }

    for(int i = l; i <= r; i++)
    {
        bkt[res[i]]++;
    }
    for(int i = 0; i <= N + 1; i++)
    {
        if(bkt[i] == 0)
        {
            return i;
        }
    }

    return -1;
}

int Getpos0()
{
    int l = 0, r = N - 1;

    while(l < r)
    {
        int mid = (l + r) / 2;

        if(query(l, mid) == 0)
        {
            l = mid + 1; 
        }
        else
        {
            r = mid;
        }
    }

    return l;
}

vector<int> perm(int n) 
{
    vector<int> now, res;

    N = n;
    if(n <= 10)
    {
        for(int i = 0; i < n; i++)
        {
            for(int j = i; j < n; j++)
            {
                mex[i][j] = query(i, j);
            }
            res.push_back(i);
        }

        do
        {
            bool OK = true;
            for(int i = 0; i < n; i++)
            {
                for(int j = i; j < n; j++)
                {
                    OK &= (mex[i][j] == calc(res, i, j));
                }
            }

            if(OK)
            {
                return res;
            }
        }
        while(next_permutation(res.begin(), res.end()));
    }
    else if(id == 11 || id == 12)
    {
        for(int i = 0; i < n; i++)
        {
            res.push_back(-1);
        }

        int k = Getpos0();

        res[k] = 0;
        int l = k, r = k, cnt = 2;

        while(l != 0 || r != n - 1)
        {
            // fprintf(stderr, "%d %d\n", l, r);
            if(l >= 1 && query(l - 1, r) == cnt)
            {
                l--;
                res[l] = cnt - 1;
                cnt++;
            }
            else
            {
                r++;
                res[r] = cnt - 1;
                cnt++;
            }
        }

        return res;
    }

    int k = Getpos0();
    vector<int> val;

    memset(vis, 0, sizeof(vis));
    for(int i = 0; i < n; i++)
    {
        res.push_back(-1);
        val.push_back(-1);
    }
    res[k] = 0;

    if(k == 0)
    {
        for(int i = 0; i < n; i++)
        {
            val[i] = query(k, i);
        }
        for(int i = 1; i < n; i++)
        {
            if(val[i] != val[i - 1])
            {
                res[i] = val[i - 1];
                vis[val[i - 1]] = 1;
            }
        }
    }
    else                                                            
    {
        int L = k, R = k;

        while(L != 0 || R != n - 1)
        {
            // fprintf(stderr, "%d %d\n", L, R);

            int lst = -1;
            bool OK = false;
            for(int i = 0; i < L; i++)
            {
                int now = query(i, R);

                if(lst != -1 && lst != now)
                {
                    L = min(L, i - 1);
                    R = max(R, i - 1);
                    res[i - 1] = now;
                    vis[now] = true;
                    OK = true;
                    break;
                }

                lst = now;
            }

            if(OK == true)
            {
                continue;
            }

            for(int i = R + 1; i < n; i++)
            {
                int now = query(L, i);

                if(lst != -1 && lst != now)
                {
                    L = min(L, i);
                    R = max(R, i);
                    res[i] = lst;
                    vis[lst] = true;
                    OK = true;
                    break;
                }

                lst = now;
            }
        }
    }

    vector<int> lst;
    vector<pair<int, int>> pos;
    for(int i = n - 1; i >= 1; i--)
    {
        if(vis[i] == 0)
        {
            lst.push_back(i);
        }
    }

    for(int i = 0; i < n; i++)
    {
        if(res[i] == -1)
        {
            pos.push_back({i, i});
        }
    }

    sort(pos.begin(), pos.end());

    for(auto [_, i] : pos)
    {
        res[i] = lst.back();
        lst.pop_back();
    }

    return res;
}
