#include<bits/stdc++.h>
using namespace std;
long long a[300],b[300],n,m,ans;
vector<long long>ans2;
void dfs(long long l,long long r)
{
	if(r-l+1==m)
	{
		long long tmp=1;
		for(long long i=l;i<=r;i++)
		{
			if(a[i]!=b[i-l+1])
			{
				tmp=0;
				break;
			}
		}
		if(tmp)
		{
			ans=1;
		}
		return;
	}
	ans2.push_back(1);
	long long tmp=a[r+1];
	a[r+1]=a[l]^a[l+1];
	dfs(l+2,r+1);
	if(ans)return;
	ans2.pop_back();
	a[r+1]=tmp;
	ans2.push_back(2);
	tmp=a[l-1];
	a[l-1]=a[r]^a[r-1];
	dfs(l-1,r-2);
	if(ans)return;
	ans2.pop_back();
	a[l-1]=tmp;
}
int main()
{
	ios::sync_with_stdio(false);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	long long c,t;
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		for(long long i=1;i<=n;i++)
		{
			cin>>a[i];
		}
		for(long long i=1;i<=m;i++)
		{
			cin>>b[i];
		}
		ans=0;
		ans2.clear();
		dfs(1,n);
		if(ans)
		{
			cout<<"Yes\n";
			for(auto i:ans2)
			{
				cout<<i<<' ';
			}
			cout<<"\n";
		}
		else
		{
			cout<<"No\n";
		}
	}
	return 0;
}
