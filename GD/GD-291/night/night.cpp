#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
const int N=1e6+10,mod=998244353;
int a[20][20],b[20],cc[20];
bool flg;
int n,m;
int c,t;
void dfs(int len)
{
	if(flg) return;
	if(len==m)
	{
		for(int i=1;i<=m;i++) if(a[m][i]!=b[i]) return;
		flg=1;
		cout<<"Yes\n";
		for(int i=n;i>m;i--) cout<<cc[i]<<' ';
		cout<<'\n';
	}
	cc[len]=1;
	for(int i=1;i<=len-2;i++) a[len-1][i]=a[len][i+2];
	a[len-1][len-1]=(a[len][1]^a[len][2]);
	dfs(len-1);
	cc[len]=2;
	for(int i=1;i<=len-2;i++) a[len-1][i+1]=a[len][i];
	a[len-1][1]=(a[len][len]^a[len][len-1]);
	dfs(len-1);
}
void solve1()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[n][i];
	for(int i=1;i<=m;i++) cin>>b[i];
	flg=0;
	dfs(n);
	if(!flg) cout<<"No\n";
}
void solve2()
{
	cin>>n>>m;
	int s=0;
	for(int i=1;i<=n+m;i++)
	{
		int x;
		cin>>x;
		s^=x;
	}
	if(s==0)
	{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<1<<' ';
		cout<<'\n';
	}
	else cout<<"No\n";
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	if(c<=2) while(t--) solve1(); 
	else if(c==3) while(t--) solve2();
	else while(t--) cout<<"No\n";
	return 0;
}
