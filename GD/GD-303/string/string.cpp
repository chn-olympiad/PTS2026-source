#include <bits/stdc++.h>
#define pb push_back
#define eb emplace_back
using namespace std;
using ll= long long;
const int N=3005,H=N<<2,inf=1000000000,mod=1000000007;
int n,k;
string s,ans;
int dp[N][N];
pair<int,int> frm[N][N];
vector<int> g[N][N];
int cou(const string& t) {
	int cnt=0;
	for(int i=0;i<t.size();i++)
		for(int j=1;i+j<=t.size();j++)
			if(t.substr(i,j)<s)
				cnt++;
	return cnt;
}
bool chk(const string& t) {
	bool ss=0;
	for(int i=0;i+n<=t.size()&&!ss;i++)
		if(t.substr(i,n)==s) ss=1;
	if(!ss) return 0;
	return cou(t)==k;
}
queue<pair<int,int> > q;
void solve456() {
	for(int i=0;i<N;i++)
		for(int j=0;j<=k;j++) {
			g[i][j].clear(),dp[i][j]=inf;
			frm[i][j]=make_pair(-1,-1);
		}
	while(q.size()) q.pop();
	dp[n][cou(s)]=0;
	q.emplace(n,cou(s));
	int tfi=-1,tse=k;
	while(q.size()) {
		const int i=q.front().first,j=q.front().second; q.pop();
		if(dp[0][j]==inf) {
			dp[0][j]=dp[i][j]+1;
			frm[0][j]=make_pair(i,j);
			q.emplace(0,j);
		}
		if(j+min(n-1,i+1)>k) continue;
		if(dp[i+1][j+min(n-1,i+1)]==inf) {
			dp[i+1][j+min(n-1,i+1)]=dp[i][j]+1;
			frm[i+1][j+min(n-1,i+1)]=make_pair(i,j);
			q.emplace(i+1,j+min(n-1,i+1));
			if(j+min(n-1,i+1)==k) {
				tfi=i+1;
				break;
			}
		}
	}
	if(tfi==-1) {
		cout<<"Impossible\n";
		return;
	}
	string out="";
	while(tfi>=0) {
		if(!tfi) out+="1";
		else out+="0";
		const pair<int,int>& pii=frm[tfi][tse];
		tfi=pii.first,tse=pii.second;
	}
	reverse(out.begin(),out.end());
	cout<<s<<out<<'\n';
}
bool ok;
void dfs1(int u,string now) {
	if(ok||u>15) return;
	if(chk(now)) {
		ok=1,ans=now;
		return;
	}
	dfs1(u+1,now+"0");
	dfs1(u+1,now+"1");
}
int C;
void solve() {
	cin>>n>>k>>s;
	if(s=="0") {
		if(k==0) cout<<"0\n";
		else cout<<"Impossible\n";
		return;
	}
	if(cou(s)>k) {
		cout<<"Impossible\n";
		return;
	}
	if(C<=3) {
		ok=0;
		dfs1(0,"");
		if(ok) cout<<ans<<'\n';
		else cout<<"Impossible\n";
		return;
	}
	if(C<=6) {
		solve456();
		return;
	}
	cout<<"Impossible\n";
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	int t;
	cin>>C>>t;
	while(t--) solve();
	return 0;
}

