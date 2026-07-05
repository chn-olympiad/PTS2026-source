#include<bits/stdc++.h>
using namespace std;
const int maxn=5005;
int C,T,n,m,l,r;
int ans[maxn],tot;
int a[maxn],b[maxn],tmp1,tmp2,tmp3;
bool check(){for(int i=l;i<=r;i++) if(a[i]!=b[i-l+1]) return 0; return 1;}
bool dfs(int now)
{
	if(now==n-m) {if(check()) return 1;else return 0;}
	
	
	tmp1=a[l],tmp2=a[l+1],tmp3=a[r+1];
	r++;a[r]=a[l]^a[l+1];l+=2;ans[++tot]=1;
	if(dfs(now+1)) return 1;
	l-=2,a[l]=tmp1,a[l+1]=tmp2,a[r]=tmp3,r--,tot--;
	
	
	tmp1=a[r],tmp2=a[r-1],tmp3=a[l-1];
	l--;a[l]=a[r]^a[r-1];r-=2;ans[++tot]=2;
	if(dfs(now+1)) return 1;
	r+=2,a[r]=tmp1,a[r-1]=tmp2,a[l]=tmp3,l++,tot--;
	return 0;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>C>>T;
	if(1<=C && C<=3)
	{
		while(T--)
		{
			memset(a,0,sizeof(a));
			cin>>n>>m;
			int sum1=0,sum2=0;
			for(int i=n+1;i<=2*n;i++) {cin>>a[i];sum1^=a[i];}
			for(int i=1;i<=m;i++) {cin>>b[i];sum2^=b[i];}
			if(sum1!=sum2){cout<<"No\n";continue;}
			l=n+1,r=2*n,tot=0,tmp1=tmp2=tmp3=0;
			if(dfs(0)) 
			{cout<<"Yes\n";for(int i=1;i<=tot;i++) cout<<ans[i]<<' ';cout<<'\n';continue;}
			else cout<<"No\n"; 
		}
	}
	return 0;
}
