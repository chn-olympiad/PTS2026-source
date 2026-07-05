#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
using namespace std;
const int N = 300;
ll c, t, n, m, a[N], b[N], ans[N];
bool flag = false;
bool check()
{
	deque<ll> q;
	for(ll i = 1; i <= n; i ++) q.push_back(a[i]);
	for(ll i = 1; i <= n - m; i ++)
	{
		if(ans[i] == 1)
		{
			ll now1 = q.front();
			q.pop_front();
			ll now2 = q.front();
			q.pop_front();
			q.push_back(now1 ^ now2);
		}else
		{
			ll now1 = q.back();
			q.pop_back();
			ll now2 = q.back();
			q.pop_back();
			q.push_front(now1 ^ now2);
		}
	}
	for(ll i = 1; i <= m; i ++)
	{
		if(q.front() != b[i]) return false;
		q.pop_front();
	}
	return true;
}
void dfs(ll x)
{
	if(flag) return;
	if(x == n - m + 1)
	{
		if(check())
		{
			flag = true;
			cout << "Yes" << endl;
			for(ll i = 1; i <= (n - m); i ++) cout << ans[i] << " ";
			cout << endl;
		}
		return;
	}
	ans[x] = 1;
	dfs(x + 1);
	ans[x] = 2;
	dfs(x + 1);
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> t;
	while(t --)
	{
		flag = false;
		cin >> n >> m;
		for(ll i = 1; i <= n; i ++) cin >> a[i];
		for(ll i = 1; i <= m; i ++) cin >> b[i];
		for(ll i = 1; i <= (n - m); i ++) ans[i] = 0;
		dfs(1);
		if(flag == false)
		{
			cout << "No" << endl;
		}
	}
	return 0;
}
