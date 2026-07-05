#include<bits/stdc++.h>

using namespace std;

const long long mod=998244353;
long long c,T,n,ans,inv[5005],Size[5005],f[5005][5005],id[5005],cnt,A[5005],height[5005],tmp[5005][5005],Tmp[5005][5005],TMP[5005];
vector<int>E[5005];
long long qpow(long long x,long long y) {
	long long ans=1;
	while(y) {
		if(y&1) ans=ans*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return ans;
}
void dfs(int x,int fa) {
	Size[x]=1,height[x]=1;
	int sum=0;
	for(auto v:E[x]) if(v!=fa) dfs(v,x),Size[x]+=Size[v],height[x]=max(height[x],height[v]+1),sum+=height[v];
	if(x!=1) ans=(ans+Size[x])%mod;
	if(Size[x]==1) {
		f[x][1]=1;
		return;
	}
	cnt=0;
	for(auto v:E[x]) if(v!=fa) id[v]=++cnt,A[cnt]=v;
	for(int i=0;i<=cnt+1;i++) for(int j=0;j<=sum;j++) tmp[i][j]=Tmp[i][j]=0;
	tmp[0][0]=1,Tmp[cnt+1][0]=1;
	int now=0;
	for(int i=cnt;i;i--) {
		for(int j=0;j<=now;j++) for(int k=1;k<=height[A[i]];k++) Tmp[i][j+k]=(Tmp[i][j+k]+Tmp[i+1][j]*f[A[i]][k])%mod;
		now+=height[A[i]];
	}
	now=0;
	for(int i=1;i<=cnt;i++) {
		for(int j=0;j<=sum-height[A[i]];j++) TMP[j]=0;
		for(int j=0;j<=now;j++) for(int k=0;k<=sum-now-height[A[i]];k++) TMP[j+k]=(TMP[j+k]+tmp[i-1][j]*Tmp[i+1][k])%mod;
		for(int j=1;j<=height[A[i]];j++) for(int k=0;k<=sum-height[A[i]];k++) ans=(ans-Size[A[i]]*j*f[A[i]][j]%mod*TMP[k]%mod*inv[j+k]%mod+mod)%mod,f[x][j]=(f[x][j]+f[A[i]][j]*TMP[k]%mod*j%mod*inv[j+k])%mod;
		for(int j=0;j<=now;j++) for(int k=1;k<=height[A[i]];k++) tmp[i][j+k]=(tmp[i][j+k]+tmp[i-1][j]*f[A[i]][k])%mod;
		now+=height[A[i]];
	}
	for(int i=height[x];i;i--) f[x][i]=f[x][i-1];
}
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	for(int i=1;i<=5000;i++) inv[i]=qpow(i,mod-2);
	cin>>c>>T;
	while(T--) {
		cin>>n,ans=0,memset(f,0,sizeof f);
		for(int i=1;i<=n;i++) E[i].clear();
		for(int i=1;i<n;i++) {
			int x,y;
			cin>>x>>y,E[x].push_back(y),E[y].push_back(x);
		}
		dfs(1,0);
		cout<<ans<<"\n";
	}
	return 0;
}