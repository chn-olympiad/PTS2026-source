#include<bits/stdc++.h>
using namespace std;
int flag=1;
deque<int> cz(deque<int> de, int op)
{
	if(op==1)
	{
		int tp1=de.front();
		de.pop_front();
		int tp2=de.front();
		de.pop_front();
		de.push_back(tp1^tp2);
		return de;
	}
	else
	{
		int bk1=de.back();
		de.pop_back();
		int bk2=de.back();
		de.pop_back();
		de.push_front(bk1^bk2);
		return de;
	}
}
void dfs(deque<int> a, deque<int> b, vector<int> ans)
{
	if(flag==0) return;
	if(a.size()==b.size())
	{
		while(!a.empty())
		{
			if(a.front()!=b.front())
			{
				return;
			}
			a.pop_front(), b.pop_front();
		}
		cout << "Yes\n";
		for(int i=0;i<(int)ans.size();i++)
		{
			cout << ans[i] << " ";
		}
		cout << "\n";
		flag=0;
		return;
	}
	ans.push_back(1);
	dfs(cz(a,1),b,ans);
	if(flag==0) return;
	ans.pop_back();
	ans.push_back(2);
	dfs(cz(a,2),b,ans);
	if(flag==0) return;
	ans.pop_back();
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int c, T;
	cin >> c >> T;
	while(T--)
	{
		int n, m;
		cin >> n >> m;
		vector<int> a(n+5,0), b(m+5,0);
		int sum1=0, sum2=0;
		for(int i=1;i<=n;i++)
		{
			cin >> a[i];
			sum1^=a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin >> b[i];
			sum2^=b[i];
		}
		if(sum1!=sum2)
		{
			cout << "No\n";
			continue;
		}
		if(m==1)
		{
			cout << "Yes\n";
			for(int i=1;i<=n-m;i++)
			{
				cout << 1 << " ";
			}
			cout << "\n";
			continue;
		}
		if(n<=16)
		{
			deque<int> A, B;
			for(int i=1;i<=n;i++)
			{
				A.push_back(a[i]);
			}
			for(int i=1;i<=m;i++)
			{
				B.push_back(b[i]);
			}
			flag=1;
			dfs(A,B,{});
			if(flag==1)
			{
				cout << "No\n";
			}
		}
	}
	return 0;
}
/*
0 1
7 4
4 7 3 7 2 3 4
4 3 3 6

*/
