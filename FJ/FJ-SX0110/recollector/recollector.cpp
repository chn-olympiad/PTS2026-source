#include<bits/stdc++.h>
#define int long long
#define qwq ios::sync_with_stdio(0),cin.tie(0),cout.tie(0)
#define pii pair<int,int>
using namespace std;
const int N=5e3+10,mod=998244353;
int T,c,num[N],n,d[N],p[N],e[N][N],dep[N];
vector<int> a[N];
int qp(int x,int y){
	int ans=1;
	while(y){
		if(y&1)ans=ans*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return ans;
}
void dfs(int x,int fa){
	dep[x]=dep[fa]+1;
	if(a[x].size()==1&&x!=1){
		d[x]=1;
		return;
	}
	int sum=0;
	for(int i:a[x]){
		if(i==fa)continue;
		dfs(i,x);
		(sum+=d[i])%=mod;
	}
	int M=qp(sum,mod-2);
	for(int i:a[x]){
		if(i==fa)continue;
		p[i]=(1-d[i]*M%mod+mod)%mod;
		(d[x]+=d[i]*M*(d[i]+1)%mod)%=mod;
	}
}
int ans=0;
void print(int x){
	for(int i=1;i<=1000;i++){
		if(x*i%mod<=1000){
			cout<<x*i%mod<<"/"<<i<<'\n';
			return;
		}
	}
}
void dfs2(int x,int fa){
	if(x!=1){
		for(int i=0;i<=dep[x];i++)e[x][i]=e[fa][i]*(1-p[x]+mod)%mod;
		for(int i=dep[x];i>=1;i--)(e[x][i]+=e[fa][i-1]*p[x]%mod)%=mod;
	}
	else e[x][0]=1;
	int aas=0;
	for(int i=1;i<=dep[x];i++){
		(aas+=i*e[x][i]%mod)%=mod;
	}
//	cout<<x<<":";
	//print(aas);
	//cout<<"-";
	(ans+=aas)%=mod;
	for(int i:a[x]){
		if(i==fa)continue;
		dfs2(i,x);
	}
}
signed main(){
	qwq;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n;
		ans=0;
		for(int i=1;i<=n;i++)a[i].clear(),d[i]=0;
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)e[i][j]=0;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			a[u].push_back(v);
			a[v].push_back(u);
		}
		if(n==1){
			cout<<"0\n";
			continue;
		}
		dfs(1,0);
		for(int i=1;i<=n;i++){
			//cout<<i<<':';			
			//print(p[i]);
		}
		dfs2(1,0);
		
		//print(ans);
		cout<<ans<<"\n";
	}
//	print(549034400);
	return 0;
}
