#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MAXN=1e6+5;
const ll MOD=1e9+7;
const ll inf=LONG_LONG_MAX;
ll a[MAXN],b[MAXN];
void solve()
{
	ll n,m;
	cin>>n>>m;
	ll t=n-m;
	for(int i=1;i<=n;i++)
	{
		cin>>a[i];
	}
	for(int i=1;i<=m;i++)
	{
		cin>>b[i];
	}
	while(n>m)
	{
		a[n-1]=a[n]^a[n-1];
		n--;
	}
	for(int i=1;i<=m;i++)
	{
		if(a[i]!=b[i])
		{
			cout<<"No\n";
		}
	}
	cout<<"Yes\n";
	while(t--)cout<<"2 ";
	cout<<"\n";
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	ll T;
	cin>>T;
	cin>>T;
	while(T--)solve();
	return 0;
}
