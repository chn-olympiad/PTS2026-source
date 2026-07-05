//RENAME it recollector

#include<stdio.h>
#include<string.h>
#include<vector>
#include<algorithm>

using namespace std;

const int N=5005;

int c,T,n,d[N],sz[N],sn[N];
vector<int> e[N];

void dfs(int x,int fa){
	sz[x]=d[x]=1,sn[x]=0;

	for(int v:e[x])
		if(v!=fa){
			dfs(v,x);
			sz[x]+=sz[v];
			d[x]=max(d[x],d[v]+1);

			if(d[v]>d[sn[x]]) sn[x]=v;
		}
}

#define ll long long

const ll P=998244353;

inline ll Q(ll x,ll y=P-2,ll z=1){
	for(;y;y>>=1,x=x*x%P)
		(y&1)&&(z=z*x%P);

	return z;
}

ll f[N][N],g[N],h[N],ans,iv[N];

void DP(int x,int fa){
	memset(f[x],0,sizeof(f[x]));

	for(int v:e[x])
		if(v!=fa) DP(v,x);

	if(d[x]<2){
		f[x][1]=1;
		return ;
	}

	int i,j,t=0,l;
	ll w,k,p;
	memset(g,0,sizeof(g));
	g[0]=1;

	for(int v:e[x])
		if(v!=fa&&v!=sn[x]){
			for(i=0;i<=t+d[v];i++) h[i]=0;

			for(i=0;i<=t;i++)
				for(j=1;j<=d[v];j++)
					h[i+j]=(h[i+j]+g[i]*f[v][j])%P;

			t+=d[v];

			for(i=0;i<=t;i++) g[i]=h[i];
		}

	if(sn[x]){
		for(i=p=0;i<=t;i++)
			for(j=1;j<=d[sn[x]];j++){
				k=f[sn[x]][j]*g[i]%P*j%P*iv[i+j];
				f[x][j+1]=(f[x][j+1]+k)%P;
				p=(p+k)%P;
			}

		ans=(ans+(P+1-p)*sz[sn[x]])%P;

		for(i=0;i<=t+d[sn[x]];i++) h[i]=0;

		for(i=0;i<=t;i++)
			for(j=1;j<=d[sn[x]];j++)
				h[i+j]=(h[i+j]+g[i]*f[sn[x]][j])%P;

		t+=d[sn[x]];

		for(i=0;i<=t;i++) g[i]=h[i];
	}

	for(int v:e[x])
		if(v!=fa&&v!=sn[x]){
			for(i=0;i<=t;i++) h[i]=g[i];

			for(l=1;l<=d[v];l++)
				if(f[v][l]) break;

			if(l>d[v]){
				puts("???");
				exit(0);
			}

			w=Q(f[v][l]);

			for(i=l;i<=t;i++){
				for(j=l+1;j<=d[v]&&j<=i;j++)
					h[i]=(h[i]+P-h[i-j]*f[v][j]%P)%P;

				h[i-l]=h[i]*w%P;
			}
			
			for(i=p=0;i<=t-d[v];i++)
				for(j=1;j<=d[v];j++){
					k=f[v][j]*h[i]%P*j%P*iv[i+j];
					f[x][j+1]=(f[x][j+1]+k)%P;
					p=(p+k)%P;
				}

			ans=(ans+(P+1-p)*sz[v])%P;
		}

	// printf("%d %d : ",x,sn[x]);

	// for(i=0;i<=d[x];i++) printf("%lld%c",f[x][i]," \n"[i==d[x]]);
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	int i,u,v;
	scanf("%d%d",&c,&T);

	for(i=1;i<N;i++) iv[i]=Q(i);

	while(T--){
		scanf("%d",&n);

		for(i=1;i<=n;i++) e[i].clear();

		for(i=1;i<n;i++){
			scanf("%d%d",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}

		ans=0;
		dfs(1,0);
		DP(1,0);
		printf("%lld\n",(ans%P+P)%P);
	}

	return 0;
}