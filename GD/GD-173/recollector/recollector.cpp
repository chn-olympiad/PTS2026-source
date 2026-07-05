#include<bits/stdc++.h>
using namespace std;
namespace IO{
	template<typename T>void read(T &x){
	short f=1;x=0;char ch=getchar();while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch-'0'),ch=getchar();x*=f;return;}
	template<typename T>void out_(T x){if(x>9) out_(x/10);putchar(x%10+'0');return;}
	template<typename T>
	void out(T x){if(x<0) putchar('-'),x=-x;out_(x),putchar(' ');return;}
	void endl(){putchar('\n');return;}
}using namespace IO;
const int N=5005,mod=998244353;
int c,T,n,e[2*N],ls[N],nx[2*N],em,ans;
int g[N][N],dp1[N],dp2[N],len[N],inv[N],sz[N];
int ksm(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=1ll*res*a%mod;
		a=1ll*a*a%mod;
		b>>=1;
	}
	return res;
}
void insert(int x,int y){
	e[++em]=y,nx[em]=ls[x],ls[x]=em;
	return;
}
void dfs(int x,int fa){
	vector<int>son(1);
	int res=0;
	sz[x]=len[x]=1;
	for(int i=ls[x];i;i=nx[i]){
		int u=e[i];
		if(u==fa) continue;
		dfs(u,x);
		sz[x]+=sz[u];
		len[x]=max(len[x],len[u]+1);
		son.push_back(u);
		res+=len[u];
	}
	int siz=son.size()-1;
	for(int i=0;i<=res;i++) g[x][i]=0;
	if(siz==0){
		g[x][1]=1;
		return;
	}
	for(int i=1;i<=siz;i++){ 
		int now=0;
		for(int l=1;l<=len[son[i]];l++){ 
			for(int j=0;j<=res;j++) dp1[j]=0;
			dp1[0]=1;
			for(int p=1;p<=siz;p++){
				if(p==i) continue;
				for(int t=0;t<=res;t++) dp2[t]=0;
				for(int t=1;t<=res;t++)
					for(int k=1;k<=len[son[p]];k++)
						if(t>=k) dp2[t]=(dp2[t]+1ll*dp1[t-k]*g[son[p]][k]%mod)%mod;
				for(int t=0;t<=res;t++) dp1[t]=dp2[t];
			}
			for(int sum=l;sum<=res;sum++){
				g[x][l+1]=(g[x][l+1]+1ll*g[son[i]][l]*dp1[sum-l]%mod*l%mod*inv[sum]%mod)%mod;
				now=(now+1ll*g[son[i]][l]*dp1[sum-l]%mod*l%mod*inv[sum]%mod)%mod;
			}
		}		
		ans=(ans+1ll*(sz[x]-sz[son[i]]-1)*now%mod)%mod;
	}
	return;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=5000;i++) inv[i]=ksm(i,mod-2);
	read(c),read(T);
	while(T--){
		read(n);
		em=0;
		for(int i=1;i<=n;i++) ls[i]=0;
		for(int i=1;i<n;i++){
			int x,y;
			read(x),read(y);
			insert(x,y),insert(y,x);
		}
		ans=0;
		for(int i=1;i<=n;i++)
			for(int j=0;j<=n;j++)
				g[i][j]=0;
		dfs(1,0);
		out(ans),endl();
	}
	return 0;
}

