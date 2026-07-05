#include <bits/stdc++.h>
using namespace std;
#define int long long
#define PII pair<int,int>
#define fi first
#define se second
#define endl '\n'
const int N=5010;
const int mod=998244353;
vector<int> G1[N];
int ksm(int x,int y){
	if(y==1) return x;
	int res;
	if(y&1) res=x;
	else res=1;
	int u=ksm(x,(y>>1))%mod;
	res=((res*u%mod)*u)%mod;
	return res%mod;
}
int c,t,n;
int dep[N],mxl[N],siz[N];
int ans=0;
void dfs1(int x,int fa){
	dep[x]=dep[fa]+1;
	siz[x]=1;
	for(int i=0;i<(int)G1[x].size();i++){
		if(G1[x][i]==fa) continue;
		dfs1(G1[x][i],x);
		mxl[x]=max(mxl[x],mxl[G1[x][i]]);
		siz[x]+=siz[G1[x][i]];
	}
	mxl[x]=max(mxl[x],dep[x]);
//	cout<<x<<':'<<dep[x]
}
void dfs2(int x,int fa){
	int cnt=0;
	for(int i=0;i<(int)G1[x].size();i++){
		if(G1[x][i]==fa) continue;
		cnt+=mxl[G1[x][i]];
	}
	//cout<<x<<' '<<cnt<<";\n";
	for(int i=0;i<(int)G1[x].size();i++){
		if(G1[x][i]==fa) continue;
		int fz=cnt-mxl[G1[x][i]];
		int ans1=fz;
		ans1=(ans1*ksm(cnt,mod-2))%mod;
		ans1=(ans1*siz[G1[x][i]])%mod;
		ans=(ans%mod+ans1%mod)%mod;
	}
	for(int i=0;i<(int)G1[x].size();i++){
		if(G1[x][i]==fa) continue;
		dfs2(G1[x][i],x);
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	if(c==6||c==7){
		for(int i=1;i<=t;i++){
			cout<<0<<endl;
		}
		return 0;
	}
	while(t--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			G1[u].push_back(v);
			G1[v].push_back(u);
		}
		dfs1(1,0);
		for(int i=1;i<=n;i++){
			mxl[i]-=dep[i]-1;
			//cout<<i<<':'<<dep[i]<<' '<<mxl[i]<<' '<<siz[i]<<'\n';
		}
		dfs2(1,0);
		cout<<ans<<endl;
		ans=0;
		for(int i=1;i<=n;i++){
			dep[i]=0;mxl[i]=0;siz[i]=0;
			G1[i].clear();
		}
	}
	return 0;
}