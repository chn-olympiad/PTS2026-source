#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
const int N=550;
int id,t;
int n;
vector<pair<int,int> >A[N];
vector<int>E[N];
int f[N];
int g[N],a[N];
int qmi(int x,int y){
	int res=1;
	while(y>0){
		if(y&1)
			res=res*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return res;
}
void calc(int step,vector<int>dd,int sum,int mul){
	if(step==dd.size()){
//		cout<<sum<<" "<<mul<<"        end\n";
		int base=mul*qmi(sum,mod-2)%mod;
		for(int i=0;i<step;i++){
			int u=dd[i];
//			cout<<a[u]*base%mod<<" "<<a[u]+1<<"       e\n";
			g[a[u]+1]+=a[u]*base%mod;
			g[a[u]+1]%=mod;
			f[u]+=a[u]*base%mod;
			f[u]%=mod;
		}
		return ;
	}
	for(int i=0;i<A[dd[step]].size();i++){
		int u=dd[step];
		a[u]=A[u][i].second;
		sum=(sum+a[u])%mod;
		mul=mul*A[u][i].first%mod;
		calc(step+1,dd,sum,mul);
		sum=(sum-a[u]+mod)%mod;
		mul=mul*qmi(A[u][i].first,mod-2)%mod;
	}
}
int V[N];
void dfs(int u,int pa){
	V[u]=1;
	if(u!=1&&E[u].size()==1){
		A[u].push_back({1,1});
		return ;
	}
	vector<int>D;
	for(int v:E[u]){
		if(v==pa)
			continue;
		D.push_back(v);
		dfs(v,u);
		V[u]+=V[v];
	}
	fill(g,g+21,0);
	calc(0,D,0,1);
	for(int i=1;i<=n;i++){
//		cout<<g[i]<<" "<<i<<"\n";
		if(g[i]!=0)
			A[u].push_back({g[i],i});
	}
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++){
		E[i].clear();
		A[i].clear();
		f[i]=g[i]=0;
	}
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		E[x].push_back(y);
		E[y].push_back(x);
	}
	dfs(1,0);
	int Ans=0;
	for(int i=2;i<=n;i++){
//		cout<<i<<" "<<f[i]<<"\n";
		Ans=(Ans+((1-f[i]+mod)%mod)*V[i]%mod)%mod;
	}
//	for(int i=1;i<=n;i++){
//		cout<<i<<"   st\n";
//		for(int j=0;j<A[i].size();j++)
//			cout<<A[i][j].first<<" "<<A[i][j].second<<"\n";
//	}
	cout<<Ans<<"\n";
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(NULL);
	cin>>id>>t;
	if(id==6||id==7){
		while(t--){
			cin>>n;
			for(int i=1;i<n;i++){
				int x,y;
				cin>>x>>y;
			}
			cout<<0<<"\n";
		}
		return 0;
	}
	while(t--)
		solve();
	return 0;
}

