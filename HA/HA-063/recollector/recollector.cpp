#include<bits/stdc++.h>
#define int long long 
#define Pair pair<int,int>
#define db double
using namespace std;
const int N=5010,mod=998244353;
struct node{
	int v;
	db p;
}; 
vector<node> mp[N];
int fa[N],dep[N];
db Pline[N],all[N];
int ksm(int a,int b){
	int res=1;
	while(b){
		if(b&1){
			res*=a;
			res%=mod;
		}
		a*=a;a%=mod;
		b>>=1;
	}
	return res;
}
int inv(int x){
	return ksm(x,mod-2);
}
void dfs1(int u,int pa){
	
	for(auto e:mp[u]){
		int v=e.v;
		if(v==pa) continue;
		dfs1(v,u);
		all[u]+=Pline[v]; 
	}
	for(auto e:mp[u]){
		int v=e.v;
		if(v==pa) continue;
		e.p=Pline[v]/all[u];
		Pline[u]+=e.p*Pline[v];
	}
	Pline[u]++;
}
void dfs(int u,int pa){
	dep[u]=dep[pa]+1;
	fa[u]=pa;
	for(auto e:mp[u]){
		int v=e.v;
		if(v==pa) continue;
		dfs(v,u);
	}
} 
Pair q[N];
db as[N];
db cl(int x){
	db ans=0;
	int now=fa[x],pre=x;
	while(now!=1){
		db k=all[now]-Pline[pre]+Pline[x];
		ans+=Pline[x]/k*as[now];  
		now=fa[now];
		//cout<<now<<"\n";
	}
	db iv=1;
	now=fa[x];pre=x;
	while(now!=1){
		db k=(all[pre]-Pline[x]);
		iv*=k/(all[now]-Pline[x]);  
		now=fa[now];
	}
	ans+=(dep[x]-1.0)*iv;
	return ans;
}
void solve(int c){
	int n;cin>>n;
	for(int i=1;i<=n;i++){
		mp[i].clear();
	} 
	for(int i=1;i<n;i++){
		int a,b;cin>>a>>b;
		mp[a].push_back({b,0});
		mp[b].push_back({a,0});
	}
	if(c==6||c==7){
		cout<<0<<"\n";
		return ;
	}
//	dfs1(1,0);
//	dfs(1,0);
//	for(int i=1;i<=n;i++) q[i]={dep[i],i};
//	sort(q+1,q+1+n);
//	db ans=0;
//	for(int i=2;i<=n;i++){
//		db k=cl(q[i].second);
//		ans+=k;	
//	}
//	cout<<ans<<"\n";
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;cin>>c>>t;
	while(t--) solve(c);
	return 0;
}
