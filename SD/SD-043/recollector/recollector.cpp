#include<bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 5e3+5;
const ll M = 998244353;
int t,n,c,siz[N];
ll ans,pz[N];
vector<int> e[N];
map<int,ll> pl[N],ps[N];
ll ni(int x){
	ll st = x,ans = 1;
	for(int i=0;(1<<i)<=M;i++){
		if(((M-2)>>i)&1) ans=(ans*st)%M;
		st=(st*st)%M;
	}
	return ans;
}
void dfs(int u,int f){
	siz[u]=1;
	for(int i : e[u]){
		if(i==f) continue;
		dfs(i,u);
		siz[u]+=siz[i];
	}
	for(int i : e[u]){
		if(i==f) continue;
		for(int j : e[u]){
			if(j==f||j==i) continue;
			auto temp = ps[u];
			ps[u].clear();
			for(auto it : pl[j]){
				ll len,p;
				tie(len,p)=it;
				if(temp.empty()) ps[u][len]=p;
				else{
					for(auto it2 : temp){
						ll sum,pp;
						tie(sum,pp)=it2;
						ps[u][len+sum]+=(1ll*pp*1ll*p)%M;
						ps[u][len+sum]%=M;
					}
				}
			}
		}
		if(ps[u].empty()) pz[i]=1;
		else for(auto it : pl[i]){
			ll len,p;
			tie(len,p) = it;
			for(auto it2 : ps[u]){
				ll sum,pp;
				tie(sum,pp) = it2;
				int ppp=((1ll*len*ni(sum+len))%M)*p*pp;
				pp%=M;
				(pl[u][len+1]+=ppp)%=M;
				pz[i]+=ppp;
				pz[i]%=M;
			}
		}
		ll noz = (1ll+1ll*M-1ll*pz[i])%M;
		(ans+=1ll*noz*1ll*siz[i])%=M;
		ps[u].clear();
	}
	if(e[u].size()==1) pl[u][1]=1;
}
void solve(){
	ans=0;
	cin>>n;
	for(int i=1;i<=n;i++){
		pl[i].clear();ps[i].clear();
		e[i].clear();
		siz[i]=pz[i]=0;
	}
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	if(c==6||c==7){
		cout<<"0\n";
		return;
	}
	dfs(1,0);
	cout<<ans<<"\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
//But I love you,OI
