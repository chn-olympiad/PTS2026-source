#include<bits/stdc++.h>
using namespace std;
const int N=5e3+5,mod=998244353;
#define int long long
int t,n,np[N];
int siz[N],f[N][N],p[N][N],d[N],md[N];
vector<int> g[N];
int fst(int a,int b) {
	int rs=1;
	while(b) {
		if(b&1) rs=rs*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return rs;
}
void init() {
	for(int i=1;i<=N-5;i++) np[i]=fst(i,mod-2);
}
void dfs(int x,int fa) {
	d[x]=siz[x]=1;
	md[x]=n;
	int s=0,sd=0,sum=0;
	
	vector<int> pr(g[x].size()+1),sf(g[x].size()+1);
	pr[0]=1; sf[g[x].size()]=1;
	for(int i=0;i<(int)g[x].size();i++) {
		int u=g[x][i];
		pr[i+1]=pr[i];
		if(u==fa) continue;
		dfs(u,x);
		s+=d[u]; sd+=md[u];
		d[x]=max(d[u]+1,d[x]);
		md[x]=min(md[u]+1,md[x]);
		
		siz[x]+=siz[u];
		pr[i+1]=pr[i+1]*p[u][md[u]]%mod;
		sum=(sum+f[u][md[u]])%mod;
	}
	
	vector<int> fg(s+1),fs(s+1);
	fg[0]=1;
	int low=0,up=0;
	for(int i=g[x].size()-1;i>=0;i--) {
		int u=g[x][i];
		sf[i]=sf[i+1];
		if(u==fa) continue;
		sf[i]=sf[i]*p[u][md[u]]%mod;
		
		vector<int> tmp(s+1),tmp1(s+1);
		for(int j=low;j<=up;j++) {
			for(int k=1;k<=d[u];k++) {
				tmp[j+k]=(tmp[j+k]+fg[j]*p[u][k]%mod)%mod;
				tmp1[j+k]=(tmp1[j+k]+fs[j]+f[u][k])%mod;
			}
		}
		low+=md[u];
		up+=d[u];
		fg=tmp;
		fs=tmp1;
	}
	
//	cout<<"!!! "<<x<<'\n';
	for(int i=0;i<(int)g[x].size();i++) {
		int u=g[x][i];
		if(u==fa) continue;
		vector<int> tmp(fg),tmp1(fs);
		tmp[sd-md[u]]=pr[i]*sf[i+1]%mod;
		tmp1[sd-md[u]]=(sum-f[u][md[u]]+mod)%mod;
//		cout<<"HEY: "<<x<<" "<<tmp[sd-md[u]]<<" "<<'\n';
		
		for(int j=sd-md[u];j<=s-d[u];j++) {
			if(j!=sd-md[u]) {
				for(int k=md[u];j-k>=sd-md[u]&&k<=d[u];k++) {
					tmp[j]=(tmp[j]-tmp[j-k]*p[u][k]%mod+mod)%mod;
					tmp1[j]=(tmp1[j]-(tmp1[j-k]+f[u][k])%mod+mod)%mod;
				}
			}
			for(int k=md[u];k<=d[u];k++) {
				int d;
//				cout<<"CO: "<<j<<" "<<k<<" "<<p[u][k]<<" "<<tmp[j]<<" "<<tmp1[j]<<" "<<f[u][k]+siz[x]-1-siz[u]<<" ";
//				if(x==1&&tmp[j]==0) {
//					tmp[j]=fst(2,mod-2);
//					tmp1[j]=f[g[x][0]][j];
//				}
				p[x][k+1]=(p[x][k+1]+tmp[j]*np[j+k]%mod*k%mod*p[u][k]%mod)%mod;
				d=np[j+k]%mod*k%mod*p[u][k]%mod*tmp1[j]%mod;
				d=(d+tmp[j]*np[j+k]%mod*k%mod*f[u][k]%mod)%mod;
				d=(d+tmp[j]*np[j+k]%mod*k%mod*p[u][k]%mod*(siz[x]-1-siz[u])%mod)%mod;
				cout<<d<<'\n';
				f[x][k+1]=(f[x][k+1]+d)%mod;
			}
		}
//		cout<<
	}
	if(sd==0) {
		p[x][1]=1;
		md[x]=1;
	}
//	cout<<x<<" "<<s<<" "<<up<<'\n';
//	cout<<"PR: ";
//	for(int i=0;i<=(int)g[x].size();i++) cout<<pr[i]<<" ";
//	cout<<'\n';
//	cout<<"FG: ";
//	for(int i=0;i<=s;i++) cout<<fg[i]<<" ";
//	cout<<'\n';
//	cout<<"P: ";
//	for(int i=0;i<=d[x];i++) cout<<p[x][i]<<" ";
//	cout<<'\n';
//	cout<<"F: ";
//	for(int i=0;i<=d[x];i++) cout<<f[x][i]<<" ";
//	cout<<'\n';
//	cout<<'\n';
}
signed main() {
//	cout<<1+8*fst(3,mod-2)%mod<<'\n';
	init();
	ios::sync_with_stdio(false);
//	freopen("A.txt","r",stdin);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c;
	cin>>c>>t;
	while(t--) {
		cin>>n;
		for(int i=1;i<n;i++) {
			int u,v; cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0); 
		
		int ans=0;
		for(int i=1;i<=n;i++) ans=(ans+f[1][i])%mod;
		cout<<ans<<'\n';
		
		for(int i=1;i<=n;i++) {
			g[i].clear();
			for(int j=0;j<=n;j++) f[i][j]=p[i][j]=0;
		}
	}
	return 0;
}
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
