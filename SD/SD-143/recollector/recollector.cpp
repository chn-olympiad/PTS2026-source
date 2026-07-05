#include<bits/stdc++.h>
#define fst first
#define snd second
using namespace std;
typedef long long ll;
ll R(){
    ll w=0,f=1;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-') f=-f;c=getchar();}
    while(c>='0'&&c<='9'){w=w*10-'0'+c;c=getchar();}
    return w*f;
}
void W(ll x){
    if(x<0) putchar('-'),x=-x;
    if(x>9) W(x/10);
    putchar('0'+x%10);
}
int const N=5000+10,MOD=998244353;
int add(int x,int y){return -MOD+x+y>=0?-MOD+x+y:x+y;}
int f[N][N],mxl[N],sl[N],pre[N][N],suf[N][N],pm[N],sm[N],a[N],ans=0;
int inv[N],sz[N],_=0;
vector<int> vt[N];
void dfs(int u,int fa){
	mxl[u]=1,sz[u]=1;
	if(vt[u].size()==1&&u!=1){
		f[u][1]=1;
		return;
	}
	int m=0;
	for(auto v:vt[u]){
		if(v==fa) continue;
		dfs(v,u);
		mxl[u]=max(mxl[u],mxl[v]+1),sz[u]+=sz[v];
	}
	for(auto v:vt[u]){
		if(v==fa) continue;
		a[++m]=v;
	}
	sm[m+1]=pm[0]=0;
	pre[0][0]=suf[m+1][0]=1;
	for(int i=1;i<=m;i++){
		int v=a[i];
		pm[i]=pm[i-1]+mxl[v];
		for(int j=0;j<=pm[i-1];j++){
			for(int k=1;k<=mxl[v];k++){
				pre[i][k+j]=add(pre[i][k+j],1ll*pre[i-1][j]*f[v][k]%MOD);
			}
		}
	}
	for(int i=m;i>=1;i--){
		int v=a[i];
		sm[i]=sm[i+1]+mxl[v];
		for(int j=0;j<=sm[i+1];j++){
			if(suf[i+1][j]==0) continue;
			for(int k=1;k<=mxl[v];k++){
				if(f[v][k]==0) continue;
				int w=1ll*suf[i+1][j]*f[v][k]%MOD;
				suf[i][k+j]=add(suf[i][k+j],w);
				for(int h=0;h<=pm[i-1];h++){
//					++_;
					int x=1ll*k*inv[j+h+k]%MOD*w%MOD*pre[i-1][h]%MOD;
					ans=add(ans,1ll*x*(sz[u]-sz[v]-1)%MOD);
					f[u][k+1]=add(f[u][k+1],x);
				}
			}
		}
	}
	for(int i=1;i<=m;i++){
		int v=a[i];
		pm[i]=pm[i-1]+mxl[v];
		for(int j=0;j<=pm[i];j++) pre[i][j]=0;
		for(int j=0;j<=sm[i];j++) suf[i][j]=0;
	}
	pre[0][0]=suf[m+1][0]=0;
//	printf("u=%d\n",u);
//	for(int i=1;i<=mxl[u];i++){
//		printf("i=%d f=%d\n",i,f[u][i]);
//	} 
}
int ksm(int a,int b){
	int c=1;
	for(;b;b>>=1,a=1ll*a*a%MOD){
		if(b&1) c=1ll*c*a%MOD;
	}
	return c;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	clock_t Tst=clock();
	inv[0]=1;
	for(int i=1;i<=5000;i++) inv[i]=ksm(i,MOD-2);
	int id=R(),T=R();
	while(T--){
		int n=R();ans=0;
		for(int i=1;i<n;i++){
			int u=R(),v=R();
			vt[u].push_back(v);
			vt[v].push_back(u);
//			printf("====%d %d\n",u,v);
		}
		dfs(1,0);
		for(int i=1;i<=n;i++){
			vector<int> ().swap(vt[i]);
			for(int j=0;j<=mxl[i];j++) f[i][j]=0;
		}
		printf("%d\n",ans);
	}
//	clock_t Ted=clock();
//	cerr<<(double)(Ted-Tst)/CLOCKS_PER_SEC<<endl;
//	cerr<<_<<endl;
    return 0;
}
/*
0 1
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12

0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
