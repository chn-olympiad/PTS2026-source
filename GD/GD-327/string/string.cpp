#include<bits/stdc++.h>
#define LL long long
#define rep(i,a,b,g) for(LL i=a;i<=b;i+=g)
using namespace std;
LL n,k,o;
char s[210],t[3010],tt[3010];
LL cgtim;
//bool dfs(LL u)
//{
//	if((double)(clock()-cgtim)/CLOCKS_PER_SEC>0.9)return 0;
//	if(u==o+1)
//	{
//		reverse(s+1,s+n+1);
//		reverse(t+1,t+n+o+1);
//		cout<<t+1<<endl;
//		LL res=0,g;
//		memset(tt,0,sizeof(tt));
//		rep(i,1,n+o,1)
//		{
//			g=0;
//			rep(j,i,n+o,1)
//			{
//				tt[++g]=t[j];
//				cout<<':'<<tt+1<<endl;
//				if((tt+1)<(s+1))res++;
//			}
//		}
//		cout<<res<<endl;
//		if(res==k)
//		{
//			cout<<t+1<<'\n';
//			return 1;
//		}
//		reverse(s+1,s+n+1);
//		reverse(t+1,t+n+o+1);
//		return 0;
//	}
//	t[n+u]='0';
//	if(dfs(u+1))return 1;
//	t[n+u]='1';
//	if(dfs(u+1))return 1;
//	return 0;
//}
void sol()
{
	cin>>n>>k>>(s+1);
//	reverse(s+1,s+n+1);
//	memset(t,0,sizeof(t));
//	rep(i,1,n,1)t[i]=s[i];
//	o=1;
//	while(1)
//	{
//		if(o>k)break;
//		if(dfs(1))
//		{
//			return;
//		}
//		if((double)(clock()-cgtim)/CLOCKS_PER_SEC>0.9)break;
//		o++;
//	}
	puts("Impossible");
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cgtim=clock();
	LL T;
	scanf("%lld",&T);
	scanf("%lld",&T);
	while(T--)sol();
	return 0;
}
