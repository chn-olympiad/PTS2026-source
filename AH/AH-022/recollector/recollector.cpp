#include<bits/stdc++.h>
#define forr(i,a,b) for(int i=(a);i<=(b);i++)
#define roff(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
#define int long long
const int N=5e3+10,MOD=998244353;
int n,c,T;
vector<int> e[N],g[N];
int ksm(int a,int b){
	int ans=1;
	while(b){
		if(b&1)ans=ans*a%MOD;
		b>>=1;a=a*a%MOD;
	}
	return ans;
}
int inv(int x){
	return ksm(x,MOD-2);
}
int f[N][N],deg[N],p[N];
void dfs(int nw,int fa,int dp){
	for(auto i:e[nw]){
		if(i==fa)continue;
		dfs(i,nw,dp+1);
		forr(j,1,n){
			if(f[i][j]){
				f[nw][j]=1;
			}
		}
			
	}
	if(nw!=1&&deg[nw]==1){
		f[nw][dp]=1;
	}
	forr(j,1,n){
		if(f[nw][j])g[nw].push_back(j);
	}
}
int tmp[N],mx,s2[N],tmp2[N],d,tp,mnn;
void solve(int dp,int l,int tot){
	if(dp>tp){
		mx=tot;
		return ;
	}
	if(tmp[dp]==l){
		solve(dp+1,l,tot);
	}else{
		int cnt=0,tmn=0x3f3f3f3f;
		for(auto i:g[tmp[dp]]){
			forr(j,mnn,tot){
				tmp2[i-d+j]+=s2[j]*f[tmp[dp]][i];
				tmp2[i-d+j]%=MOD;
			}
			cnt=max(cnt,tot+i-d);
			tmn=min(tmn,i-d);
		}
		forr(j,mnn,cnt)s2[j]=tmp2[j],tmp2[j]=0;
		if(tmn<=n)mnn+=tmn;
		solve(dp+1,l,cnt);
	}
}
int CNT=0;
void dfs2(int nw,int fa,int dp){
	for(auto i:e[nw]){
		if(i==fa)continue;
		dfs2(i,nw,dp+1);
	}
	tp=0;
	if(nw!=1&&deg[nw]==1)f[nw][dp]=1;
	for(auto i:e[nw]){
		if(i==fa)continue;
		tmp[++tp]=i;
	}
	forr(i,1,tp){
		forr(j,1,mx)s2[i]=0;
		s2[0]=1;d=dp;mnn=0;
		solve(1,tmp[i],0);
		int tans=0,anss=0;
		for(auto j:g[tmp[i]]){
			anss=0;
		    forr(k,0,mx){
				anss+=inv(j-d+k)*(j-d)%MOD*(s2[k])%MOD*f[tmp[i]][j]%MOD;anss>=MOD?anss-=MOD:0;
			}
			f[nw][j]+=anss;f[nw][j]>=MOD?f[nw][j]-=MOD:0;
			tans+=anss;tans>=MOD?tans-=MOD:0;
		}
		p[tmp[i]]+=(MOD+1-tans);
		p[tmp[i]]>=MOD?p[tmp[i]]-=MOD:0;
	}
}
void dfs3(int nw,int fa){
	for(auto i:e[nw]){
		if(i==fa)continue;
		p[i]+=p[nw];
		p[i]>=MOD?p[i]-=MOD:0;
		dfs3(i,nw);
	}
}
void work(){
	cin>>n;
	forr(i,1,n-1){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		deg[u]++;
		deg[v]++;
		e[v].push_back(u);
	}
	dfs(1,1,1);
	forr(i,1,n)forr(j,1,n)f[i][j]=0;
	dfs2(1,1,1);
	dfs3(1,1);
	int ans=0;
	forr(i,0,n){
		if(i!=0)(ans+=p[i])%=MOD;
		p[i]=deg[i]=0;
		s2[i]=tmp2[i]=0;
		for(auto j:g[i])f[i][j]=0;
		e[i].clear();
		g[i].clear();
		
	}
	cout<<ans<<endl;
}
signed main(){
	ios::sync_with_stdio(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		work();
	}
	return 0;
}
