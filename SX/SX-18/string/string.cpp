#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10;
long long c,t,n,k,r,o[N],u[N],l[N],q;
char a;
int dfs(int dp,long long all,long long bg)
{
	if(all>k)
		return 0;
	if(all==k)
	{
		for(int j=1;j<=u[1];j++)
				printf("0");
		for(int i=2;i<dp;i++)
		{
			printf("1");
			for(int j=1;j<=u[i];j++)
				printf("0");
		}
		printf("\n");
		return 1;
	}
	for(int i=bg;i>=1;i--)
	{
		u[dp]=i;
		if(dfs(dp+1,all+o[i],i))
			return 1;
	}
	return 0;
}
void solve(){
	scanf("%lld%lld",&n,&k);
	for(a=0;a!='0' && a!='1';a=getchar());
	for(;a=='0' || a=='1';a=getchar());
	if((n-1)*n/2>k)
	{
		printf("Impossible\n");
		return;
	}
	if((n-1)*n/2==k)
	{
		for(int i=1;i<=n;i++)
			printf("0");
		printf("\n");
		return;
	}
	for(int i=1;i<n;i++)
		o[i]=o[i-1]+i;
	for(q=n;o[q-1]+n-1<=k;q++)
	{
		o[q]=o[q-1]+n-1;
		if(o[q-1]+n-1==k)
		{
			for(int j=1;j<=q;j++)
				printf("0");
			printf("\n");
			return;
		}
	}
	dfs(1,0,q-1);
}
float f;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);

	scanf("%lld%lld",&c,&t);
	for(int i=1;i<=t;i++)
		solve();

	return 0;
}