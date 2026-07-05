#include<bits/stdc++.h>
#define int long long
#define inf 0x3f3f3f3f3f3f3f3f
#define N 255
using namespace std;
int read()
{
	int x=0,fl=1;
	char c=getchar();
	while(c!='-'&&(c<'0'||c>'9'))c=getchar();
	if(c=='-'){fl=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*fl;
}
int A[N],B[N],n,m;
struct Solvea{
	void solve()
	{
		n=read();m=read();
		for(int i=1;i<=n;i++)A[i]=read();
		for(int i=1;i<=m;i++)B[i]=read();
		if(m==1)
		{
			for(int i=1;i<=n;i++)B[i]^=A[i];
			if(B[1]==0)
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)
					cout<<1<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
			return ;
		}
		for(int x=0;x<(1<<(n-m));x++)
		{
			deque<int>dq;
			int len=n;
			for(int i=1;i<=n;i++)
				dq.push_back(A[i]);
			for(int i=0;i<n-m;i++)
			{
				if((x>>i)&1)
				{
					dq.push_front(dq[len-1]^dq[len-2]);
					dq.pop_back();
					dq.pop_back();
				}
				else
				{
					dq.push_back(dq[0]^dq[1]);
					dq.pop_front();
					dq.pop_front();
				}
				len--;
			}
			int fl=1;
			for(int i=1;i<=m;i++)
				fl&=(dq[i-1]==B[i]);
			if(fl)
			{
				cout<<"Yes\n";
				for(int i=0;i<n-m;i++)
					cout<<((x>>i)&1)+1<<' ';
				cout<<'\n';
				return ;
			}
		}
		cout<<"No\n";
		return ;
	}
}Sa;
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=read(),T=read();
	while(T--)
	{
		if(c<=2)
		{
			Sa.solve();
			continue;
		}
		else if(c==3)
		{
			n=read();m=read();
			for(int i=1;i<=n;i++)A[i]=read();
			for(int i=1;i<=m;i++)B[i]=read();
			for(int i=1;i<=n;i++)B[i]^=A[i];
			if(B[1]==0)
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)
					cout<<1<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
		else
		{
			n=read();m=read();
			int Sum=0;
			for(int i=1;i<=n;i++)A[i]=read();
			for(int i=1;i<=m;i++)B[i]=read();
			for(int i=1;i<=n;i++)Sum^=A[i];
			for(int i=1;i<=m;i++)Sum^=B[i];
			if(Sum==0)
				cout<<"Yes\n";
			else
				cout<<"No\n";
		}
	}
	return 0;
}
