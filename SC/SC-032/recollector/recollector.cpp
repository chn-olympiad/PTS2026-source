#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define db double
#define i128 __int128
#define ui unsigned int
#define ull unsigned long long
#define ui128 unsigned __int128

mt19937 rng_32(time(0));
mt19937_64 rng_64(time(0));
ull X=rng_64();
ull rng(ull x){
	x^=X;
	x^=x<<13;
	x^=x>>7;
	x^=x<<17;
	x^=X;
	return x;
}

const int mod=998244353;
inline void pls(int &x,int y){
	x+=y;
	if(x>=mod) x-=mod;
}
inline ll fpow(ll a,ll p){
	ll res=1;
	while(p){
		if(p&1) res=res*a%mod;
		a=a*a%mod,p>>=1;
	}
	return res;
} 

const int N=5e3;
ll inv[N+10],fac[N+10],invfac[N+10];
void init(){
	fac[0]=fac[1]=inv[1]=invfac[0]=invfac[1]=1;
	for(int i=2;i<=N;i++){
		fac[i]=fac[i-1]*i%mod;
		inv[i]=inv[mod%i]*(mod-mod/i)%mod;
		invfac[i]=invfac[i-1]*inv[i]%mod;
	}
}

int n;
vector<int> G[N+10]; 

int siz[N+10];
int f[N+10][N+10];
int now[N+10];
int now_2[N+10];
int inv_f[N+10];

int g[N+10];//(u,fa_u)
int ans[N+10];
void dfs(int u,int fa){
	siz[u]=1;
	
	bool isleaf=true;
	for(int v:G[u]){
		if(v==fa) continue;
		isleaf=false;
		dfs(v,u);
	}
	if(isleaf){
//		cout<<"debug_leaf:"<<u<<'\n';
		f[u][1]=1;
		return;
	}
	
	for(int i=0;i<=siz[u];i++) now[i]=0;
	now[0]=1;
	siz[u]=1;
	for(int v:G[u]){
		if(v==fa) continue;
		for(int i=0;i<=siz[u]+siz[v];i++)
			now_2[i]=now[i],now[i]=0;
		for(int i=0;i<=siz[u];i++)
			if(now_2[i])
				for(int j=0;j<=siz[v];j++)
					pls(now[i+j],1ll*now_2[i]*f[v][j]%mod);
		siz[u]+=siz[v];
	} 
	
//	cout<<"debug_now:\n";
//	cout<<u<<'\n';
//	for(int i=0;i<=siz[u];i++) cout<<now[i]<<' ';
//	cout<<'\n';
	
	for(int v:G[u]){
		if(v==fa) continue;
		siz[u]-=siz[v];
		for(int i=0;i<=siz[u]+siz[v];i++)//O(n) clear.
			now_2[i]=now[i],now[i]=0;
//		for(int i=0;i<=siz[v];i++)
//			inv_f[i]=fpow(f[v][i],mod-2);
		
		ll mx=0;
		for(int i=siz[v];i>=0;i--)
			if(f[v][i]){
				mx=i;
				break;
			}
		inv_f[mx]=fpow(f[v][mx],mod-2);
		/*
		10:25
		Q:what if all=0???? is this possible
		A:impossible because sum of P=1.
		*/
		
		for(int i=siz[u];i>=0;i--)
			if(now_2[i+mx]){
				now[i]=1ll*now_2[i+mx]*inv_f[mx]%mod;
				for(int j=0;j<mx;j++)
					pls(now_2[i+j],mod-1ll*now[i]*f[v][j]%mod);
			}
//		for(int k=siz[u]+siz[v];k>=0;k--)//i+j
//			for(int j=max(k-siz[u],0);j<=min(siz[v],k);j++){//j
//				int i=k-j;
//				pls(now[i],now_2[k]*inv_f[j]%mod);
//			}
//		if(u==1){
//			cout<<"debug_backpack_del:"<<v<<"\n";
//			
//			for(int i=0;i<=siz[v];i++) cout<<f[v][i]<<' ';
//			cout<<'\n';
//			
//			for(int i=0;i<=siz[v];i++) cout<<inv_f[i]<<' ';
//			cout<<'\n';
//			
//			cout<<"len="<<siz[u]<<'\n';
//			for(int i=0;i<=siz[u];i++) cout<<now[i]<<' ';
//			cout<<'\n';
//		}
		
		for(int i=0;i<=siz[u];i++)
			for(int j=0;j<=siz[v];j++){
				pls(f[u][j+1],1ll*f[v][j]*now[i]%mod*j%mod*inv[i+j]%mod);
				pls(g[v],1ll*f[v][j]*now[i]%mod*i%mod*inv[i+j]%mod);
			}
		
		for(int i=0;i<=siz[u]+siz[v];i++)
			now_2[i]=now[i],now[i]=0;
		for(int i=0;i<=siz[u];i++)
			if(now_2[i])
				for(int j=0;j<=siz[v];j++)
					pls(now[i+j],1ll*now_2[i]*f[v][j]%mod);
		
//		if(u==1){
//			cout<<"debug_backpack_del:"<<v<<"\n";
//			
//			for(int i=0;i<=siz[v];i++) cout<<f[v][i]<<' ';
//			cout<<'\n';
//			
//			for(int i=0;i<=siz[v];i++) cout<<inv_f[i]<<' ';
//			cout<<'\n';
//			
//			cout<<"len="<<siz[u]<<'\n';
//			for(int i=0;i<=siz[u];i++) cout<<now[i]<<' ';
//			cout<<'\n';
//		}
		
		siz[u]+=siz[v];
	}
	
//	cout<<"debug_f:"<<u<<'\n';
//	for(int i=1;i<=n;i++) cout<<f[u][i]*10%mod<<' ';
//	cout<<'\n';
}

void dfs_2(int u,int fa){
	for(int v:G[u]){
		if(v==fa) continue;
		ans[v]=ans[u];
		pls(ans[v],g[v]);
		dfs_2(v,u);
	}
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	init();
	
//	cout<<1<<'\n';
	int subtask,T;
	cin>>subtask>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			G[u].push_back(v),G[v].push_back(u);
		}
		for(int i=1;i<=n;i++){
			g[i]=ans[i]=0;
			for(int j=0;j<=n;j++)
				f[i][j]=0;
		}
		dfs(1,0);
		ans[1]=0;
		dfs_2(1,0);
		int res=0;
		for(int i=1;i<=n;i++) pls(res,ans[i]);
		cout<<res<<'\n';
		
		for(int i=1;i<=n;i++) G[i].clear();
	}
	return 0;
} 
/*
@recollector

T_A [8:36,9:02]
W_init [9:02,9:07]
emmm 9s<->0.1s
W_A [9:13,]
re_T [9:20,9:23](how to avoid O(siz_u*siz_u)),[,9:25](how to get inv of f_{u,i}?)
write O(n^2 \log n) first.
W_A [,9:40]
C_A [,10:05](1.1pass,),[,10:26](data 1),[,10:32]
fc recollector7.ans recollector.out
0 1
5
1 2
1 3
2 4
2 5

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

10:32 3.5s sub 7????
10:33 use more int...
???3.3s???
10:40 2.7s...
*/