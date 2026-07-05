#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll cases,q;
void solve()
{
	ll n,m;
	ll a[255],b[255];
	ll w=0,v=0;
	cin>>n>>m;
	for(ll i=1;i<=n;i++)cin>>a[i],w=w^a[i];
	for(ll i=1;i<=m;i++)cin>>b[i],v=v^b[i];
	if(w==v)
	{
		cout<<"Yes\n";
		for(ll i=1;i<=n-m;i++)cout<<"1 ";
		cout<<'\n';
	}
	else cout<<"No\n"; 
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>cases>>q;
	while(q--)solve();
	
	return 0;
}
