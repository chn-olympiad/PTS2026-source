#include<bits/stdc++.h>
using namespace std;
int a[333],b[333],n,m;
void solve(int c)
{
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(m==1)
	{
		int sum=0;
		for(int i=1;i<=n;i++) sum^=a[i];
		if(sum!=b[1])
		{
			cout<<"No\n";
			return;
		}
		cout<<"Yes\n";
		for(int i=1;i<n;i++) cout<<"1 ";
		cout<<"\n";
		return;
	}
	cout<<"No\n";
}
signed main()
{
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;cin>>c>>T;while(T--)solve(c);
	return 0;
}
