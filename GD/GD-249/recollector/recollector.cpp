#include<vector>
#include<iostream>
#define int long long
#define mod 998244353
using namespace std;
bool _st;
const int N=5005;
int c,t,n;
int dep[N],siz[N];
int f[N][N],pre[N][N],suf[N][N],g[N],anu[N],an;
int ini[N];
vector<int> edges[N];
bool _ed;
int qmi(int x,int y=mod-2,int an=1){
	while(y){
		if(y&1) an=an*x%mod;
		x=x*x%mod,y>>=1;
	}
	return an;
}
void solve1(){cout<<0<<endl;}
void dfs(int x,int fa){
	dep[x]=1;
	for(int l:edges[x]){
		if(l==fa) continue;dfs(l,x);
		dep[x]=max(dep[x],dep[l]+1);
		siz[x]+=dep[l];
	}
}
void dfs2(int x,int fa){
	vector<int> son;
	for(int l:edges[x])
		if(l!=fa) dfs2(l,x),son.push_back(l);
	int k=son.size();
	if(!k){
		f[x][1]=1;
		return;
	}
	for(int i=0;i<=n;i++) pre[0][i]=0;
	pre[0][0]=1;
	for(int i=1;i<=k;i++){
		int l=son[i-1];
		for(int h=0;h<=siz[x];h++){
			pre[i][h]=0;
			for(int j=0;j<=dep[l]&&j<=h;j++){
				pre[i][h]=(pre[i][h]+pre[i-1][h-j]*f[l][j])%mod;
			}
		}
	}
	for(int i=0;i<=n;i++) suf[k+1][i]=0;
	suf[k+1][0]=1;
	for(int i=k;i>=1;i--){
		int l=son[i-1];
		for(int h=0;h<=siz[x];h++){
			suf[i][h]=0;
			for(int j=0;j<=dep[l]&&j<=h;j++){
				suf[i][h]=(suf[i][h]+suf[i+1][h-j]*f[l][j])%mod;
			}
		}
	}
	for(int i=1;i<=k;i++){
		int l=son[i-1];
		for(int j=0;j<=n;j++) g[j]=0;	
		for(int j=0;j<=siz[x];j++){
			for(int k=0;j+k<=siz[x];k++){
				g[j+k]=(g[j+k]+pre[i-1][j]*suf[i+1][k])%mod;
			}
		}
		for(int t=0;t<=dep[x];t++){
			for(int s=0;s<=siz[x];s++){
				f[x][t+1]=(f[x][t+1]+f[l][t]*g[s]%mod*t%mod*ini[t+s])%mod;
				anu[l]=(anu[l]+f[l][t]*g[s]%mod*t%mod*ini[t+s])%mod;
			}
		}
	}
}
void dfs3(int x,int fa){
	siz[x]=1;
	for(int l:edges[x]) if(l!=fa) dfs3(l,x),siz[x]+=siz[l];
}
void solve2(){
	an=0;
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			f[i][j]=pre[i][j]=suf[i][j]=g[j]=anu[i]=0;
	dfs(1,0);dfs2(1,0);dfs3(1,0);
	for(int i=1;i<=n;i++) an+=(1-anu[i])*siz[i]%mod;
	an-=n;
	cout<<(an%mod+mod)%mod<<'\n'; 
//	for(int i=1;i<=n;i++,cout<<endl) cout<<anu[i]*siz[i]%mod<<" ";
}
void solve(){
	cin>>n;int f,l;
	for(int i=1;i<=n;i++) edges[i].clear();
	for(int i=1;i<n;i++){
		cin>>f>>l;
		edges[f].push_back(l);
		edges[l].push_back(f);
	}
	for(int i=1;i<=n;i++) ini[i]=qmi(i);
	if(c==6||c==7) solve1();
	else solve2();
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;while(t--) solve();
	cerr<<(&_ed-&_st)/1048576.00<<endl;
}
/*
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
