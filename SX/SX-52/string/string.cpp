#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll d[35],f[2005];
struct s
{
	ll v,w;
}g[55];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ll c,t;
	cin>>c>>t;
	while(t--)
	{
		memset(d,0,sizeof(d));
		ll n,k;
		cin>>n>>k;
		string a;
		cin>>a;
		if(a=="0")
		{
			cout<<"Impossible\n";
			continue;
		}
		ll q=(n+1)*n/2-1;
		if(k<q)
		{
			cout<<"Impossible\n";
			continue;
		}
		if(k==q)
		{
			cout<<a<<"\n";
			continue;
		}
  		k-=q;
  		ll k2=k/(n-1);
  		k%=(n-1);
  		cout<<a;
  		for(int i=1;i<=k2;i++) cout<<"0";
  		q++;
  		for(int i=n-1;i>=1;i--)
  		{
			q=q-i-1;
			if(k>=q)
			{
				d[i]=k/q;
				k%=q;
			}
		}
		for(int i=n-1;i>=1;i--)
		{
			if(d[i]!=0)
			{
				for(int j=1;j<=d[i];j++)
				{
					cout<<"1";
					for(int l=1;l<=i;l++) cout<<"0";
				}
			}
		}
		cout<<"\n";
	}
	return 0;
}