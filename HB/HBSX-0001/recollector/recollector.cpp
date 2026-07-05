#include<bits/stdc++.h>
#define mod 998244353
using namespace std;

int Tid,T,n,x,y,cnt,ans,sum;
int siz[5010],v[5010],inv[5010],D[5010];
vector<int> line[5010];
int f[5010][5010],F[5010][5010],G[5010];

void add(int &x,int y) {x+=y;if(x>=mod) x-=mod;}

void solve(int dep,int x,int l,int r,int Siz){
	if(l==r){
		sum+=dep;
		for(int i=0;i<=Siz;++i){
			for(int j=1;j<=D[v[l]];++j){
				long long val=1ll*F[dep][i]*f[v[l]][j]%mod*j%mod*inv[i+j]%mod;
				add(f[x][j+1],val);
				add(ans,1ll*val*siz[v[l]]%mod);
			}
		}
		return;
	}
	const int mid=(l+r)>>1;

	++dep;
	for(int i=0;i<=Siz;++i) F[dep][i]=F[dep-1][i];
	for(int k=mid+1;k<=r;++k){
		for(int i=0;i<=Siz+D[v[k]];++i) G[i]=0;
		for(int i=0;i<=Siz;++i){
			for(int j=1;j<=D[v[k]];++j){
				add(G[i+j],1ll*F[dep][i]*f[v[k]][j]%mod);
			}
		}
		Siz+=D[v[k]];
		for(int i=0;i<=Siz;++i) F[dep][i]=G[i];
	}
	solve(dep,x,l,mid,Siz);

	for(int k=mid+1;k<=r;++k) Siz-=D[v[k]];
	for(int i=0;i<=Siz;++i) F[dep][i]=F[dep-1][i];
	for(int k=l;k<=mid;++k){
		for(int i=0;i<=Siz+D[v[k]];++i) G[i]=0;
		for(int i=0;i<=Siz;++i){
			for(int j=1;j<=D[v[k]];++j){
				add(G[i+j],1ll*F[dep][i]*f[v[k]][j]%mod);
			}
		}
		Siz+=D[v[k]];
		for(int i=0;i<=Siz;++i) F[dep][i]=G[i];
	}
	solve(dep,x,mid+1,r,Siz);
	return;
}
void dfs(int x,int fa){
	siz[x]=1,D[x]=1;
	for(auto v:line[x]){
		if(v==fa) continue;
		dfs(v,x);
		siz[x]+=siz[v];
		D[x]=max(D[x],D[v]+1);
	}
	memset(f[x],0,sizeof(f[x]));

	cnt=0;
	for(auto v:line[x]){
		if(v==fa) continue;
		::v[++cnt]=v;
	}

	if(cnt==0){
		f[x][1]=1;
		return;
	}

	for(int i=0;i<=cnt;++i) memset(F[i],0,sizeof(F[i]));
	F[0][0]=1;
	solve(0,x,1,cnt,0);

	return;
}

void Clear(){
	memset(siz,0,sizeof(siz));
	memset(D,0,sizeof(D));
	for(int i=1;i<=n;++i) line[i].clear();
	cnt=ans=0;
	return;
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);

	// clock_t st=clock();

	scanf("%d%d",&Tid,&T);
	inv[1]=1;
	for(int i=2;i<=5002;++i) inv[i]=1ll*inv[mod%i]*(mod-mod/i)%mod;
	while(T--){
		scanf("%d",&n);
		for(int i=1;i<n;++i){
			scanf("%d%d",&x,&y);
			line[x].push_back(y);
			line[y].push_back(x);
		}
		dfs(1,0);

		ans=(mod-ans)%mod;
		for(int i=2;i<=n;++i) add(ans,siz[i]);
		printf("%d\n",ans);

		Clear();
	}

	// cerr<<(clock()-st)*1.0/CLOCKS_PER_SEC<<"ms\n";

	return 0;
}