#include<bits/stdc++.h>

#define int long long 
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
int n,m,c,T;
string str,t,tmp,ans;
void DFS(int step)
{
	if(step == 16) return ;
	int tot = 0;bool vis = 1;
	for(int i=0;i<t.size();i++)
		for(int len=0;i+len<t.size();len++)
		{
			tmp = "";
			for(int k=i;k<=i+len;k++)
				tmp += t[k];
			if(tmp < str) tot++;
			if(tmp == str) vis = 0;
			if(tot > m) break;
		}
	if(tot == m && !vis) 
	{
		if(ans == "Impossible") ans = t;
		if(ans.size() > t.size()) ans = t;
		return ;
	}
	t += '0';
	DFS(step + 1);
	t.pop_back();
	t += '1';
	DFS(step + 1);
	t.pop_back();
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>m>>str;
		ans = "Impossible";
		if(c <= 3)
		{
			DFS(1);
			cout<<ans<<"\n";
		}
		else if(c >= 4 && c <= 6)
		{
			m -= n * (n+1) / 2 - 1;
			if(m < 0) {cout<<"Impossible\n";continue;}
			t = str;
			n--;
			if(!(m%n)) 
			{
				cout<<str;
				for(int i=1;i<=m/n;i++) cout<<"0";
				cout<<"\n";continue;
			}
		}
	}
	return 0;
}