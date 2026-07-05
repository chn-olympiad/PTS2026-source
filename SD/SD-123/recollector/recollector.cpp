#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
void debug(int x){
	for(int i=1;i<=50;++i){
		if(x*i%mod<=200){
			cout<<x*i%mod<<"/"<<i<<"\n";
			return;
		}
	}
}
int read(){
	int res=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		res=(res<<1)+(res<<3)+(c^48);
		c=getchar();
	}
	return res*f;
}
void print(int x){
	if(x<0){
		putchar('-');
		x=-x;
	}
	if(x>9)print(x/10);
	putchar((x%10)^48);
}
const int N=5066;
int ksm(int x,int y){
	int res=1;
	while(y){
		if(y&1){
			res=res*x%mod;
		}
		y>>=1;
		x=x*x%mod;
	}
	return res;
}
int ans;
int n,f[N][N],hight[N],pre[N][N],siz[N],suf[N][N],inv[N];
vector<int>G[N];
void dfs1(int u,int fa){
	bool lf=1;
	hight[u]=1;
	siz[u]=1;
	vector<int>V;
	for(int i=0;i<G[u].size();++i){
		int v=G[u][i];
		if(v==fa)continue;
		lf=0;
		dfs1(v,u);
		siz[u]+=siz[v];
		V.push_back(v);
		hight[u]=max(hight[u],hight[v]+1);
	}
	if(lf){
		f[u][1]=1;
		return;
	}
	vector<pair<int,int> >del1,del2;
	int sum=0;
	vector<int>ps(V.size()+5,0),ss(V.size()+5,0);
	pre[0][0]=1;
	for(int i=0;i<V.size();++i){
		int v=V[i];
		for(int j=0;j<=sum;++j){
			for(int k=1;k<=hight[v];++k){
				pre[i+1][j+k]=(pre[i+1][j+k]+pre[i][j]*f[v][k]%mod)%mod;
				del1.push_back({i+1,j+k});
			}
		}
		sum+=hight[v];
		ps[i+1]=sum;
	}
	suf[V.size()][0]=1;
	
	del2.push_back({V.size(),0});sum=0;
	for(int i=V.size()-1;i>=0;--i){
		int v=V[i];
		for(int j=0;j<=sum;++j){
			for(int k=1;k<=hight[v];++k){
				suf[i][j+k]=(suf[i][j+k]+suf[i+1][j]*f[v][k]%mod)%mod;
				del2.push_back({i,j+k});
			}
		}
		sum+=hight[v];
		ss[i]=sum;
	}
	for(int i=0;i<V.size();++i){
		int v=V[i];
		vector<int>tmp(sum-hight[v]+5,0),dp(sum-hight[v]+5,0);
		for(int j=0;j<=ps[i];++j){
			for(int k=0;k<=ss[i+1];++k){
				tmp[j+k]=(tmp[j+k]+pre[i][j]*suf[i+1][k]%mod)%mod;
			}
		}
//		for(int j=0;j<=sum;++j){
//			cerr<<u<<","<<v<<":"<<j<<"___";
//			debug(tmp[j]);
//		}
		int p=0;
		for(int l=1;l<=hight[v];++l){
			for(int t=0;t<=sum-hight[v];++t){
				p=(p+f[v][l]*tmp[t]%mod*l%mod*inv[l+t]%mod)%mod;
				f[u][l+1]=(f[u][l+1]+f[v][l]*tmp[t]%mod*l%mod*inv[l+t]%mod)%mod;
			}
		}
		p=mod+1-p;
//		cout<<u<<"->"<<v<<":";debug(p);
		ans=(ans+p*siz[v]%mod)%mod;
	}
	for(auto p:del1)pre[p.first][p.second]=0;
	for(auto p:del2)suf[p.first][p.second]=0; 
}
//void dfs2(int u,int fa){
//	for(int v:G[u]){
//		if(v==fa)continue;
//		int sum=suf[u][0]-g[v]+mod;
//		sum%=mod;
//		int p=0;
//		for(int j=1;j<=hight[v];++j){
//			if(!f[v][j])continue;
//			int np=f[v][j]*j%mod*inv(sum+j)%mod;
//			p=(p+mod+1-np)%mod;
//		}
//		ans=(ans+p*siz[v]%mod)%mod;
//		dfs2(v,u);
//	}
////	cerr<<u<<":"<<h[u]<<"\n";
//}
void solve(){
	ans=0;
	memset(f,0,sizeof(f));
	for(int i=0;i<=n+5;++i){
		G[i].clear();
	}
	n=read();
	for(int i=1;i<n;++i){
		int u=read(),v=read();
		G[u].push_back(v);
		G[v].push_back(u);
	}
	dfs1(1,1);
//	dfs2(1,1);
	print(ans);putchar('\n');
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[0]=1;
	for(int i=1;i<=5020;++i)inv[i]=ksm(i,mod-2);
//	cerr<<549034400ll*16ll%mod<<" "<<665496236ll*3ll%mod<<"\n";
//	for(int i=1;i<=50;++i){
//		if(549034400ll*i%mod<=200){
//			cout<<549034400ll*i%mod<<"/"<<i<<"\n";
//			return 0;
//		}
//	}
	int cid=read(),T=read();
	while(T--)solve();
	return 0;
}


/*
4:831870296
5:831870296
2:332748119
3:665496236
*/

/*
0 1
5
1 2
1 3
2 4
2 5
*/

/*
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
/*
0 1
3
1 2
1 3
*/


