/*
SN-0064 赵绎哲 西安高新一中实验中学 
*/

#include <bits/stdc++.h>

using namespace std;

int c, T;
int n, k, len;
string s, str;

bool fdans;
string ans;
queue<string> que;

bool check(string str)
{
	bool fl = true;
	
	for (int i = 0; i + s.size() - 1 < str.size(); ++ i)
	{
		if (str.substr(i, s.size()) == s)
		{
			fl = false;
			break;
		}
	}
	
	if (fl)
	{
		return false;
	}
	
	int cnt = 0;
	
	for (int i = 0; i < str.size(); ++ i)
	{
		for (int len = 1; i + len - 1 < str.size(); ++ len)
		{
			if (str.substr(i, len) < s)
			{
				++ cnt;
			}
		}
	}
	
	return cnt == k;
}

void dfs(int p)
{
	if (fdans)
	{
		return;
	}
	
	if (len <= p)
	{
		if (check(str))
		{
			ans = str;
			fdans = true;
		}
		return;
	}
	
	str[p] = '0';
	dfs(p + 1);
	
	str[p] = '1';
	dfs(p + 1);
}

int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	
	cin >> c >> T;
	
	for (int id_case = 1; id_case <= T; ++ id_case)
	{
		cin >> n >> k >> s;
		
		fdans = false;
		str = "";
		
		for (len = s.size(); len <= 15; ++ len)
		{
			str += '0';
			dfs(0);
			
			if (fdans)
			{
				break;
			}
		}
		
		if (fdans)
		{
			cout << ans << '\n';
		}
		else
		{
			cout << "Impossible\n";
		}
	}
	return 0;
}
