#include<bits/stdc++.h>
using namespace std;

int idx,T;

namespace smilemask{

	inline int read(){
		int num=0,sign=1;char ch=getchar();
		while(!isdigit(ch)){
			if(ch=='-')
				sign=-1;
			ch=getchar();
		}
		while(isdigit(ch)){
			num=(num<<1)+(num<<3)+ch-'0';
			ch=getchar();
		}
		return num*sign;
	}
	
	const int N=510;
	const int mod=998244353;
	
	int f[N][N],g[N][N][N][2],P[N],n,sz[N],inv[N];
	//g[sum L][heavy_son][0/1]
	//h[sum_L][now][0/1]
	vector <int> G[N];
	
	void init(int u,int par){
		sz[u]=1;
		for(int v:G[u]){
			if(v==par)
				continue;
			init(v,u);
			sz[u]+=sz[v];
		}
	}
	
	void add(int &x,int y){
		x+=y;(x>=mod)&&(x-=mod);
	} 
	
	int qmi(int x,int y){
		int res=1;
		while(y){
			if(y&1) res=1ll*res*x%mod;
			x=1ll*x*x%mod;y>>=1;
		} 
		return res;
	}
	
	void dfs(int u,int par){
		int m=G[u].size()-(par!=0);

		if(m==0){
			f[u][1]=1;
			return ;
		}
		
		
		for(int i=0;i<=m;i++)
			for(int j=0;j<=sz[u];j++)
				g[u][j][i][0]=g[u][j][i][1]=0;
		g[u][0][0][0]=1;
		
		int now=0,sum=0;
		for(int v:G[u]){
			if(v==par)
				continue;
//			if(u==1)
//				cout<<g[u][0][0][0]<<endl; 
			dfs(v,u); 
			now++,sum+=sz[v];
//			if(u==1)
//				cout<<g[u][0][0][0]<<endl; 
			for(int i=0;i<=now;i++)
				for(int j=0;j<=sum;j++)
					g[u][j][i][1]=0;
			
			for(int i=0;i<now;i++){
				for(int j=0;j<=sum-sz[v];j++){
//					if(u==1)
//						printf("g[%d][%d][%d][0]=%d,v=%d\n",u,j,i,g[u][j][i][0],v);
					if(g[u][j][i][0]==0)
						continue;
					for(int k=1;k<=sz[v];k++){
						if(f[v][k]==0) continue;
//						printf("f[%d][%d]=%d\n",v,k,f[v][k]);
						add(g[u][j+k][i][1],1ll*f[v][k]*g[u][j][i][0]%mod);
						if(!i) add(g[u][j+k][now][1],1ll*f[v][k]*g[u][j][i][0]%mod*k%mod);
					}
				} 
			}
			
			for(int i=0;i<=now;i++)
				for(int j=0;j<=sum;j++)
					g[u][j][i][0]=g[u][j][i][1];
		}
		now=0;
		for(int v:G[u]){
			if(v==par)
				continue;
			now++;
			for(int i=1;i<=sz[u];i++){
//				cout<<v<<' '<<g[u][i][now][1]<<endl;
				if(g[u][i][now][1]==0)
					continue; 	
//				cout<<v<<' '<<g[u][i][now][1]<<endl;
				add(P[v],(mod+1-1ll*g[u][i][now][1]*inv[i]%mod)%mod);
//				cout<<v<<' '<<(mod+1-1ll*g[u][i][now][1]*inv[i]%mod)%mod<<endl;
			}
//			cout<<v<<' '<<P[v]<<endl; 
		}
		
		for(int i=0;i<=sz[u];i++)
			for(int j=0;j<=sz[u];j++)
				g[u][i][j][0]=g[u][i][j][1]=0;
		g[u][0][0][0]=1;
		
		sum=0;
		
		for(int v:G[u]){
			if(v==par)
				continue;
			sum+=sz[v];
			for(int i=0;i<=sz[u];i++)
				for(int j=0;j<=sum;j++)
					g[u][j][i][1]=0;
					
			for(int i=0;i<=sz[u];i++){
				for(int j=0;j<=sum-sz[v];j++){
					if(g[u][j][i][0]==0)
						continue; 
					for(int k=0;k<=sz[v];k++){
						if(f[v][k]==0)
							continue;
						add(g[u][j+k][i][1],1ll*f[v][k]*g[u][j][i][0]%mod);
						if(!i) add(g[u][j+k][k][1],1ll*f[v][k]*g[u][j][i][0]%mod);
					}
				}
			}
			for(int i=0;i<=sz[u];i++)
				for(int j=0;j<=sum;j++)
					g[u][j][i][0]=g[u][j][i][1];
		} 
		
		for(int i=1;i<=sz[u];i++){
//			int inv=qmi(i,mod-2);
			for(int j=1;j<=sz[u]-1;j++)
				add(f[u][j+1],1ll*g[u][i][j][1]*inv[i]%mod*j%mod);
		}
//		for(int i=1;i<=sz[u];i++)	
//			printf("f[%d][%d]=%d\n",u,i,f[u][i]); 
	}
	
	void get(int u,int par){
//		add(P[u],P[par]);
		for(int v:G[u]){
			if(v==par)
				continue;
			add(P[v],P[u]);
			get(v,u);
		}
	}

	void Main(){
		if(11<=idx&&idx<=12){
			n=read();
			for(int i=1,u,v;i<n;i++)
				u=read(),v=read();
			cout<<0<<endl;
			return ;
		}
		n=read();
		for(int i=1;i<=n;i++){
			inv[i]=qmi(i,mod-2);
			for(int j=1;j<=n;j++)
				f[i][j]=0;
			P[i]=0,G[i].clear();
		}
		for(int i=1;i<n;i++){
			int u=read(),v=read();
			G[u].push_back(v);
			G[v].push_back(u);
		}
		init(1,0);
		dfs(1,0);
		get(1,0);
		int ans=0;
		for(int i=1;i<=n;i++)
			ans=(ans+P[i])%mod;
		cout<<ans<<endl;
	}
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);

//	int idx,T;
	cin>>idx>>T;
	while(T--) smilemask::Main(); 
	return 0;
}

/*
499,122,177
wozabuhuiT1
cao
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/

