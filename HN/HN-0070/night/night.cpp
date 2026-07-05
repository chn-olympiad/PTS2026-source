#include<bits/stdc++.h>
using namespace std;
#define REP(i,j,k) for(long long i=(j);i<=(k);i++)
#define pb push_back
using pr=pair<long long,long long>;
constexpr long long N=1e5,M=1e5,V=1e18;
long long n,m,a[N+5],b[N+5];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int t_id;int T;
	cin>>t_id>>T;
	if(t_id==3)
	{
		while(T--)
		{
			cin>>n>>m;
			REP(i,1,n) cin>>a[i];
			REP(i,1,m) cin>>b[i];
			unsigned long long x=0;
			REP(i,1,n) x^=a[i];
			if(x==b[1])
			{
				cout<<"YES\n";
				REP(i,1,n-1) cout<<"1"<<(i==n-1?"":" ");
				cout<<"\n";
			}
			else cout<<"NO\n";
		}
	}
	
	return 0;
}