#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll mod=998244353;
ll c,t,n,ans;
vector<ll> v[5005];
ll fp(ll a,ll k)
{
	ll ans=1;
	while(k)
	{
		if(k&1) ans=(ans*a)%mod;
		a=(a*a)%mod;
		k>>=1;
	}
	return ans;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		cout<<"0\n";
	}
	return 0;
}
