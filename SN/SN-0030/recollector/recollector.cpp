//SN-0030  xiantieyizhongbinhegaojizhongxue lixinheng 
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5e3+10;
const int mod=998244353;
int power(int x,int p){
	int ret=1;
	while(p){
		if(p&1) ret=ret*x%mod;
		x=x*x%mod;
		p>>=1;
	}
	return ret;
}
int chu(int b,int a){
	return power(a,mod-2)*b%mod;
}
int n;
vector<int >e[N];
vector<int >len[N];
vector<int >son[N];
int siz[N];
int pf[N][N];
int f[N];
void dfs_init(int x,int fa){
//	cout<<x<<": ";
//	for(int y:e[x]){
//		if(y==fa) continue;
//		cout<<y<<' ';
//	}
//	cout<<'\n';
	siz[x]=1;
	for(int y:e[x]){
		if(y==fa) continue;
		dfs_init(y,x);
		siz[x]+=siz[y];
		son[x].push_back(y);
	}
}
vector<int >a;
void work(int fa,int id,int p,int sum){
	if(id==(int)son[fa].size()){
		int facsum=chu(1,sum);
		for(int i=0;i<(int)son[fa].size();i++){
			if(pf[fa][a[i]+1]==0){
				len[fa].push_back(a[i]+1);
			}
			int plu=p*a[i]%mod*facsum%mod;
			pf[fa][a[i]+1]=(pf[fa][a[i]+1]+plu)%mod;
			f[son[fa][i]]=(f[son[fa][i]]+plu)%mod;
		}
		return ;
	}
	int x=son[fa][id];
	for(int l:len[x]){
		p=p*pf[x][l]%mod;
		sum=(sum+l)%mod;
		a.push_back(l);
		work(fa,id+1,p,sum);
		sum=(sum-l+mod)%mod;
		p=chu(p,pf[x][l]);
		a.pop_back();
	}
}
void dfs(int x,int fa){
	int sonnum=0;
	for(int y:son[x]){
//		if(y==fa) continue;
		dfs(y,x);
		sonnum++;
	}
	if(sonnum==0){
		pf[x][1]=1;
		len[x].push_back(1);
		return ;
	}
	a.clear();
	work(x,0,1,0);
}
void solve(){
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs_init(1,0);
//	for(int i=1;i<=n;i++) cout<<i<<' '<<siz[i]<<'\n';
	dfs(1,0);
//	for(int i=1;i<=n;i++){
//		cout<<i<<'\n';
//		for(int l:len[i]){
//			cout<<l<<":"<<pf[i][l]<<' ';
//		}
//		cout<<'\n';
//	}
//	for(int i=1;i<=n;i++) cout<<i<<":"<<f[i]<<'\n'; 
//	for(int i=2;i<=n;i++){
//		cout<<i<<":"<<(1+mod-f[i])<<' '<<siz[i]<<'\n';
//	}
	int ans=0;
	for(int i=2;i<=n;i++) ans=(ans+(1+mod-f[i])%mod*siz[i]%mod)%mod;
	cout<<ans<<'\n';
}
void Clear(){
	for(int i=1;i<=n;i++) e[i].clear(),son[i].clear();
	for(int i=1;i<=n;i++) f[i]=0,siz[i]=0;
	for(int i=1;i<=n;i++){
		for(int l:len[i]){
			pf[i][l]=0;
		}
		len[i].clear();
	}
}
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	int fst;
	int Case,T;
	cin>>Case>>T;
	while(T--){
//		fst=clock();
		solve();
		Clear();
//		cout<<"tim:"<<' '<<clock()-fst<<'\n';
	}
//	cout<<(sizeof(e)+sizeof(son)+sizeof(f)+sizeof(siz)+sizeof(pf)+sizeof(len))*1.0/1024.0/1024.0<<'\n';
	return 0;
}
/*






*/
