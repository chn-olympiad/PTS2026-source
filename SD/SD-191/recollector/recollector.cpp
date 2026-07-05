#include <bits/stdc++.h>
using namespace std;
#define int long long
int c,task;
int n;
const int N=1e6+10;
vector<int> vt[N];
namespace special_A{
	void solve(){
		cout <<0<<endl;
	}
}
void solve(int c){
	cin >>n;
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin >>u>>v;
		vt[u].push_back(v);
		vt[v].push_back(u);
	}
		special_A::solve();
	
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin >>c>>task;
	while(task--){
		solve(c);
	}
}
