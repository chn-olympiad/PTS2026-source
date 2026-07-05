#include<bits/stdc++.h>
using namespace std;
deque<long long>q;
long long cid,t,n,m,a[1000005],ca[1000005],lst[1000005],b[1000005];
void solvebl()
{
//	cerr<<n-m<<"\n";
	for(int S=0;S<(1ll<<(n-m));S++)
	{
//		cerr<<S<<"\n";
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		for(int j=0;j<n-m;j++)
		{
			if((S>>j)&1)
			{
				long long u=q.back();q.pop_back();
				long long v=q.back();q.pop_back();
				q.push_front(u^v);
			}
			else
			{
				long long u=q.front();q.pop_front();
				long long v=q.front();q.pop_front();
				q.push_back(u^v);
			}
//			cerr<<"OP\n";
//			for(int i=1;i<=tot;i++) cerr<<ca[i]<<" ";
//			cerr<<"\n";
		}
		bool flag=1;
		for(int i=m;i>=1;i--)
		{
			if(q.empty())
			{
				flag=0;
				break;
			}
			long long now=q.back();
			if(now!=b[i]) flag=0;
			q.pop_back();
		}
		if(flag)
		{
			cout<<"Yes\n";
			for(int j=0;j<n-m;j++)
			{
				if((S>>j)&1) cout<<2<<" ";
				else cout<<1<<" ";
			}
			cout<<"\n";
			return;
		}
	}
	cout<<"No\n";
}
void solve1()
{
	long long sa=0,sb=0;
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i],sa^=a[i];
	for(int i=1;i<=m;i++) cin>>b[i],sb^=b[i];
	if(sa!=sb)
	{
		cout<<"No\n";
		return;
	}
	if(m==1)
	{
		cout<<"Yes\n";
		for(int i=1;i<=n-1;i++)
		{
			cout<<1<<" ";
		}
		cout<<"\n";
		return;
	}
	if(cid==1||cid==2)
	{
		solvebl();
		return;
	}
}
int main()
{
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>cid>>t;
	while(t--) solve1();
	return 0;
}
/*
1 1
5 3
2 3 4 5 6
6 1 1
*/

