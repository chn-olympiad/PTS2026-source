#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=6e3+20,mod=998244353;
int c,t;
int n,u,v;
int power(int a,int b){
	int res=1;
	while(b){
		if(b&1){
			res=1ll*res*a%mod;
		}
		a=1ll*a*a%mod;
		b>>=1;
	}
	return res;
}
struct edge{
	int nxt,to,w1,w2;
}z[N];
int cnt;
int h[N];
void add(int a,int b){
	z[++cnt].to=b;
	z[cnt].nxt=h[a];
	h[a]=cnt;
}
int len[N];
int son[N];
int dp[N][N];
int siz[N];
void dfs(int x,int f){
	len[x]=1,siz[x]=siz[f]+1;
	int s=0,mx=0;
	for(int i=h[x];i;i=z[i].nxt){
		int y=z[i].to;
		if(y==f) continue;
		dfs(y,x);
		s+=len[y];
		mx=max(mx,len[y]);
		if(mx==len[y]) son[x]=y;
	}
	len[x]=mx+1;
	for(int i=h[x];i;i=z[i].nxt){
		int y=z[i].to;
		if(y==f) continue;
	///	cout<<"x y "<<x<<" "<<y<<" "<<len[x]<<" "<<len[y]<<" "<<s<<"\n";
		z[i].w1=1ll*(s-len[y])*power(s,mod-2)%mod; //Çá±ß 
		z[i].w2=1ll*len[y]*power(s,mod-2)%mod; //ÖØ±ß 
	}
}
int ans;
void Dfs(int x,int f){
//	if(len[x]==1){
//		dp[x][1]=-1,dp[x][0]=-1;
//		return ;
//	}
//	for(int i=h[x];i;i=z[i].nxt){
//		int y=z[i].to;
//		if(y==f) continue;
//		Dfs(y,x);
//		if(dp[y][1]==-1&&dp[y][0]==-1) dp[y][1]=z[i].w1,dp[y][0]=z[i].w2;
//		for(int j=0;j<=len[y]+1;j++){
//			if(j) dp[x][j]=(dp[x][j]+(1ll*dp[y][j-1]*z[i].w1%mod+1ll*dp[y][j]*z[i].w2%mod)%mod)%mod;
//			else dp[x][j]=1ll*dp[y][j]*z[i].w2%mod; 
//		}
//	}
	if(x==1) dp[x][0]=1;
	for(int i=h[x];i;i=z[i].nxt){
		int y=z[i].to;
		if(y==f) continue;
		for(int j=0;j<=siz[y];j++){
			dp[y][j]=1ll*dp[x][j]*z[i].w2%mod;
			if(j) dp[y][j]=(dp[y][j]+1ll*dp[x][j-1]*z[i].w1%mod)%mod;
			ans=(ans+1ll*dp[y][j]*j%mod)%mod;
		}	
		Dfs(y,x);
	}
	
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
///	cout<<(1ll*57*power(10,mod-2))%mod;
	while(t--){
		scanf("%d",&n);
		bool flag=0;
		for(int i=1;i<n;i++) {
			scanf("%d%d",&u,&v);
			if(u!=i||v!=i+1) flag=1;
			add(u,v),add(v,u);
		}
		if(!flag) {
			printf("0\n");
		}
		else{
			siz[0]=-1;
			dfs(1,0);
			Dfs(1,0);
			printf("%lld\n",ans);
		}
	} 
} 
