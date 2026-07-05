#include<bits/stdc++.h>
#define int long long
#define MAXN 5005
#define mod 998244353
#define mk make_pair
#define pi pair<int,int>
using namespace std;
int c,T,n,inv[MAXN],f[MAXN],ans[MAXN],head[MAXN],cnt;
void init(){
	inv[0]=inv[1]=1;
	for(int i=2;i<=MAXN-5;i++){
		inv[i]=(mod-mod/i)*inv[mod%i]%mod;
		//if(i<=20)cout<<i<<' '<<inv[i]<<"\n";
	}
}
struct Edge{
	int value,next;
}edge[MAXN*2];
void addedge(int u,int v){
	edge[++cnt].value=v;
	edge[cnt].next=head[u];
	head[u]=cnt;
}
int g[MAXN][MAXN],siz[MAXN],gl,a[MAXN],tcnt,b[MAXN],h[MAXN],sum,maxn[MAXN];
void ff(int fa,int x){
	if(x==tcnt+1){
		gl=1;
		for(int i=1;i<=tcnt;i++){
			//cout<<"hhh"<<h[i]<<"\n";
			gl=gl*h[i]%mod;
		}
		for(int i=1;i<=tcnt;i++){
			f[a[i]]=(f[a[i]]+gl*b[i]%mod*inv[sum]%mod)%mod;
			//cout<<gl<<' '<<b[i]<<' '<<inv[sum]<<"add: "<<gl*b[i]%mod*inv[sum]%mod<<"\n";
			g[fa][b[i]+1]=(g[fa][b[i]+1]+gl*b[i]%mod*inv[sum]%mod)%mod;
			maxn[fa]=max(maxn[fa],b[i]+1);
		}
		return;
	}
	int t=a[x];
	//cout<<x<<' '<<t<<"xtxt\n";
	for(int i=1;i<=maxn[t];i++){
		if(g[t][i]==0)continue;
		sum+=i;
		b[x]=i;h[x]=g[t][i];
		//cout<<x<<' '<<b[x]<<"bxbx\n";
		ff(fa,x+1);
		sum-=i;
	}
}
void dfs(int x,int fa){
	maxn[x]=1;
	for(int i=head[x];i;i=edge[i].next){
		int y=edge[i].value;
		if(y!=fa){
			dfs(y,x);
		}
	}
	tcnt=0;
	for(int i=head[x];i;i=edge[i].next){
		int y=edge[i].value;
		if(y!=fa){
			a[++tcnt]=y;
		}
	}
	//cout<<x<<' '<<tcnt<<"!!!\n";
	siz[x]=tcnt;gl=1;sum=0;
	ff(x,1);
	if(!siz[x])g[x][1]=1;
	//cout<<"maxx"<<x<<' '<<maxn[x]<<"\n";
}
void fans(int x,int fa){
	for(int i=head[x];i;i=edge[i].next){
		int y=edge[i].value;
		if(y!=fa){
			ans[y]=(ans[x]+1+mod-f[y])%mod;
			fans(y,x);
		}
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&T);init();
	while(T--){
		scanf("%lld",&n);cnt=0;
		for(int i=1;i<=n;i++){
			head[i]=f[i]=ans[i]=siz[i]=maxn[i]=0;
			for(int j=1;j<=n;j++)g[i][j]=0;
		}
		
		for(int i=1;i<n;i++){
			int u,v;scanf("%lld%lld",&u,&v);
			addedge(u,v),addedge(v,u);
		}
		dfs(1,0);
		//for(int i=1;i<=n;i++)cout<<f[i]<<"\n";
		fans(1,0);int tans=0;
		for(int i=1;i<=n;i++){
			tans=(tans+ans[i])%mod;
		}
		printf("%lld\n",tans);
	}
	return 0;
}

