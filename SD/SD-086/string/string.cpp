#include<iostream>
#include<cstdio>
using namespace std;
const int MAXN = 1e3+8;

int c0,t,n,m,a[MAXN],b[MAXN],pf[MAXN],q,ans[MAXN],dp[4][MAXN];
bool flag2;
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c0>>t;
	while(t--)
	{
		cin>>n>>m,q = 0;
		for(int i = 1;i <= n;i++)cin>>a[i],pf[i] = pf[i-1]^a[i];
		for(int i = 1;i <= m;i++)cin>>b[i],q ^= b[i];
		if(q != pf[n]){
			cout<<"No\n";
			continue;
		}
		for(int i = 1;i <= )
	}
	return 0;
}
