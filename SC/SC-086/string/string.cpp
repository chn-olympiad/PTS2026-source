#include<bits/stdc++.h>
#define ll long long
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define dep(i,r,l) for(int i=(r);i>=(l);--i)
#define pii piar<int,int>
using namespace std;
const int N=500+5;

int n,k;
bool a[N];
int f[N],g[N],fa[N],D[N];

void solve(){
	cin>>n>>k;
	rep(i,1,n){
		char c;cin>>c;
		a[i]=c=='1';
	}
	if(n==1&&!a[1]&&k){cout<<"Impossible\n";return ;}
	k-=n*(n+1)/2-1;int res=n-1;
	if(k<0){cout<<"Impossible\n";return ;}
	rep(i,1,n) cout<<0;
	while(k>=3*(n-1)){cout<<0;k-=res;}
	if(k%res==0){while(k){cout<<0;k-=res;}}
	else{
		memset(g,0x3f,sizeof g);
		rep(i,1,n-1) f[i]=f[i-1]+i;
		g[0]=0;
		rep(i,1,n-1) rep(j,f[i],k) g[j]=min(g[j],g[j-f[i]]+1+i);
		int o=g[k];
		k-=res;
		memset(g,0x3f,sizeof g);
		g[0]=1;
		rep(i,1,n-1) rep(j,f[i],k) g[j]=min(g[j],g[j-f[i]]+1+i);
		if(o<=g[k]){
			k+=res;
			memset(g,0x3f,sizeof g);
			g[0]=0;
			rep(i,1,n-1) rep(j,f[i],k) if(g[j]>g[j-f[i]]+1+i) g[j]=g[j-f[i]]+1+i,fa[j]=j-f[i],D[j]=i;
			while(k){
				cout<<1;
				rep(i,1,D[k]) cout<<0;
				k=fa[k];
			}
		}else{
			memset(g,0x3f,sizeof g);
			cout<<0;
			g[0]=1;
			rep(i,1,n-1) rep(j,f[i],k) if(g[j]>g[j-f[i]]+1+i) g[j]=g[j-f[i]]+1+i,fa[j]=j-f[i],D[j]=i;
			while(k){
				cout<<1;
				rep(i,1,D[k]) cout<<0;
				k=fa[k];
			}
		}
	}
	cout<<'\n';
	
}

signed main(){
	std::ios::sync_with_stdio(false),cin.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;cin>>c>>T;
	while(T--) solve();
	return 0;
}
/*
考虑策略是在左右两边加数
*/
/*
00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010
00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010

*/