#include<bits/stdc++.h>
using namespace std;
#define int long long

int len,n,k;
bool flag;

int a[30],b[30];

bool checkmx(int l,int r)
{
	for(int i = 1;i <= min(n,r - l + 1);i++)
	{
		if(a[i] < b[l + i - 1]) return 0;
		if(b[l + i - 1] < a[i]) return 1;
	}
	if(r - l + 1 < n) return 1;
	return 0;
}

bool check()
{
	// 首先 check 字串
	bool fl = 0;
	for(int st = 1;st <= len - n + 1;st++) 
	{
		bool cc = 1;
		for(int j = 1;j <= n;j++) if(a[j] != b[st + j - 1]) cc = 0;
		if(cc) fl = 1;
	}
	if(!fl) return 0;
	
	
	int cnt = 0;
	for(int l = 1;l <= len;l++)
		for(int r = l;r <= len;r++) 
			if(checkmx(l,r)) cnt++;
	return (cnt == k);
}

void dfs(int pos)
{
	if(flag) return;
	if(pos > len)
	{
		if(check())
		{
			flag = 1;
			for(int i = 1;i <= len;i++) cout << b[i];
			cout << "\n";
		}
		return;
	}
	
	if(flag) return;
	b[pos] = 0;
	dfs(pos + 1);
	if(flag) return;
	b[pos] = 1;
	dfs(pos + 1);
	if(flag) return;
}

void solve_A()
{
	cin >> n >> k;
	for(int i = 1;i <= n;i++)
	{
		char ch;cin >> ch;
		a[i] = ch - '0';
	}
	flag = 0;
	for(len = n;len <= 15;len++)
	{
		dfs(1);
		if(flag) break;
	}
	if(!flag) cout << "Impossible\n"; 
}

void solve_B()
{
	// 考虑对于全都是 0 的情况怎么做
	// 直接在原串基础上扩展 
	// 加完了
	cin >> n >> k;
	string s;
	cin >> s;
	int ll = s.size();
	cout << s;
	int nowans = (ll - 1) * ll / 2;
	// 考虑在一个连续段后面接上一个 0 产生的贡献是 min(n,len + 1)
	while(nowans < k)
	{
		if(nowans + min(n,ll + 1) <= k) cout << 0,nowans += min(n,ll + 1),ll++;
		else cout << 1,ll = 0;
	} 
	return;
}

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int c,T;
	cin >> c >> T;
	while(T--)
	{
		if(c >= 4 && c <= 6) solve_B();
		if(c <= 3) solve_A();
	}
	return 0;
}
