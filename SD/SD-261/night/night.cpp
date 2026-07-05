#include <bits/stdc++.h>
using ll=long long;
using namespace std;
const int N=205,M=2005;

namespace Sub1 
{
	const int N=105;
	
	int n,m;
	int a[N],b[N];
	int tmp[N];
	
	void solve()
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		for(int msk=0;msk<(1<<(n-m));msk++)
		{
			int l=n+1,r=n*2;
			for(int i=l;i<=r;i++) tmp[i]=a[i-n];
			for(int i=0;i<(n-m);i++)
			{
				if(msk>>i&1) tmp[r+1]=tmp[l]^tmp[l+1],l+=2,r++;
				else tmp[l-1]=tmp[r]^tmp[r-1],l--,r-=2;
			}
			int cnt=1,flag=1;
//			cout<<msk<<" "<<r-l+1<<'\n';
			for(int i=l;i<=r;i++)
				flag&=(tmp[i]==b[cnt++]);
//				cout<<tmp[i]<<" ";cout<<'\n';
			if(flag)
			{
				cout<<"Yes\n";
				for(int i=0;i<(n-m);i++)
				{
					if(msk>>i&1) cout<<1<<" ";
					else cout<<2<<" ";
				}
				cout<<'\n';
				return ;
			}
		}
		cout<<"No\n";
	}
};

namespace Sub2 
{
	const int N=250;
	
	int n,m;
	int a[N],b[N];
	
	void solve()
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		int sum=0;
		for(int i=1;i<=n;i++) sum^=a[i];
		if(sum==b[1])
		{
			cout<<"Yes\n";
			for(int i=1;i<n;i++) cout<<1<<'\n';
		}
		else cout<<"No\n";
	}
};

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,_;cin>>c>>_;
	while(_--) 
	{
		if(c<=2) Sub1::solve();
		if(c==3) Sub2::solve();
	}
	return 0;
}
