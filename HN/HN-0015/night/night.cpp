#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,T,n,m,a[1000005],b[1000005];
int vis[1000005];
int dq[1000005],head,tail;
bool f=false;
void help(){
	head=100,tail=99;
	for(int i=1; i<=n; i++) dq[++tail]=a[i];
	for(int i=1; i<=n-m; i++){
		if(vis[i]==1) dq[++tail]=dq[head]^dq[head+1],head+=2;
		else dq[--head]=dq[tail]^dq[tail-1],tail-=2;
	}
	for(int i=head; i<=tail; i++) if(dq[i]!=b[i-head+1]) return;
	cout<<"Yes\n";
	for(int i=1; i<=n-m; i++) cout<<vis[i]<<' ';
	cout<<'\n';f=true;
	return;
}
void dfs(int cur){
	if(f) return;
	if(cur>n-m){help();return;}
	vis[cur]=1;dfs(cur+1);vis[cur]=2;dfs(cur+1);
	return;
}
int dp[1005][1005];
vector<int> v;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	dp[1][0]=0,dp[1][1]=1;
	for(int len=1; len<=500; len++){
		for(int i=0; i<=len; i++){
			if(dp[len][i]==-1) continue;
			if(i-1>=0) dp[len+1][i-1]=dp[len][i];
			if(i+2<=len+1) dp[len+1][i+2]=dp[len][i];
		}
	}
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1; i<=n; i++) cin>>a[i];
		for(int i=1; i<=m; i++) cin>>b[i];
		if(n<=16&&m<=16){
			f=false;
			dfs(1);
			if(!f) cout<<"No\n";
			continue;
		}
		if(m==1){
			int ans=0;
			for(int i=1; i<=n; i++) ans^=a[i];
			if(ans!=b[1]) cout<<"No\n";
			else{
				cout<<"Yes\n";
				for(int i=1; i<n; i++) cout<<1<<' ';
				cout<<'\n';
			}
			continue;
		}
		int s1=0,s2=0;
		for(int i=1; i<=n; i++) s1^=a[i];
		for(int i=1; i<=m; i++) s2^=b[i];
		if(s1!=s2||(n-m)%3){cout<<"No\n";continue;}
		int nw=1,s=0,cnt=0;
		v.clear();
		for(int i=1; i<=n; i++){
			s^=a[i],cnt++;
			if(s==b[nw]&&cnt%3==1) nw++,v.push_back(cnt),s=cnt=0;
		}
		if(nw>=m+1){
			cout<<"Yes\n";
			for(int i=v.size()-1; i>=0; i--){
				
			}
			for(int i=1; i<=n-m; i++) cout<<"1 ";
			cout<<'\n';
		}
		else cout<<"No\n";
	}
	return 0;
}