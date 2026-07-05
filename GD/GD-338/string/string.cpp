#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s;
int check(string now)
{
	if(now.size() < s.size()) return -1;
	int lens = s.size(),len = now.size();
	bool flag = false;
	for(int i = 0; i+lens <= len; i++)
	{
		if(s == now.substr(i,lens)) flag = true;
	}
	if(!flag) return -1;
	int cnt = 0;
	for(int i = 0; i < len; i++)
	{
		for(int j = i; j < len; j++)
		{
			if(now.substr(i,j-i+1) < s) cnt++;
			if(cnt > k) return 1;
		}
	}
	if(cnt == k) return 0;
	return -1;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin >> c >> t;
	while(t--)
	{
		cin >> n >> k;
		cin >> s;
		if(c <= 3)
		{
			queue<string> q;
			q.push("0");
			q.push("1");
			bool flag = false;
			while(q.size())
			{
				string now = q.front();
				q.pop();
				if(now.size() > 15) break;
				int res = check(now);
				if(res == 0)
				{
					cout << now << '\n';
					flag = true;
					break;
				}
				if(res == 1) continue;
				q.push(now+"0");
				q.push(now+"1");
			}
			if(!flag) cout << "Impossible\n";
		}
		else if(c <= 6)
		{
			if(k < n*(n+1)/2-1) cout << "Impossible\n";
			else
			{
				while(k)
				{
					int len = (k+n*(n-1)/2)/n;
					k -= n*len-n*(n-1)/2;
					while(len--) cout << 0;
					if(k) cout << 1;
//					cout << k << endl;
//					if(k == 5) break;
				}
				cout << '\n';
			}
		}
	}
	return 0;
}
