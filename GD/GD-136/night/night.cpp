#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
#define pb push_back
#define fi first
#define se second
const int N = 5005, mod = 998244353;

int n, m;
int a[N], b[N];
deque<int> B;
//删除一边的两个，在另一边插入它们的异或，a->b
//不难发现总异或和不变，充分吗？ 不充分 

map<deque<int>, bool> vis;
vector<int> ans;
bool flg = false;
void dfs(deque<int> v) {
	if (v.size() < B.size())
		return ;
	if (flg)
		return ;
	if (vis[v])
		return ;
	vis[v] = true;
	if (v == B) {
		flg = true;
		return ;
	}
	deque<int> tmpv = v;
	{
		ans.pb(1);
		int l1 = v.front(); v.pop_front();
		int l2 = v.front(); v.pop_front();
		v.push_back(l1 ^ l2);
		dfs(v);
		if (!flg)
		ans.pop_back();
	}
	v = tmpv;
	if(!flg){
		ans.pb(2);
		int l1 = v.back(); v.pop_back();
		int l2 = v.back(); v.pop_back();
		v.push_front(l1 ^ l2);
		dfs(v);
		if (!flg)
		ans.pop_back();
	}
}

void slv() {
	cin >> n >> m;
	int xa = 0, xb = 0;
	for (int i = 1; i <= n; i++)
		cin >> a[i], xa ^= a[i];
	for (int i = 1; i <= m; i++)
		cin >> b[i], xb ^= b[i];
	while (!B.empty())
		B.pop_back();
	for (int i = 1; i <= m; i++)
		B.push_back(b[i]);
	
	if (xa != xb) {
		cout << "No\n"; 
		return ;
	}
	if (m == 1) { //sub3 4pts
		cout << "Yes\n";
		for (int i = 1; i <= n - m; i++)
			cout << '1';
		cout << '\n';
		return ;
	}
	deque<int> v; 
	for (int i = 1; i <= n; i++)
		v.push_back(a[i]);
	flg = false;
	vis.clear();
	ans.clear();
	dfs(v);
	if (flg) {
		cout << "Yes\n";
		for (auto i: ans)
			cout << i << ' ';
		cout << '\n';
	}
	else {
		cout << "No\n";
	}
}

signed main() {
//	freopen("1.in", "r", stdin); 
//	freopen("1.out", "w", stdout);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	
	int subid, T = 1;
	cin >> subid >> T;
	while (T--)
		slv();
	return 0;
} 
