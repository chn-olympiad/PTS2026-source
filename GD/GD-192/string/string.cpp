#include <bits/stdc++.h>
#define MAXN 
using ll = long long;
using namespace std;
int n,k;
string s;
void solveB(){
	//cerr<<"ARR with "<<n*(n+1)/2-1<<"\n";
	if(n*(n+1)/2-1 > k || n==1){
		cout<<"Impossible\n";
		return;
	}
	vector<pair<int,int>> v; // weight, cost
	v.push_back({n-1,1});
	for(int w=1;w<n;w++){
		v.push_back({w*(w+1)/2, w+1});
	}
	int now = n*(n+1)/2-1;
	int ned = k-now;
	vector<vector<int>> dp(v.size(), vector<int>(ned+7,0x3f3f3f3f));
	vector<vector<int>> frm(v.size(), vector<int>(ned+7,0));
	dp[0][0]=0;

	for(int i=1;i*(n-1)<=ned;i++){
		dp[0][i*(n-1)] = i;
		frm[0][i*(n-1)] = (i-1)*(n-1);
	}
	for(int i=1;i<(int)v.size();i++){
		for(int j=0;j<=ned;j++){
			dp[i][j] = dp[i-1][j]; frm[i][j] = -1;

			if(j>=v[i].first)
			if(dp[i][j] > dp[i][j-v[i].first]+v[i].second){
				dp[i][j] = dp[i][j-v[i].first]+v[i].second;
				frm[i][j] = j-v[i].first;
			}
		}
	}
	int x=(int)v.size()-1, y=ned;
	string ans;
	//cerr<<dp[x][y]<<"\n";
	while(x!=0 || y!=0){
		//cerr<<x<<" "<<y<<"\n";
		if(frm[x][y] == -1){
			x--; continue;
		}
		if(x==0){
			s+="0"; y = frm[x][y];
		}else{
			ans+="1";
			for(int i=1;i<v[x].second;i++)ans+="0";
			y = frm[x][y];
		}
	}
	cout<<s+ans<<"\n";
}
void solve(){
	cin>>n>>k>>s;
	bool subB = 1;
	for(char c : s){
		if(c!='0')subB=0;
	}
	if(subB)return solveB();
	for(int i=n;i<=15;i++){
		for(int S=0;S<(1<<i);S++){
			string t;
			for(int j=0;j<i;j++){
				if((S>>j)&1)t+="1";
				else t+="0";
			}
			if(t.find(s) == string::npos)continue;
			int cnt = 0;
			for(int L=0;L<i;L++){
				string q;
				for(int R=L;R<i;R++){
					q+=t[R];
					if(q<s) cnt++;
				}
			}
			if(cnt == k){
				cout<<t<<"\n";
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
int main(){
#ifndef SVK
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
#endif
	cin.tie(nullptr) -> sync_with_stdio(false);
	int c,T; cin>>c>>T;
	while(T--)solve();
	return 0;
}
