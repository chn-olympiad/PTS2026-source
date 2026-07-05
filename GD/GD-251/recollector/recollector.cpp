#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5000,mod=998244353;
int c,T,n;
int ans;
int inv[N+5];
int len[N+5],siz[N+5];
int f[N+5][N+5],g[N+5],h[N+5];
vector<int> e[N+5];
void prepare(){
	inv[0]=inv[1]=1;
	for(int i=2;i<=N;++i)
		inv[i]=(mod-mod/i)*inv[mod%i]%mod;
}
void addv(int &x,int y){
	x=(x+y>=mod?x+y-mod:x+y);
}
int qsm(int x,int y){
	int res=1;
	for(;y;y>>=1){
		if(y&1)
			res=res*x%mod;
		x=x*x%mod;
	}
	return res;
}
void init(){
	ans=0;
	for(int i=1;i<=n;++i)
		e[i].clear();
}
void dfs(int now,int father){
	int tot=0;
	len[now]=0,siz[now]=1;
	for(int son:e[now]){
		if(son==father)
			continue;
		dfs(son,now);
		++tot;
		siz[now]+=siz[son];
		len[now]=max(len[now],len[son]);
	}
	if(!tot){
		len[now]=1;
		f[now][1]=1;
		return ;
	}
	g[0]=1;
	int sum=0;
	for(int son:e[now]){
		if(son==father)
			continue;
		for(int i=sum+1;i<=sum+len[son];++i)
			g[i]=0;
		for(int i=sum;i>=0;--i){
			for(int j=1;j<=len[son];++j)
				addv(g[i+j],g[i]*f[son][j]%mod);
			g[i]=0;
		}
		sum+=len[son];
	}
	for(int i=0;i<=len[now];++i)
		f[now][i]=0;
	for(int son:e[now]){
		if(son==father)
			continue;
		int pos=0,invv=0;
		for(int i=1;i<=sum;++i){
			if(!pos){
				for(int j=1;j<=min(len[son],i);++j)
					if(f[son][j]){
						pos=j;
						invv=qsm(f[son][pos],mod-2);
						break;
					}
			}
			if(pos){
				if(i-pos>sum-len[son])
					break;
				h[i-pos]=g[i];
				for(int j=pos+1;j<=min(len[son],i);++j)
					h[i-pos]=(h[i-pos]-f[son][j]*h[i-j]%mod+mod)%mod;
				h[i-pos]=h[i-pos]*invv%mod;
			}
		}
		int psum=0;
		for(int i=0;i<=sum-len[son];++i)
			for(int j=1;j<=len[son];++j){
				addv(psum,h[i]*f[son][j]%mod*j%mod*inv[i+j]%mod);
				addv(f[now][j],h[i]*f[son][j]%mod*j%mod*inv[i+j]%mod);
			}
		addv(ans,(1-psum+mod)%mod*siz[son]%mod);
	}
	++len[now];
	for(int i=len[now];i>=1;--i)
		f[now][i]=f[now][i-1];
	f[now][0]=0;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0); 
	prepare();
	cin>>c>>T;
	while(T--){
		cin>>n;
		init();
		for(int i=1;i<=n-1;++i){
			int u,v;
			cin>>u>>v;
			e[u].emplace_back(v);
			e[v].emplace_back(u);
		}
		dfs(1,0);
		cout<<ans<<'\n';
	}
	return 0;
}
