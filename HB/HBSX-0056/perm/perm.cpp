#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

const int N = 3e4 + 5;

int c, t;
int n, arr[N];
int tree[N * 4];
bool vis[N];
vector<int> v(N);

void build(int p, int l, int r)
{
	if(l == r)
	{
		tree[p] = (1<<arr[l]);
		return;
	}
	int mid = (l + r) >> 1;
	build(p * 2, l, mid);
	build(p * 2 + 1, mid + 1, r);
	tree[p] = tree[p * 2] + tree[p * 2 + 1];
}

int getsum(int p, int s, int t, int l, int r)
{
	if(l <= s && t <= r)
	{
		return tree[p];
	}
	int mid = (s + t) >> 1, sum = 0;
	if(l <= mid) sum += getsum(p * 2, s, mid, l, r);
	if(mid < r) sum += getsum(p * 2 + 1, mid + 1, t, l, r);
	return sum;
}

void init(int c, int t)
{
    freopen("perm.in", "r", stdin);
    freopen("perm.out", "w", stdout);

	cin >> c >> t;
	while(t --)
	{
		cin >> n;
		for(int i = 0;i < n;++ i)
		{
			cin >> arr[i];
		}
		build(1, 0, n - 1);
	}
	return;
}

int query(int l, int r)
{
    int temp = getsum(1, 0, n - 1, l, r);
    for(int i = 0;i < n;++ i)
    {
        if(!((temp >> i) & 1))
        {
            return i;
        }
    }
}

std::vector<int> perm(int n)
{
    memset(vis, false, sizeof vis);
    int len = 1;
	for(int i = n - 2;i >= 0; -- i)
    {
        int temp = query(0, i);
        if(vis[temp])
        {
            for(int j = temp + 1;j < n;++ j)
            {
                if(!vis[j])
                {
                    vis[j] = true;
                    v[i + 1] = j;
                    break;
                }
            }
        }else
        {
            vis[temp] = true;
            v[i + 1] = temp;
        }
    }
	return v;
}
