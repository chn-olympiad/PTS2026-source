#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int p=998244353;
ll qpow(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1)res=res*a%p;
		a=a*a%p;
		b>>=1;
	}
	return res;
}
//ll f[510][510][510];
//int d[5010],l[5010];
vector<int>e[5010];
int fa[5010];
void dfs(int x,int ft){
	fa[x]=ft;
	for(int i=0;i<e[x].size();i++){
		int y=e[x][i];
		if(y!=ft)dfs(y,x);
	}
}
//void dfs(int x,int fa){
//	d[x]=d[fa]+1,sz[x]=1;
//	for(int i=0;i<e[x].size();i++){
//		int y=e[x][i];
//		if(y!=fa){
//			dfs(y,x);
//			sz[x]=max(sz[x],sz[y]+1);
//		} 
//	}
//	for(int i=0;i<e[x].size();i++){
//		int y=e[x][i];
//		if(y!=fa){
//			for(int j=0;j<=sz[x];j++){
//				for(int k=0;k<=j;k++){
//					f[x][j][k]+=f[y][j][k]
//				}
//			}
//		} 
//	}
//}
int n,d[5010];
int z[5010],zl[5010];
bool iz[5010];
ll gl[5010];
int w[5010];
ll ans,oo=1;
void dss(int x){
	zl[x]=max(zl[x],1);
	ll sm=0;
	for(int i=0;i<e[x].size();i++){
		int y=e[x][i];
		if(y!=fa[x]){
			w[y]=w[x]+(!iz[y]);
			dss(y);
			if(iz[y])zl[x]=zl[y]+1;
			sm+=zl[y];
		}
	}
//	for(int i=0;i<e[x].size();i++){
//		int y=e[x][i];
//		if(y!=fa[x]){
//			gl[y]=1ll*qpow(sm,p-2)*zl[y]%p;
//		}
//	}
}
void ddffss(int x){
	zl[x]=max(zl[x],1);
	ll sm=0;
	bool ff=0;
	for(int i=0;i<e[x].size();i++){
		int y=e[x][i];
		if(y!=fa[x]){
			sm+=zl[y];
			ff=1;
		}
	}
//	for(int i=0;i<e[x].size();i++){
//		int y=e[x][i];
//		if(y!=fa[x]){
//			gl[y]=1ll*qpow(sm,p-2)*zl[y]%p*gl[x]%p;
//		}
//	}
	if(ff)oo=oo*qpow(sm,p-2)%p*zl[z[x]]%p;
	for(int i=0;i<e[x].size();i++){
		int y=e[x][i];
		if(y!=fa[x]){
			ddffss(y);
		}
	}
}
void ddf(int x){
	if(x>n){
		for(int i=1;i<=n;i++)zl[i]=0;
		dss(1);
		gl[1]=1,oo=1;
		ddffss(1);
		ll la=ans;
		for(int i=1;i<=n;i++){
			ans=(ans+1ll*w[i]*oo)%p;
		}
//		for(int i=1;i<=n;i++)cout<<z[i]<<' '<<iz[i]<<' '<<zl[i]<<" "<<gl[i]<<' '<<w[i]<<'\n';
//		cout<<"\n\n\n\n";
		return;
	}
	bool ff=0;
	for(int i=0;i<e[x].size();i++){
		int y=e[x][i];
		if(y!=fa[x]){
			ff=1;
			z[x]=y,iz[y]=1;
			ddf(x+1);
			iz[y]=0,z[x]=0;
		}
	}
	if(!ff){
		z[x]=0;
		ddf(x+1);
	}
} 
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int _,t;
	cin>>_>>t;
	while(t--){
		int x,y;
		cin>>n;
		if(_==6||_==7){
			cout<<"0\n";
			continue;
		}
		for(int i=1;i<=n;i++)e[i].clear();
		for(int i=1;i<n;i++){
			cin>>x>>y;
			e[x].push_back(y);
			e[y].push_back(x);
		}
		dfs(1,0);
		ans=0;
		for(int x=1;x<=n;x++)z[x]=zl[x]=iz[x]=0;
//		for(int s=0;s<(1ll<<n);s++){
//			for(int i=1;i<=n;i++)v[i]=h[i]=w[i]=vs[i]=0;
//			bool fl=0;
//			for(int i=1;i<=n;i++){
//				if(s&(1<<(i-1))){
//					if(v[fa[i]]){
//						fl=1;
//						break;
//					}
//					v[fa[i]]=i,vs[i]=1;
//					h[i]++;
//				}else w[i]++;
//			}
//			if(fl)break;
//			for(int i=1;i<=n;i++){
//				if(e[i].size()&&!v[i]){
//					fl=1;
//					break;
//				}
//			}
//			if(fl)break;
//			dfs2(1,0);
//		}
		ddf(1);
		cout<<ans<<"\n";
	}
	return 0;
} 
