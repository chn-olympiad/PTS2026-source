#include<iostream>
#include<vector>
#include<cstring>
#define pb push_back
using namespace std;

const int MAXN=5e3+10,mod=998244353;

void add(int &x,int y){x+=y;(x>=mod)&&(x-=mod);return;}
int qp(int a,int b){int r=1;while(b){b&1?r=1ull*r*a%mod:1;a=1ull*a*a%mod,b>>=1;}return r;}
int iv(int x){return qp(x,mod-2);}

int n,f[MAXN][MAXN],invf[MAXN],len[MAXN],g[MAXN],tmp[MAXN],ans,inv[MAXN],siz[MAXN];
vector<int> e[MAXN];

void dfs(int u,int fa){
	int slen=0;siz[u]=1;
	if(e[u].size()==1&&fa){f[u][1]=invf[u]=1;len[u]=1;return;}
	//处理子树 
	for(int v:e[u]){
		if(v^fa){
			dfs(v,u);
			len[u]=max(len[u],len[v]);
			siz[u]+=siz[v];
			slen+=len[v];
		}
	}
	//清空转移数组
	len[u]++;
	slen=0;g[0]=1;
	//算长度和对应概率 
	for(int v:e[u]) if(v^fa){
		for(int i=0;i<=slen;i++){
			for(int j=1;j<=len[v];j++){
				add(tmp[i+j],1ull*g[i]*f[v][j]%mod);
			}
		}
		slen+=len[v];
		for(int i=0;i<=slen;i++) g[i]=tmp[i],tmp[i]=0;
	}
	//求解各子树贡献 
	for(int v:e[u]) if(v^fa){
		//去除该子树 
		for(int i=slen-len[v];i>=0;i--){
			tmp[i]=g[i+len[v]];
			for(int j=len[v]-1;slen-len[v]>=i+len[v]-j;j--){
				add(tmp[i],mod-1ull*f[v][j]*tmp[i+len[v]-j]%mod);
			}
			tmp[i]=1ull*tmp[i]*invf[v]%mod;
		}
		//开始贡献 
		for(int i=1;i<=len[v];i++){
			for(int j=0;j<=slen-len[v];j++){
				//对fu贡献 
				add(f[u][i+1],1ull*f[v][i]*i%mod*inv[j+i]%mod*tmp[j]%mod);
				//对答案贡献
				add(ans,1ull*f[v][i]*i%mod*inv[j+i]%mod*tmp[j]%mod*(siz[u]-1-siz[v])%mod);
			}
		}
		//清空
		for(int i=0;i<=slen-len[v];i++) tmp[i]=0; 
	}
	invf[u]=iv(f[u][len[u]]);
	return;
}

void mian(){
	memset(f,0,sizeof(f));
	memset(invf,0,sizeof(invf));
	memset(len,0,sizeof(len));
	memset(siz,0,sizeof(siz));
	ans=0;
	cin>>n;
	for(int i=1;i<=n;i++) vector<int>().swap(e[i]);
	for(int i=1,u,v;i<n;i++) cin>>u>>v,e[u].pb(v),e[v].pb(u);
	dfs(1,0);
	cout<<ans<<endl;
	return;
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);
	inv[1]=1;
	for(int i=2;i<MAXN;i++) inv[i]=mod-1ull*mod/i*inv[mod%i]%mod;
	int t;cin>>t>>t;while(t--) mian();
	return 0;
}
