#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t,n,k,cnt[3005][205],dp[3005],lst[100005];
string s;
bool checkB(){
	for(int i=0; i<n; i++) if(s[i]=='1') return false;
	return true;
}
bool vis[1000005],ans[1000005];
int mn=(int)1e18;
void help(int n){
	int sum=0,val=0;
	bool f=false;
	for(int l=1; l<=n; l++){
		string S="";
		for(int r=l; r<=n; r++){
			if(vis[r]==0) S+="0";else S+="1";
			if(S<s) sum++;
			if(S==s) f=true;
		}
	}
	if(sum!=k||mn<=n||f==false) return;
	mn=n;
	for(int i=1; i<=n; i++) ans[i]=vis[i];
	return;
}
void dfs(int cur){
	help(cur-1);
	if(cur>15) return;
	vis[cur]=true;dfs(cur+1);vis[cur]=false;dfs(cur+1);
	return;
}
void print(int N){
	int id=lst[N];
	if(N==cnt[id][n-1]){
		for(int i=1; i<=id; i++) cout<<0;
		return;
	}
	print(N-cnt[id][n-1]);
	cout<<1;
	for(int i=1; i<=id; i++) cout<<0;
	return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	for(int len=1; len<=3000; len++) for(int i=1; i<=200; i++){
		for(int j=1; j<=min(i,len); j++){
			cnt[len][i]+=(len-j+1);
			if(cnt[len][i]>3000) break;
		}
	}
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		if(checkB()==true){
			if(k<cnt[n][n-1]){cout<<"Impossible\n";continue;}
			memset(dp,0x3f,sizeof dp);
			for(int i=n; i<=3000; i++){
				if(cnt[i][n-1]>k) continue;
				dp[cnt[i][n-1]]=min(dp[cnt[i][n-1]],i);
				lst[cnt[i][n-1]]=i;
			}
			for(int i=0; i<=k; i++) for(int j=1; j<=3000; j++)
				if(cnt[j][n-1]+i<=k&&dp[cnt[j][n-1]+i]>dp[i]+j+1)
					lst[cnt[j][n-1]+i]=j,dp[cnt[j][n-1]+i]=min(dp[cnt[j][n-1]+i],dp[i]+j+1);
			if(dp[k]>(int)1e18) cout<<"Impossible\n";
			else print(k),cout<<'\n';
			continue;
		}
		mn=(int)1e18;
		dfs(1);
		if(mn==(int)1e18) cout<<"Impossible\n";
		else{
			for(int i=1; i<=mn; i++) cout<<ans[i];
			cout<<'\n';
		}
	}
	return 0;
}