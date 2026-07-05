#include<bits/stdc++.h>
#define int long long 
using namespace std;

const int Mod = 998244353;

int ksm(int a,int b)
{
	int ans = 1 , s = a;
	while(b)
	{
		if(b&1)
			ans = (ans*s)%Mod;
		s = (s*s)%Mod;
		b>>=1;
	}
	return ans;
}

int c,T,n;
vector<int>ma[5100];

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	cin>>c>>T;
	
	while(T--)
	{
		cin>>n;
		
		int flagA = 1;
		for(int i=1,u,v;i<n;i++)
		{
			cin>>u>>v;
			ma[u].push_back(v);
			ma[v].push_back(u);
			if(abs(u-v) != 1)
				flagA = 0;
		}
		if(flagA)
		{
			cout<<"0\n";
			continue; 
		}
	}
	
	return 0;
} 
