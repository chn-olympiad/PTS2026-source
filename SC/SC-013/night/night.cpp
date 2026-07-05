//night 5 1 1024
#include<bits/stdc++.h>
using namespace std;

const int N=255;

bool fl,v[N][N];
int sid,T,n,m;
int a[N],b[N],ls[N],rs[N];
bool f[N][N][2],g[N][N][N][2];

inline void dfs(int l,int r,int k){
	if(l<=r) return;
	if(f[l][r][k]) return;
	f[l][r][k]=1;
	if(k){
		dfs(l-1,r,0);
		dfs(l,r+2,0);
	}else{
		dfs(l,r+1,1);
		dfs(l-2,r,1);
	}
}

inline bool ck(int l,int r,int k){
	if((r-l+1)%3!=2) return 0;
	if((a[r]^a[l-1])==b[k]) return 1;
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>sid>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;++i){
			cin>>a[i];
		}
		int sb=0;
		for(int i=1;i<=m;++i){
			cin>>b[i];
			sb^=b[i];
		}
		for(int i=1;i<=n;++i){
			ls[i]=rs[i]=0;
			while(i+rs[i]<=n&&rs[i]+1<=m&&a[i+rs[i]]==b[rs[i]+1]) rs[i]++;
			while(i-ls[i]>=1&&m-ls[i]>=1&&a[i-ls[i]]==b[m-ls[i]]) ls[i]++;
		} 
		for(int i=1;i<=n;++i) a[i]^=a[i-1]; 
		if(a[n]!=sb){
			cout<<"No\n";
			continue;
		}
		if(m==1){
			cout<<"Yes\n";
			for(int i=1;i<n;++i) cout<<"1 ";
			cout<<"\n";
			continue;
		}
		for(int i=1;i<=n+1;++i){
			for(int j=1;j<i;++j){
				f[i][j][0]=f[i][j][1]=0;
			}
		}
		dfs(n+1,1,0);
		for(int i=1;i<=n+1;++i){
			for(int j=i-1;j<=n;++j){
				for(int k=1;k<=m;++k) g[i][j][k][0]=g[i][j][k][1]=0;
			}
		}
		for(int i=0;i<=n;++i) g[i+1][i][m+1][1]=1;
		for(int i=0;i<=n;++i) g[i+1][i][0][0]=1;
		for(int j=m;j;--j){
			for(int l=1;l<=n;++l){
				for(int r=l;r<=n;++r){
					for(int k=l;k<=r;++k){
						if(ck(l,k,j)&&g[k+1][r][j+1][1]) g[l][r][j][1]=1;
					}
				}
			}
		}
		for(int j=1;j<=m;++j){
			for(int l=1;l<=n;++l){
				for(int r=l;r<=n;++r){
					for(int k=l;k<=r;++k){
						if(ck(k,r,j)&&g[l][k-1][j-1][0]) g[l][r][j][0]=1;
					}
				}
			}
		}
		fl=0;
		for(int l=1;l<=n;++l){
			for(int r=l;r<=n;++r){
				for(int k=l-1;k<=r+1;++k){
					if(m-(k-l+1)>=0&&f[r+1][l-1][0]&&g[k][r][m-(k-l+1)][0]&&ls[k-1]>=(k-l)) fl=1;
					if((r-k+2)>=0&&f[r+1][l-1][1]&&g[l][k][(r-k+2)][1]&&rs[k+1]>=(r-k)) fl=1;
				}
			}
		}
		if(fl){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;++i) cout<<"1 ";
			cout<<"\n";
		}else cout<<"No\n";
	}
	return 0;
}