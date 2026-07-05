#include<bits/stdc++.h>
using namespace std;
#define int long long
#define psb push_back
const int N=260;
int C,T,n,m,fl,a[N],b[N],c[N];
bool f[N][N][N],g[N][N][N];
bool chk(int l,int r){
	for(int i=1;i<=m;++i)
		if(b[i]!=a[i+l-1]) return 0;
	return 1;
}
bool dfs(int x,int l,int r){
	if(x>n-m){
		if(chk(l,r)){
			cout<<"Yes\n";
			for(int i=1;i<x;++i) cout<<c[i]<<' ';
			cout<<'\n';
			return 1;
		}
		return 0;
	}
	int y;
	y=a[r+1],a[r+1]=a[l]^a[l+1],c[x]=1;
	if(dfs(x+1,l+2,r+1)) return 1;
	a[r+1]=y;
	y=a[l-1],a[l-1]=a[r]^a[r-1],c[x]=2;
	if(dfs(x+1,l-1,r-2)) return 1;
	a[l-1]=y;
	return 0;
}
void cal(){
	fl=0;
	if(!dfs(1,n+1,n+n)) cout<<"No\n";
}
void init(){
	f[2][1][1]=1;
	for(int m=3;m<=n;++m) for(int l=1;l<=m;++l) for(int r=1;r<=m;++r){
		bool &x=f[m][l][r],&y=g[m][l][r];
		auto F=f[m-1]; x=0;
		if(l<=r){
			if(2<l&&F[l-2][r-2]) x=1,y=0;
			else if(l==1&&2<r&&F[m-1][r-2]) x=1,y=0;
			else if(l==1&&r==2&&F[m-1][m-1]) x=1,y=0;
			else if(r<m-1&&F[l+1][r+1]) x=1,y=1;
			else if(l<m-1&&r==m&&F[l+1][1]) x=1,y=1;
			else if(l==m-1&&r==m&&F[1][1]) x=1,y=1;
		}
		else{
			if(2<r&&F[l-2][r-2]) x=1,y=0;
			else if(r==2&&F[l-2][m-1]) x=1,y=0;
			else if(l<m-1&&F[l+1][r+1]) x=1,y=1;
			else if(l==m-1&&F[1][r+1]) x=1,y=1;
		}
	}
}
void cal2(){
	for(int l=1;l<=n;++l) for(int r=1;r<=n;++r)
		if((a[l-1]^a[r]^(l<=r?0:a[n]))==b[1]&&f[n][l][r]){
			cout<<"Yes\n";
			while(n>2){
				cout<<g[n][l][r]+1<<' ';
				auto F=f[n-1];
				if(l<=r){
					if(2<l&&F[l-2][r-2]) l-=2,r-=2;
					else if(l==1&&2<r&&F[n-1][r-2]) l=n-1,r-=2;
					else if(l==1&&r==2&&F[n-1][n-1]) l=r=n-1;
					else if(r<n-1&&F[l+1][r+1]) ++l,++r;
					else if(l<n-1&&r==n&&F[l+1][1]) ++l,r=1;
					else if(l==n-1&&r==n&&F[1][1]) l=r=1;
				}
				else{
					if(2<r&&F[l-2][r-2]) l-=2,r-=2;
					else if(r==2&&F[l-2][n-1]) l-=2,r=n-1;
					else if(l<n-1&&F[l+1][r+1]) ++l,++r;
					else if(l==n-1&&F[1][r+1]) l=1,++r;
				}
				--n;
			}
			cout<<'\n';
			return;
		}
	cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0),cout.tie(0);
	cin>>C>>T;
	if(C<=2){
		while(T--){
			cin>>n>>m;
			for(int i=n+1;i<=n+n;++i) cin>>a[i];
			for(int i=1;i<=m;++i) cin>>b[i];
			cal();
		}
	}
	else{
		while(T--){
			cin>>n>>m;
			int sa=0,sb=0;
			for(int i=1;i<=n;++i) cin>>a[i],sa^=a[i];
			for(int i=1;i<=m;++i) cin>>b[i],sb^=b[i];
			if(sa==sb){
				if(m==1){
					for(int i=1;i<=n;++i) b[1]^=a[i];
					if(b[1]) cout<<"No\n";
					else{
						cout<<"Yes\n";
						for(int i=1;i<n;++i) cout<<"1 ";
						cout<<'\n';
					}
				}
				else{
					init();
					for(int i=1;i<=n;++i) a[i]^=a[i-1];
					cal2();
				}
			}
			else cout<<"No\n";
		}
	}
	return 0;
}
