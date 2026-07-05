#include<bits/stdc++.h>
using namespace std;
const int N=310;
#define int long long
int a[N],b[N],csd;
void solve()
{
	int n,m;cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
//	int sum1=0,sum2=0;
//	for(int i=1;i<=n;i++)sum1^=a[i];
//	for(int i=1;i<=n;i++)sum2^=b[i];
//	if(sum1!=sum2)
//	{
//		cout<<"No"<<'\n';
//		return ;
//	}
	for(int k=0;k<(1<<(n-m));k++)
	{
		deque<int>q;
		for(int i=1;i<=n;i++)q.push_back(a[i]);
		for(int i=0;i<(n-m);i++)
		{
			if(k&(1ll<<i))
			{
				int x=q.front();q.pop_front();
				int y=q.front();q.pop_front();
				q.push_back(x^y);
			}
			else
			{
				int x=q.back();q.pop_back();
				int y=q.back();q.pop_back();
				q.push_front(x^y);
			}
		}
		bool bk=1;
		for(int i=0;i<m;i++)if(q[i]!=b[i+1]){bk=0;break;}
		if(bk)
		{
			cout<<"Yes"<<'\n';
			for(int i=0;i<n-m;i++)cout<<((k&(1ll<<i))?1:2)<<' ';
			cout<<'\n';
			return;
		}
	}
	cout<<"No"<<'\n';
}
void solve1()
{
	int n,m;cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	int sum1=0,sum2=0;
	for(int i=1;i<=n;i++)sum1^=a[i];
	for(int i=1;i<=m;i++)sum2^=b[i];
	if(sum1!=sum2)
	{
		cout<<"No"<<'\n';
		return ;
	}
	else
	{
		cout<<"Yes"<<'\n';
		for(int i=1;i<n;i++)cout<<1<<' ';
		cout<<'\n';
	}
}
int s1[N],s2[N];
void solve2()
{
	int n,m;cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	for(int i=1;i<=n;i++)s1[i]=s1[i-1]^a[i];
	for(int i=n;i>=1;i--)s2[i]=s2[i+1]^a[i];
	if(s1[n]!=(b[1]^b[2]))
	{
		cout<<"No"<<'\n';
		return ;
	}
	for(int i=1;i<=n;i++)for(int j=i+2;i<=n;j++)
	{
		if(i==1&&j==n)continue;
		if((s1[i]^s2[j])==b[1])
		{
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;i++)cout<<1<<' ';cout<<'\n';
			return;
		}
	}
	cout<<"No"<<'\n';
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
//	freopen("night3.in","r",stdin);
	cin>>csd;
	int t;cin>>t;
	while(t--)
	{
		if(csd==1||csd==2)solve();
		else if(csd==3)solve1();
//		else if(4<=csd&&csd<=6)solve2();
		else solve();
	}
	return 0;
}
