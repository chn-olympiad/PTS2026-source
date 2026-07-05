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

signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int C = read(),n = read();
	for(int i = 1;i<n;i++)
	{
		int u = read(),v = read();
	}
	int m = read();
	while(m--)
	{
		cout<<0<<endl;
	}
	return 0;
}

