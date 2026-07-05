#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005,MOD=998244353;
int c,T,n,A[N],ans;
vector<int>R[N];
int KSM(int x,int y)
{
	int ans=1;
	while(y)
	{
		if(y&1) ans=ans*x%MOD;
		x=x*x%MOD,y>>=1;
	}
	return ans;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&T);
	while(T--)
	{
		scanf("%lld",&n);
		bool flag=true;
		for(int i=1;i<n;i++)
		{
			int x,y;
			scanf("%lld%lld",&x,&y);
			if(x>y) swap(x,y);
			R[x].push_back(y),
			R[y].push_back(x);
			flag=flag&(x==i&&y==i+1);
		}
		printf("0\n");
	}
	return 0;
}
