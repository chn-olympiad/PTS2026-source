#include <bits/stdc++.h>
#define pb push_back
#define fr first
#define sc second
typedef long long ll;
typedef unsigned long long ull;
typedef double db;
typedef long double ldb;
using namespace std;

const int N=200005;
int testid,T,n,m;
int a[N],b[N];

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin>>testid>>T;
	while(T--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int j=1;j<=m;j++) cin>>b[j];
		
		if(m==1)
		{
			int sum=0;
			for(int i=1;i<=n;i++) sum^=a[i];
			if(sum!=b[1]) cout<<"No"<<'\n';
			else 
			{
				cout<<"Yes"<<'\n';
				for(int i=1;i<=n-m;i++) cout<<1<<' ';
				cout<<'\n';
			}
		}
	}
	return 0;
}

