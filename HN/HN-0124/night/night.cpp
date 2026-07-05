#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,m,a[100005],b[100005],us[100005],t[100005],tag=0,l=0,r=0;
void dfs(int v)
	{
	if(tag)return;
	if(v==n-m+1)
		{
		int l=n+1,r=2*n;
		for(int i=1;i<=n;i++)t[i+n]=a[i];
		for(int i=1;i<=n-m;i++)
			{
			if(us[i]==1)
				{
				t[++r]=t[l]^t[l+1];l+=2;	
				}
			else
				{
				t[--l]=t[r]^t[r-1];r-=2;	
				}
			}
		for(int i=1;i<=m;i++)
			{
			if(t[i+l-1]!=b[i])return;
			}
		tag=1;return;
		}
	us[v]=1;dfs(v+1);
	if(tag)return;
	us[v]=2;dfs(v+1);
	}
void solve()
	{
	cin>>n>>m;tag=0;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int j=1;j<=m;j++)cin>>b[j];
	int xa=0,xb=0;
	for(int i=1;i<=n;i++)xa^=a[i];
	for(int i=1;i<=m;i++)xb^=b[i];
	if(xa!=xb){cout<<"NO\n";return;}
	if(m==1||n>16)
		{
		cout<<"YES\n";
		for(int i=1;i<=n-m;i++)cout<<"1 ";
		cout<<'\n';return;	
		}
	dfs(1);
	if(!tag){cout<<"NO\n";return;}
	cout<<"YES\n";
	for(int i=1;i<=n-m;i++)cout<<us[i]<<' ';
	cout<<'\n';
	}
int c,T;
signed main()
	{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--)solve();
	return 0;
	}
/*
luogu:1058570.
体验服选手，但同时也是撑不到第二年省选的低手。
初中三年时光如细水缓流，却在我的不经意间，连着我的OI，我的florr和npy一起悄然离去了。
纵使我AC了recall，恐怕也没有挽回的余地了吧。
florr:qaswed12,lv125+3s    zorr:忘了    generals:tzq114514,0+0.0+0.0+0.0+0.0(，，，可是我觉得0.0很可爱啊)
可见我搞颓仍然是个低手。算了反正说拜拜了。

rush暴力+1。  
 
8+15+12=35，果然是个低手。（磊哥音）
CCF NOI系列活动是非常公平的，所以它会出一场没有签到的省选。

怎么变成100+15+12=127了，你到底是谁？
*/
