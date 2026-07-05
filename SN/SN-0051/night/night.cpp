//西北工业大学附属中学 Collapsarr
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'

inline int read()
{
	int x = 0,f = 1;
	char ch = getchar();
	while('0'>ch||ch>'9')
	{
		if(ch=='-')
		{
			f = -1;
		}
		ch = getchar();
	}
	while('0'<=ch&&ch<='9')
	{
		x = (x<<3) + (x<<1) + ch - '0';
		ch = getchar();
	}
	return x * f;
}

const int inf = 1e18,N = 300;

int n,m,a[N],b[N];
vector<int> B;
bool f;

inline pair<vector<int>,int> dfs(vector<int> a)
{
	if(f)
	{
		pair<vector<int>,int> f;
		return f;
	}
	if(a.size()==B.size())
	{
		vector<int> ans;
		f = 1;
		for(int i = 0;i<m;i++)
		{
			f &= a[i] == B[i];
		}
		if(f)
		{
			return {ans,1};
		}
		else
		{
			return {ans,0};
		}
	}
	pair<vector<int>,int> ans;
	ans.second = 0,ans.first.clear();
	vector<int> A = a;
	int x = a.back();
	a.pop_back();
	int y = a.back();
	a.pop_back();
	reverse(a.begin(),a.end());
	a.push_back(x^y);
	reverse(a.begin(),a.end());
	pair<vector<int>,int> ANS = dfs(a);
	if(ANS.second)
	{
		ANS.first.push_back(2);
		return ANS;
	}
	reverse(A.begin(),A.end());
	x = A.back();
	A.pop_back();
	y = A.back();
	A.pop_back();
	reverse(A.begin(),A.end());
	A.push_back(x^y);
	ANS = dfs(A);
	if(ANS.second)
	{
		ANS.first.push_back(1);
		return ANS;
	}
	return ans;
}

signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int C = read(),T = read();
	if(C==1||C==2)
	{
		for(;T;T--)
		{
			n = read(),m = read();
			vector<int> a,b;
			for(int i = 1;i<=n;i++)
			{
				a.push_back(read());
			}
			for(int i = 1;i<=m;i++)
			{
				b.push_back(read());
			}
			B = b;
			f = 0;
			pair<vector<int>,int> ans = dfs(a);
			if(ans.second)
			{
				cout<<"Yes"<<endl;
				reverse(ans.first.begin(),ans.first.end());
				for(int i = 0;i<ans.first.size();i++)
				{
					cout<<ans.first[i]<<' ';
				}
				cout<<endl;
			}
			else
			{
				cout<<"No"<<endl;
			}
		}
	}
	else if(C==3)
	{
		for(;T;T--)
		{
			n = read(),m = read();
			int A = 0,B = 0;
			for(int i = 1;i<=n;i++)
			{
				A ^= (a[i] = read());
			}
			for(int j = 1;j<=m;j++)
			{
				B ^= (b[j] = read());
			}
			if(A==B)
			{
				cout<<"Yes"<<endl;
				for(int i = 1;i<=n-m;i++)
				{
					cout<<1<<' ';
				}
				cout<<endl;
			}
			else
			{
				cout<<"No"<<endl;
			}
		}
	}
	else
	{
		for(;T;T--)
		{
			n = read(),m = read();
			int A = 0,B = 0;
			for(int i = 1;i<=n;i++)
			{
				A ^= (a[i] = read());
			}
			for(int j = 1;j<=m;j++)
			{
				B ^= (b[j] = read());
			}
			if(A==B)
			{
				cout<<"Yes"<<endl;
				for(int i = 1;i<=n-m;i++)
				{
					cout<<1<<' ';
				}
				cout<<endl;
			}
			else
			{
				cout<<"No"<<endl;
			}
		}
	}
	return 0;
}
