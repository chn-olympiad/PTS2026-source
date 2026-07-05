#include<bits/stdc++.h>
using namespace std;
#define fi first;
#define se second
#define pb push_back
#define eb emplace_back
#define lowbit(x) (x&-(x))
#define popcount(x) __builtin_popcount(x)
#define clr(a,n) memset(a,0,(n)<<2)
#define cpy(a,b,n) memcpy(a,b,(n)<<2)
typedef long long ll;
constexpr int N=255;
int a[N],b[N],n,m;
namespace sub1{
	deque<int>d;
	void solve()
	{
		int k=n-m,u;
		for(int i=0;i<(1<<k);++i)
		{
			d.clear();
			for(int j=1;j<=n;++j)
				d.push_back(a[j]);
			for(int j=0;j<k;++j)
				if(i>>j&1)
					u=d.back(),d.pop_back(),d.push_front(u^d.back()),d.pop_back();
				else
					u=d.front(),d.pop_front(),d.push_back(u^d.front()),d.pop_front();
			if(equal(d.begin(),d.end(),b+1))
			{
				cout<<"Yes\n";
				for(int j=0;j<k;++j)
					cout<<(i>>j&1)+1<<' ';
				cout<<'\n';
				return;
			}
		}
		cout<<"No\n";
	}
}
namespace sub2{
	int f[N][N][N][2],s[N];
	void init()
	{
		int n=250;
		f[1][1][0][0]=1;
		for(int s=3;s<=n;++s)
			for(int i=1;i<=s;++i)
				for(int j=1;i+j<=s;++j)
				{
					int k=s-i-j;
					if(i>1)
					{
						if(i==2)
							f[i][j][k][0]|=f[j][k+1][0][1],f[i][j][k][1]|=f[j][k+1][0][0];
						else
							f[i][j][k][0]|=f[i-2][j][k+1][0],f[i][j][k][1]|=f[i-2][j][k+1][1];
					}
					if(k==0&&j>=2)
						f[i][j][k][0]|=f[1][i][j-2][1],f[i][j][k][1]|=f[1][i][j-2][0];
					if(k>=2)
						f[i][j][k][0]|=f[i+1][j][k-2][0],f[i][j][k][1]|=f[i+1][j][k-2][1];
				}
	}
	void output(const int i,const int j,const int k,const int t)
	{
		if(i+j+k==2)
			return;
		if(i>1)
		{
			if(i==2&&f[j][k+1][0][!t])
				return cout<<"1 ",output(j,k+1,0,!t);
			if(i>2&&f[i-2][j][k+1][t])
				return cout<<"1 ",output(i-2,j,k+1,t);
		}
		if(k==0&&j>=2&&f[1][i][j-2][!t])
			return cout<<"2 ",output(1,i,j-2,!t);
		if(k>=2&&f[i+1][j][k-2][t])
			return cout<<"2 ",output(i+1,j,k-2,t);
	}
	void solve()
	{
		for(int i=1;i<=n;++i)
			s[i]=s[i-1]^a[i];
		for(int i=1;i<n;++i)
			for(int j=0;i+j<n;++j)
				if((s[i]^s[n]^s[n-j])==b[1]&&f[i][n-i-j][j][0])
				{
					cout<<"Yes\n";
					output(i,n-i-j,j,0);
					cout<<'\n';
					return;
				}
				else if((s[i]^s[n]^s[n-j])==b[2]&&f[i][n-i-j][j][1])
				{
					cout<<"Yes\n";
					output(i,n-i-j,j,1);
					cout<<'\n';
					return;
				}
		cout<<"No\n";
	}
}
namespace sub3{
	int s[N],d[N];
	bool f[N][N];
	int fr[N][N];
	void output(const int n,const int m)
	{
		if(fr[n][m]==1||!m)
			return void();
		int u=fr[n][m];
		while(u>4)
			cout<<"2 2 1 ",u-=3;
		cout<<"2 2 ";
		output(n-fr[n][m],m-1);
		cout<<"1 ";
	}
	void solve()
	{
		for(int i=3;i<=n;++i)
			a[i-2]=a[i];
		a[n-1]=1,--n;
		for(int i=1;i<=n;++i)
			s[i]=s[i-1]^a[i];
		for(int i=3;i<=m;++i)
			b[i-2]=b[i];
		b[m-1]=1,--m;
		memset(f,0,sizeof f),f[0][0]=1;
		for(int i=1;i<=n;++i)
		{
			for(int j=1;j<=m&&j<=i;++j)
			{
				for(int k=1;k<=i;k+=3)
					if((s[i]^s[i-k])==b[j])
					{
						if(k==1&&(i==j||(i==n&&j==m))&&f[i-k][j-1])
							f[i][j]|=f[i-k][j-1],fr[i][j]=k;
						if(k>1&&f[i-k][j-1])
							f[i][j]|=f[i-k][j-1],fr[i][j]=k;
					}
			}
		}
		if(f[n][m])
		{
			cout<<"Yes\n";
			//for(int i=1;i<=n-m;++i)
			//	cout<<"1 ";
			//cout<<'\n';
			if(fr[n][m]>1)
			{
				int u=fr[n][m]-2;
				cout<<"2 1 ";
				while(u>3)
					cout<<"2 2 1 ",u-=3;
				cout<<"2 ";
				output(n-fr[n][m],m-1);
			}
			else
				output(n-1,m-1);
			cout<<'\n';
		}
		else
			cout<<"No\n";
	}
}
void solve()
{
	cin>>n>>m;
	for(int i=1;i<=n;++i)
		cin>>a[i];
	for(int i=1;i<=m;++i)
		cin>>b[i];
	if(n==m)
	{
		if(equal(a+1,a+1+n,b+1))
			cout<<"Yes\n\n";
		else
			cout<<"No\n";
		return;
	}
	if(m==1)
	{
		int u=0;
		for(int i=1;i<=n;++i)
			u^=a[i];
		if(u==b[1])
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-1;++i)
				cout<<"1 ";
			cout<<'\n';
		}
		else
			cout<<"No\n";
		return;
	}
	if(n<=16)
		return sub1::solve();
	if(m==2)
		return sub2::solve();
	sub3::solve();
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	sub2::init();
	int c,T;
	cin>>c>>T;
	while(T--)
		solve();
	return 0;
} 
