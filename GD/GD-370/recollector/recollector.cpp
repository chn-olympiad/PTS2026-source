#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5005,mod=998244353;
inline int Pow(int a,int b){
	int ans=1;
	while(b){
		if(b&1) ans=1ll*ans*a%mod;
		b>>=1;a=1ll*a*a%mod;
	}return ans;
}
vector<int> v[N],g[N];
int op,T,n,x,y;
int p[N][N],sz[N],ans,f[N],F[N],inv[N];
inline void dfs(int x,int fa){
	sz[x]=1;
	if(x!=1&&v[x].size()==1){p[x][1]=1;return;}
	for(int i:v[x])
		if(i^fa)
			g[x].push_back(i),dfs(i,x),sz[x]+=sz[i];
	for(int i:g[x]){
		for(int i=1;i<=n;i++) f[i]=0;f[0]=1;
		for(int j:g[x])
			if(i^j){
				for(int k=0;k<=n;k++) F[k]=0;
				for(int k=0;k<=sz[x];k++)
					for(int l=1;l+k<=n&&l<=sz[j];l++)
						F[k+l]=(F[k+l]+1ll*f[k]*p[j][l])%mod;
				for(int k=0;k<=n;k++) f[k]=F[k];
			}
		for(int j=0;j<=n;j++) F[j]=f[j],f[j]=0;
		for(int j=0;j<=sz[x];j++)
			for(int k=1;j+k<=sz[x]&&k<=sz[i];k++){
				int val=1ll*F[j]*p[i][k]%mod*k%mod*inv[j+k]%mod;
				f[j+k]=(f[j+k]+val)%mod;
				p[x][k+1]=(p[x][k+1]+val)%mod;
			}
		int all=0;
		for(int j=1;j<=n;j++) all=(all+f[j])%mod;
		ans=(ans+1ll*(mod+1-all)*sz[i])%mod;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<N;i++) inv[i]=Pow(i,mod-2);
	scanf("%d%d",&op,&T);
	while(T--){
		scanf("%d",&n);
		for(int i=1;i<=n;i++) v[i].clear(),g[i].clear();
		int flag=1;
		for(int i=1;i<n;i++){
			scanf("%d%d",&x,&y);
			v[x].push_back(y);
			v[y].push_back(x);
			if(x!=i||y!=i+1) flag=0;
		}
		if(flag){printf("1\n");continue;}
		if(n==1){printf("0\n");continue;}
		memset(p,0,sizeof(p));
		ans=0;dfs(1,0);printf("%d\n",ans);
	}
	return 0;
}
