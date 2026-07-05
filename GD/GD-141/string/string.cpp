// It seems that SX is too hard for me to finish.
#include <bits/stdc++.h>
using namespace std;
long long c, n, m, T;
bool t;
string s, ss;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin >> c >> T;
	while(T--)
	{
		cin >> n >> m >> s;
		queue <string> q;
		q.push(s);
		while(q.size())
		{
			ss = q.front();
			q.pop();
			long long ans = 0;
			for (long long i = 1; i <= ss.size(); i++)
				for (long long j = 0; j <= ss.size() - i; j++)
					if (s < ss.substr(j, i))
						ans++;
			if (ans == m)
			{
				t = true;
				break;
			}
			if (ss.size() < 15)
			{
				q.push("0" + ss);
				q.push("1" + ss);
				q.push(ss + "1");
				q.push(ss + "0");
			}
		}
		if (t)
			cout << ss << "\n";
		else
			cout << "Impossible\n";
	}
}
