#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 255, M = 1e6+24, mod = 998244353;
int n, m;
int a[N], b[N];
bool vis;
int ans[N];
bool dfs(deque<int> dq, int k, vector<int> ve)
{
    if(k == n - m)
    {
        for(int i = 1; i <= m; i++)
        {
            int na = dq.front();
            dq.pop_front();
            if(na != b[i]) {return false;}
        }
        vis = 1;
        for(int i = 0; i < (int)ve.size() ; i++)
        {
            ans[i] = ve[i];
        }
        return true;
    }
    ve.push_back(1);
    int x, y;
    x = dq.front();
    dq.pop_front();
    y = dq.front();
    dq.pop_front();
    dq.push_back(x ^ y);
    bool v = dfs(dq, k + 1, ve);
    if(v)return 1;
    dq.pop_back();
    dq.push_front(y);
    dq.push_front(x);
    ve[(int)ve.size() - 1] = 2;
    x = dq.back();
    dq.pop_back();
    y = dq.back();
    dq.pop_back();
    dq.push_front(x ^ y);
    v = dfs(dq, k + 1, ve);
    return v;
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int _, T;
    cin >> _ >> T;
    while(T--)
    {
        cin >> n >> m;
        for(int i = 1; i <= n; i++)cin >> a[i];
        for(int i = 1; i <= m; i++)cin >> b[i];
        if(m == 1)
        {
            int k = 0;
            for(int i = 1;i <= n; i++)
            {
                k ^= a[i];
            }
            if(k != b[1])
            {
                cout << "No\n";
            }
            else
            {
                cout << "Yes\n";
                for(int i = 1; i <= n - m; i++)cout << 1 << (i == (n - m) ? "\n" : " ");
            }
            continue;
        }
        deque<int> d;
		vector<int> vc;
		for(int i = 1; i <= n; i++)
		{
			d.push_back(a[i]);
		}
		if(dfs(d, 0, vc))
		{
			cout << "Yes\n";
			for(int i = 0; i < n - m; i++)cout << ans[i] << (i == (n - m - 1) ? "\n" : " ");
		}
		else
		{
			cout << "No\n";
		}
    }
	return 0;
}
