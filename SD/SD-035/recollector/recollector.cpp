#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
const int N=5005;
int sz[N],g[N],f[N][N],frt[N][N],bck[N][N];
int c,T,n,ans,inv[N];
vector<int>e[N];
int ksm(int a,int b){
	int rs=1;
	while(b){
		if(b&1)rs=1ll*rs*a%mod;
		a=1ll*a*a%mod;
		b>>=1;
	}
	return rs;
}
void dfs(int u,int fa){
	sz[u]=1;
	int son=0;
	for(int v:e[u])if(v!=fa)dfs(v,u);
	frt[0][0]=1;
	for(int v:e[u]){
		if(v==fa)continue;
		son++;
		for(int i=sz[u]-1;i>=0;i--){
			for(int j=1;j<=sz[v];j++){
				frt[son][i+j]=(frt[son][i+j]+1ll*frt[son-1][i]*f[v][j])%mod;
			}
		}
		sz[u]+=sz[v];
	}
	bck[0][0]=1;
	if(e[u].size())for(int i=e[u].size()-1,j=0,k=1;i>=0;i--){
		int v=e[u][i];
		if(v==fa)continue;
		j++;
		for(int a=k;a>=0;a--){
			for(int b=1;b<=sz[v];b++){
				bck[j][a+b]=(bck[j][a+b]+1ll*bck[j-1][a]*f[v][b])%mod;
			}
		}
		k+=sz[v];
	}
	int cnt=0,k=0;
	if(son==0)f[u][1]=1;
	for(int v:e[u]){
		if(v==fa)continue;
		for(int i=0;i<=sz[u]-1;i++)g[i]=0;
		for(int i=0;i<=k;i++){
			for(int j=0;j<=sz[u]-k-sz[v]-1;j++){
				g[i+j]=(g[i+j]+1ll*frt[cnt][i]*bck[son-cnt-1][j])%mod;
			}
		}
		int P=0;
		for(int i=0;i<=sz[u]-sz[v]-1;i++){
			for(int j=1;j<=sz[v];j++){
				int tmp=1ll*g[i]*f[v][j]%mod*j%mod*inv[i+j]%mod;
//				if(u==2)cout<<g[i]<<' '<<f[v][j]<<' '<<j<<' '<<i+j<<'\n';
				f[u][j+1]=(f[u][j+1]+tmp)%mod;
				P=(P+tmp)%mod;
			}
		}
//		cout<<u<<"->"<<v<<':'<<P<<'\n';
		ans=(ans+1ll*(1-P+mod)*sz[v])%mod;
		cnt++,k+=sz[v];
	}
	k=0,cnt=0;
	for(int v:e[u]){
		if(v==fa)continue;
		k+=sz[v],cnt++;
		for(int i=1;i<=k;i++)frt[cnt][i]=0;
	}
	k=0,cnt=0;
	if(e[u].size())for(int i=e[u].size()-1;i>=0;i--){
		if(e[u][i]==fa)continue;
		k+=sz[e[u][i]],cnt++;
		for(int x=1;x<=k;x++)bck[cnt][x]=0;
	}
//	cout<<u<<'\n';
//	for(int i=1;i<=sz[u];i++)cout<<f[u][i]<<' ';
//	cout<<'\n';
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	for(int i=1;i<N;i++)inv[i]=ksm(i,mod-2);
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		ans=0;
		dfs(1,0);
		cout<<ans<<'\n';
		for(int i=1;i<=n;i++)e[i].clear();
		for(int i=1;i<=n;i++)for(int j=1;j<=sz[i];j++)f[i][j]=0;
	}
	return 0;
}
/*
现在是9:13
我好像会T1了!
真的假的，我都难以置信
太好了！！！
先别急，打出来再说，万一假了呢？
T1也就蓝吧
巧克力好吃
10:15了，终于写完了，开始调
10:45完了，做法真的假了
不！！！
不对！好像还有救!
*/

