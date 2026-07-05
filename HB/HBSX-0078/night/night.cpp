#include <bits/stdc++.h>
using namespace std;

const int N = 305;

int n,m,a[N],b[N],op[N];

deque<int> s1,s2,s3;

bool valid()
{
	s3=s1;
	for(int i=1;i<=n-m;i++)
	{
		if(op[i]==1)
		{
			s3.push_back(s3[0]^s3[1]);
			s3.pop_front();
			s3.pop_front();
		}
		else
		{
			s3.push_front(s3[s3.size()-2]^s3[s3.size()-1]);
			s3.pop_back();
			s3.pop_back();
		}
	}
	return s3==s2;
}

bool dfs(int x)
{
	if(x==n-m+1)
	{
		if(valid())
		{
			return 1;
		}
		else
			return 0;
	}
	op[x]=1;
	if(dfs(x+1)) return 1;
	op[x]=2;
	if(dfs(x+1)) return 1;
	return 0;
}

void solve()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++)
	{
		cin>>a[i];
		s1.push_back(a[i]);
	}
	for(int i=1;i<=m;i++)
	{
		cin>>b[i];
		s2.push_back(b[i]);
	}
	if(dfs(1))
	{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)
			cout<<op[i]<<' ';
		cout<<'\n';
	}
	else
	{
		puts("No");
	}
}

void init()
{
	s1.clear();
	s2.clear();
	s3.clear();
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	cin>>c>>T;
	if(c==3)
	{
		while(T--)
		{
			cin>>n>>m;
			for(int i=1;i<=n;i++)
				cin>>a[i];
			for(int i=1;i<=m;i++)
				cin>>b[i];
			int asdf=0;
			for(int i=1;i<=n;i++)
				asdf^=a[i];
			if(asdf!=b[1])
			{
				puts("No");
			}
			else
			{
				puts("Yes");
				for(int i=1;i<=n-m;i++)
					cout<<"1 ";
				puts("");
			}
		}
		exit(0);
	}
	while(T--)
	{
		init();
		solve();
	}
	return 0;
}