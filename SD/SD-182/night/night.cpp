#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn = 510;
int a[maxn],b[maxn];
int n ,m;
bool flag;

int op[maxn];

bool check()
{
	deque<int> q;
	for(int i = 1;i <= n;i++) q.push_back(a[i]);
	for(int i = 1;i <= n - m;i++)
	{
		if(op[i] == 1)
		{
			int u = q.front();
			q.pop_front();
			int v = q.front();
			q.pop_front();
			
			q.push_back(u ^ v);
		}
		else
		{
			int u = q.back();
			q.pop_back();
			int v = q.back();
			q.pop_back();
			
			q.push_front(u ^ v);
		}
	}
	
	bool vss = 1;
	for(int i = 1;i <= m;i++)
	{
		int u = q.front();
		q.pop_front();
		if(u != b[i]) vss = 0;
	}
	return vss;
}

void dfs(int pos)
{
	if(flag) return;
	if(pos > n - m)
	{
		if(check())
		{
			cout << "Yes\n";
			for(int i = 1;i <= n - m;i++) cout << op[i] << " ";
			cout << "\n";
			flag = 1;
		}
		return;
	}	
	if(flag) return;
	op[pos] = 1;
	dfs(pos + 1);
	if(flag) return;
	op[pos] = 2;
	dfs(pos + 1);
	if(flag) return;
}


void solve_A()
{
	cin >> n >> m;
	for(int i = 1;i <= n;i++) cin >> a[i];
	for(int i = 1;i <= m;i++) cin >> b[i];
	flag = 0;
	dfs(1);
	if(!flag) cout << "No\n";
	return;
}

void solve_B()
{
	cin >> n >> m;
	int sum = 0;
	for(int x,i = 1;i <= n;i++) cin >> x,sum ^= x;
	int y;cin >> y;
	if(sum == y)
	{
		cout << "Yes\n";
		for(int i = 1;i <= n - m;i++) cout << "1 ";
		cout << "\n";
	}
	else cout << "No\n";
}

signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int c,T;
	cin >> c >> T;
	while(T--) 
	{
		if(c <= 2) solve_A();
		else if(c == 3) solve_B();
	}
	return 0;
}
