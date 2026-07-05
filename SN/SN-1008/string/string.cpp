//SN-1008 李中易 西安辅轮中学 
#include <bits/stdc++.h>
#define int long long
using namespace std;
const int maxn = 210;

int opt, T, n, sum, k, minn;
string s, ans, t[maxn];

void dfs(int now, int flag)
{
	if(now > 15)  return;
	int add = 0, fla = flag;
	for(int i = 1; i <= now; i++)
	{
		t[i] += "0";
		if(t[i] < s)  add++;
		if(t[i] == s && flag == 0)  fla = 1;
	}
	sum += add;
	if(sum == k && (minn == -1 || now < minn) && fla == 1)
	{
		minn = now;
		ans = t[1];
	}
	dfs(now + 1, fla);
	sum -= add;
	for(int i=1; i <= now; i++)
	{
		auto it = t[i].end(); it--;
		t[i].erase(it);
	}
	
	add = 0, fla = flag;
	for(int i = 1; i <= now; i++)
	{
		t[i] += "1";
		if(t[i] < s)  add++;
		if(t[i] == s && flag == 0)  fla = 1;
	}
	sum += add;
	if(sum == k && (minn == -1 || now < minn) && fla == 1)
	{
		minn = now;
		ans = t[1];
	}
	dfs(now + 1, fla);
	sum -= add;
	for(int i=1; i <= now; i++)
	{
		auto it = t[i].end(); it--;
		t[i].erase(it);
	}
	return;
}

signed main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	cin >> opt >> T;
	if(1 <= opt && opt <= 3)  while(T--)
	{
		minn = -1;
		cin >> n >> k;
		cin >> s;
		dfs(1, 0);
		if(minn == -1)  cout << "Impossible\n";
		else  cout << ans << "\n";
	}
	else if(4 <= opt && opt <= 6)  while(T--)
	{
		cin >> n >> k >> s;
		minn = n * (n - 1) / 2; minn += n - 1;
		if(minn > k || n == 1)  cout << "Impossible\n";
		else
		{
			cout << s;
			k -= minn;
			n--;
			while(k >= n)
			{
				k -= n;
				cout << 0;
			}
			int jian = n;
			while(k != 0)
			{
				if(k < jian)
				{
					cout << 1;
					jian = 1;
				}
				k -= jian; cout << 0;
				jian++;
			}
			cout<<"\n";
		}
	}
	else  cout<<"不会了QWQ";
	return 0;
}
//纯骗分来的 
