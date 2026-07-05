#include <bits/stdc++.h>
//#define int long long
#define min(a,b) (a<b?a:b)
#define loop(a,b) for (int a = 1 ; a <= b ; ++a)
#define lop(a,c,b)for (int a = c ; a <= b ; ++a)
using namespace std;
string s;
int n,k;
map<string,bool> mp;
bool dfs(string t)
{
	queue<string> q;
	q.push(t);
	mp.clear();
	while (q.size())
	{
		string a=q.front(),b=s;
		int ans=0;
		q.pop();
		if (mp[a]) continue;
		mp[a]=1;
		if (a.size()>15) continue;
		lop(i,0,a.size()-1)
		lop(j,i,a.size()-1)
		{
			string t;
			lop(k,i,j)
			{
				t.push_back(a[k]);
			}
			if (t<b)
			{
				ans++;
			}
		}
		if (ans>k) continue;
		if (ans==k)
		{
			cout << a << endl;
			return 1;
		}
		q.push(a+"1");
		q.push(a+"0");
		q.push("1"+a);
		q.push("0"+a);
	}
	return 0;
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int Tt,T;
	cin >> Tt >> T;
	while (T--)
	{
		cin >> n >> k;
		cin >> s;
		if (Tt<=3)
		{
			if (!dfs(s)) cout << "Impossible" << endl;
			
		}
		if (Tt>=4&&Tt<=6) 
		{
			string ans;
			int sum=0;
			while (sum+min(n-1,ans.size()+1)<=k)
			{
				sum+=min(n-1,ans.size()+1);
				ans.push_back('0');
			}
			if (ans.size()<s.size()) 
			{
				cout << "Impossible" << endl;
				continue;
			}
			while (sum<k)
			{
				ans.push_back('1');
				int sz=0;
				while (sum+min(n-1,sz+1)<=k)
				{
					ans.push_back('0');
					sum+=min(n-1,sz+1);
					sz++;
				}
				
			}
			if (sum==k) 
			{
				cout << ans << endl;
			} else {
				cout << "Impossible" << endl;
				continue;
			}
		}
	}
	return 0;
}
/*
0 5 1 1 1 1 1 0 3 9 101 4 17 1100  4 20 1100  

*/
