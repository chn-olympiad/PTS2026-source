#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5010;
const ll mod=998244353;
int c,T;
int n,sn[N],zn[N],fa[N],q[N],zq,s[N],g[N];
ll ans,p,z;
ll dp[N][2][N];
bool bA;
vector<int> e[N];
ll qpow(ll a,ll b){
	ll s=1;
	while(b){
		if(b&1) s=s*a%mod;
		b>>=1;
		a=a*a%mod;
	}
	return s;
}
void dfs(int x,int f){
	fa[x]=f;
	g[x]=1;
	for(auto y:e[x]){
		if(y==f) continue;
		sn[x]++;
		if(sn[x]>1) bA=1;
		dfs(y,x);
		g[x]+=g[y];
	}
	q[++zq]=x;
	if(g[x]==1) zn[x]=x;
}
void ask(int x){
	s[x]=1;
	int l=0;
	for(auto y:e[x]){
		if(y==fa[x]) continue;
		ask(y);
		l+=s[y];
		if(y!=zn[x]){
			z=(z+g[y])%mod;
		}
	}
	if(l){
		s[x]+=s[zn[x]];
		p=p*qpow(l,mod-2)*s[zn[x]]%mod;
	}
}
void find(int x){
	int a=q[x];
	if(x==zq){
		p=1;
		z=0;
		for(int i=1;i<=n;i++){
			if(!zn[i]) return ;
		}
		ask(1);
		ans=(ans+z*p%mod)%mod;
		return ;
	}
	if(!zn[fa[a]]){
		zn[fa[a]]=a;
		find(x+1);
		zn[fa[a]]=0;
	}
	find(x+1);
}
void change(int x){
	int mn=0,mz=0;
	dp[x][1][0]=1;
	for(auto y:e[x]){
		if(y==fa[x]) continue;
		change(y);
		mz=g[y];
		for(int i=g[x];i>=0;i--){
			for(int j=0;j<=min(g[y],i);j++){
				if(dp[y][0][j]!=0) mz=min(mz,j);
				dp[x][1][i]=dp[x][1][i-j]*dp[y][0][j]%mod;
			}
		}
		mn+=mz;
	}
	if(g[x]==1) dp[x][0][1]=1;
	for(auto y:e[x]){
		if(y==fa[x]) continue;
		p=0;
		for(int i=mn;i<=g[x];i++){
			for(int j=1;j<=min(i,g[y]);j++){
				z=dp[x][1][i]*dp[y][0][j]%mod*j%mod*qpow(i,mod-2)%mod;
				dp[x][0][j+1]=(dp[x][0][j+1]+z)%mod;
				if(dp[y][0][j]) p=(p+(1-z+mod)%mod)%mod;
			}
		}
		ans=(ans+p*g[y]%mod)%mod;
	}
}
void Cle(){
	for(int i=1;i<=n;i++){
		e[i].clear();
		sn[i]=zn[i]=fa[i]=s[i]=g[i]=0;
		for(int j=1;j<=n;j++){
			dp[i][0][j]=dp[i][1][j]=0;
		}
	}
	zq=0;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n;
		bA=0;
		ans=0;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			e[x].push_back(y);
			e[y].push_back(x);
		}
		dfs(1,0);
		if(!bA){
			cout<<0<<"\n";
			Cle();
			continue;
		}
		if(n<=20) find(1);
		else{
			change(1);
		}
		cout<<ans<<"\n";
		Cle();
	}
	return 0;
}
