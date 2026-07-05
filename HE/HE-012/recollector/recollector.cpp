#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int c,T,n,x,y,ans,tmp;
int binpow(int a,int b){
	if(!b) return 1;
	int res=binpow(a,b/2);
	if(b&1) return 1ll*res*res%mod*a%mod;
	else return 1ll*res*res%mod;
}
int head[5005],nxt[10005],tar[10005],tot;
void link(int x,int y){
	tot++;
	nxt[tot]=head[x];
	head[x]=tot;
	tar[tot]=y;
}
inline void add(int &a,int b){
	a+=b;
	a=(a>=mod?a-mod:a);
}
int siz[5005],cnt[5005],dep[5005],f[5005][5005],inv[5005],pre[5005][5005],suf[5005][5005],psum[5005],ssum[5005],g[5005];
void dfs(int x,int fa){
	siz[x]=dep[x]=1;
	if(x!=1 && cnt[x]==1){
		f[x][1]=1;
		return;
	}
	vector<int> h;
	for(int i=head[x];i;i=nxt[i]){
		int y=tar[i];
		if(y==fa) continue;
		h.push_back(y);
		dfs(y,x);
		siz[x]+=siz[y];
		dep[x]=max(dep[x],dep[y]+1);
	}
	cnt[x]=h.size();
	for(int i=0;i<=cnt[x];i++) for(int j=0;j<=siz[x];j++) pre[i][j]=psum[i]=0;
	pre[0][0]=1;
	int now=0,sum=0;
	for(int y:h){
		now++;
		psum[now]=psum[now-1]+dep[y];
		for(int i=0;i<=psum[now-1];i++){
			for(int j=1;j<=dep[y];j++){
				add(pre[now][i+j],1ll*pre[now-1][i]*f[y][j]%mod);
			}
		}
		sum+=dep[y];
	}
	now=0;
	reverse(h.begin(),h.end());
	for(int i=0;i<=cnt[x];i++) for(int j=0;j<=siz[x];j++) suf[i][j]=ssum[i]=0;
	suf[0][0]=1;
	for(int y:h){
		now++;
		ssum[now]=ssum[now-1]+dep[y];
		for(int i=0;i<=ssum[now-1];i++){
			for(int j=1;j<=dep[y];j++){
				add(suf[now][i+j],1ll*suf[now-1][i]*f[y][j]%mod);
			}
		}
	}
	reverse(h.begin(),h.end());
	now=0;
	for(int y:h){
		now++;
		for(int i=0;i<=siz[x];i++) g[i]=0;
		for(int i=0;i<=psum[now-1];i++) for(int j=0;j<=ssum[cnt[x]-now];j++) add(g[i+j],1ll*pre[now-1][i]*suf[cnt[x]-now][j]%mod);
		sum-=dep[y];
		for(int i=1;i<=dep[y];i++){
			for(int j=0;j<=sum;j++){
				add(f[x][i+1],1ll*i*inv[i+j]%mod*f[y][i]%mod*g[j]%mod);
			}
		}
		for(int i=1;i<=dep[y];i++){
			for(int j=1;j<=sum;j++){
				add(ans,1ll*j*inv[i+j]%mod*f[y][i]%mod*g[j]%mod*siz[y]%mod);
			}
		}
		sum+=dep[y];
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n;
		inv[0]=1;
		for(int i=1;i<=n+n;i++) inv[i]=binpow(i,mod-2);
		for(int i=1;i<n;i++){
			cin>>x>>y;
			link(x,y);
			link(y,x); 
			cnt[x]++,cnt[y]++;
		}
		dfs(1,0);
		cout<<ans<<'\n';
		memset(f,0,sizeof(f));
		memset(siz,0,sizeof(siz));
		memset(cnt,0,sizeof(cnt));
		memset(dep,0,sizeof(dep));
		memset(head,0,sizeof(head));
		ans=tot=0;
	}
	return 0;
} 
