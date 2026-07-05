#include<bits/stdc++.h>
using namespace std;
const int N = 5e3+5;
const int MOD = 998244353;
vector<int> edg[N];
unordered_map<int,long long> mp[N];
long long ans[N];
int siz[N],ch[N],chs[N];
pair<long long,long long> kgcd(long long a,long long b){
	if(b==0) return make_pair(1,0);
	auto ans = kgcd(b,a%b);
	return make_pair(ans.second,ans.first-a/b*ans.second);
}
long long inv(long long a){
	long long ans = kgcd(a,MOD).first;
	if(ans<0) ans-=(ans/MOD-1)*MOD;
	return ans%MOD;
}
void dfs(int now,int fa){
	siz[now] = 1;
	for(auto& i : edg[now]){
		if(i==fa) continue;
		dfs(i,now);
		(ans[now]+=ans[i])%=MOD;
		siz[now]+=siz[i];
	}
	if(edg[now].size()==1){
		mp[now][1] = 1;
		return;
	}
	function<void(int,int,long long)> df = [&](int tp,int cnt,long long p)->void{
		if(cnt==edg[now].size()){
			long long sm = 0;
			for(int i=1;i<tp;i++) sm+=ch[i];
			long long iv = inv(sm);
			for(int i=1;i<tp;i++){
				long long nowp = ch[i]*iv%MOD*p%MOD;
				(mp[now][ch[i]+1]+=nowp)%=MOD;
				(ans[now]+=(sm-ch[i])*iv%MOD*p%MOD*siz[chs[i]]%MOD)%=MOD;
			}
			return;
		}
		if(edg[now][cnt]==fa) df(tp,cnt+1,p);
		else{
			chs[tp] = edg[now][cnt];
			for(auto& i : mp[edg[now][cnt]]){
				ch[tp] = i.first;
				df(tp+1,cnt+1,p*i.second%MOD);
			}
		}
	};
	df(1,0,1);
//	cout<<now<<":\nans"<<ans[now]<<'\n';
//	for(auto& i : mp[now]){
//		cout<<i.first<<' '<<i.second<<'\n';
//	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n;
		cin>>n;
		for(int i=1;i<=n;i++){
			mp[i].clear();
			edg[i].clear();
			ans[i] = 0;
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			edg[u].emplace_back(v);
			edg[v].emplace_back(u);
		}
		dfs(1,0);
		cout<<ans[1]<<'\n';
	}
	
	return 0;
}
