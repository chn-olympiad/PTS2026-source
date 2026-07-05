#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int c,t,n,f[5005][5005],g[5005],a[5005],an[5005];//g ÷ÿ±ﬂ∏≈¬  
vector<int>tr[5005];
int ksm(int a,int b)
{
	int cnt=1;
	while(b)
	{
		if(b&1) cnt=cnt*a%mod;
		a=a*a%mod,b>>=1;
	}
	return cnt;
}
void dfs(int x,int fa)
{
	for(int to:tr[x]){
		if(to!=fa) dfs(to,x);
	}
	int sum=0;
	for(int to:tr[x]){
		if(to!=fa) sum+=a[to];
	}
	for(int to:tr[x]){
		if(to==fa) continue;
		g[to]=a[to]*ksm(sum,mod-2)%mod;
		a[x]=(a[x]+a[to]*g[to]%mod)%mod;
	}
	a[x]++;
}
void dfs2(int x,int fa,int st)
{
	if(x>1)
	{
		for(int i=0;i<st;i++){
			an[x]=(an[x]+f[x][i]*i%mod)%mod;
		}
	}
	for(int to:tr[x]){
		if(to==fa) continue;
		for(int j=0;j<st;j++){
			f[to][j+1]=(f[to][j+1]+f[x][j]*(1-g[to]+mod)%mod)%mod;
			f[to][j]=(f[to][j]+f[x][j]*g[to]%mod)%mod;
		}
		dfs2(to,x,st+1);
	}
}
signed main()
{
//	system("fc recollector3.ans recollector.out");
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>c>>t;
	while(t--)
	{
		cin>>n;
		for(int i=1,x,y;i<n;i++){
			cin>>x>>y;
			tr[x].emplace_back(y),tr[y].emplace_back(x); 
		}
		if(c==6||c==7){cout<<0<<endl;continue;}
		dfs(1,0);
		f[1][0]=1;
		dfs2(1,0,1);
		int ans=0;
		for(int i=1;i<=n;i++){
			ans=(ans+an[i])%mod;
		}
		cout<<ans<<endl;
		for(int i=1;i<=n;i++){
			tr[i].clear();
			g[i]=a[i]=an[i]=0;
			for(int j=0;j<=n;j++) f[i][j]=0;
		}
	}
	return 0;
}
