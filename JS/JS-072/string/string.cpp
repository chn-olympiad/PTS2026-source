#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=2e3+5,MAXM=4e3+5;
bool st;
int o;
int n,K;
int a[MAXN],val[MAXM];
int mp[MAXM*MAXN];
vector<int> vec,ans;
int dp[MAXN][MAXM][2];
pair<pair<int,int>,int> lst[MAXN][MAXM][2];
int res[MAXN];
bool ok(){
	bool ok2=0;
	for(int i=0;i+n-1<vec.size();i++){
		bool ok1=1;
		for(int j=i;j<=i+n-1;j++){
			if(vec[j]!=a[j-i+1]){
				ok1=0;
				break;
			}
		}
		ok2|=ok1;
	}
	if(!ok2){
		return 0;
	}
	int cnt=0;
	for(int i=0;i<vec.size();i++){
		int now=1,ok1=0;
		for(int j=i;j<vec.size();j++){
			if(cnt>K){
				return 0;
			}
			if(vec[j]<a[now]){
				ok1=1;
			}else if(!ok1&&vec[j]>a[now]||!ok1&&now==n){
				break;
			}
			cnt++;
			now++;
		}
	}
	return cnt==K;
}
void dfs(int x){
	if(x==16){
		return ;
	}
	if(ok()&&vec.size()<ans.size()){
		ans=vec;
		// return ;
	}
	vec.push_back(0);
	dfs(x+1);
	vec.pop_back();	
	vec.push_back(1);
	dfs(x+1);
	vec.pop_back();
}
int calc(int x){
	// cout<<x<<"\n";
	if(val[x]){
		return val[x];
	}
	int ret=0;
	for(int i=1;i<=x;i++){
		ret+=min(x-i+1,n-1);
	}
	// cout<<x<<" "<<ret<<"\n";
	val[x]=ret;
	mp[ret]=x;
	return ret;
}
void solve(){
	cin>>n>>K;
	for(int i=1;i<=n;i++){
		char x;
		cin>>x;
		a[i]=x-'0';
	}
	memset(val,0,sizeof(val));
	memset(mp,0,sizeof(mp));
	// cout<<calc(402)<<"\n";
	if(1<=o&&o<=3){
		// return ;
		ans.clear();
		for(int i=1;i<=16;i++){
			ans.push_back(0);
		}
		dfs(1);
		if(ans.size()==16){
			cout<<"Impossible\n";
		}else{
			for(int i=0;i<ans.size();i++){
				cout<<ans[i];
			}
			cout<<"\n";
		}
	}else{
		if(K<n*(n+1)/2-1){
			cout<<"Impossible\n";
			return ;
		}
		memset(dp,0x3f,sizeof(dp));
		dp[0][0][0]=0;
		int cur=1;
		// return ;
		for(int i=1;i<MAXN;i++){
			for(int j=0;j<=K;j++){
				// continue;
				if(dp[i][j][0]>dp[i-1][j][0]){
					dp[i][j][0]=dp[i-1][j][0];
					lst[i][j][0]={{i-1,j},0};
				}
				if(dp[i][j][1]>dp[i-1][j][1]){
					dp[i][j][1]=dp[i-1][j][1];
					lst[i][j][1]={{i-1,j},1};
				}
				// continue;
				if(j>=calc(i)){
					if(dp[i][j][i>=n]>dp[i-1][j-calc(i)][0]+i+1){
						dp[i][j][i>=n]=dp[i-1][j-calc(i)][0]+i+1;
						lst[i][j][i>=n]={{i-1,j-calc(i)},0};
					}
					if(dp[i][j][i>=n]>dp[i-1][j-calc(i)][1]+i+1){
						dp[i][j][i>=n]=dp[i-1][j-calc(i)][1]+i+1;
						lst[i][j][i>=n]={{i-1,j-calc(i)},1};
					}
				}
			}
		}
		// return ;
		pair<int,int> pos={1e9,1e9};
		for(int i=1;i<MAXN;i++){
			if(dp[i][K][1]<1e9){
				pos=min(pos,{dp[i][K][1],i});
			}
		}
		// return ;
		if(pos.first>1e8){
			cout<<"Impossible\n";
			return ;
		}
		int k=pos.second;
		// cout<<k<<"\n";
		vector<int> ans;
		pair<pair<int,int>,int> now={{k,K},1};
		while(now.first.first){
			// cout<<now.first.first<<" "<<now.first.second<<" "<<now.second<<"\n";
			ans.push_back(now.first.second-lst[now.first.first][now.first.second][now.second].first.second);
			now=lst[now.first.first][now.first.second][now.second];
		}
		// return ;
		vector<int> res;
		for(int i=0;i<ans.size();i++){
			if(ans[i]){
				ans[i]=mp[ans[i]];
				// cout<<ans[i]<<" "<<calc(ans[i])<<"\n";
				while(ans[i]--){
					res.push_back(0);
				}
				res.push_back(1);
			}
		}
		for(int i=0;i<res.size();i++){
			if(res[i]&&i+1==res.size()){
				continue;
			}
			cout<<res[i];
		}
		cout<<"\n";
	}
}
bool ed;
signed main(){
	// cerr<<(&ed-&st)/1048576.0;
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t;
	cin>>o>>t;
	while(t--){
		solve();
	}
	return 0;
}