#include <bits/stdc++.h>
#define pb push_back
#define eb emplace_back
using namespace std;
using ll= long long;
using ull= unsigned long long;
const int N=505,H=N<<2,inf=1000000000,mod=1000000007;
int n,m,a[N],b[N];
vector<int> stk;
bool ok;
ull hsh(deque<int>& dq) {
	ull ret=0;
	vector<int> stk;
	while(dq.size()) {
		stk.pb(dq.front());
		ret=ret*mod+stk.back();
		dq.pop_front();
	}
	for(int& i: stk)
		dq.pb(i);
	return ret;
}
//set<ull> bst;
void dfs(deque<int>& dq) {
	if(ok) return;
//	ull ha=hsh(dq);
//	if(bst.find(ha)!=bst.end()) return;
//	bst.insert(ha);
	if(dq.size()==m) {
		vector<int> rbs;
		while(dq.size()) {
			rbs.pb(dq.front());
			dq.pop_front();
		}
		bool no=0;
		for(int i=1;i<=m;i++)
			if(rbs[i-1]!=b[i]) {
				no=1;
				break;
			}
		if(no) {
			for(int& i: rbs)
				dq.pb(i);
			return;
		}
		ok=1;
		cout<<"Yes\n";
		for(int& i: stk) cout<<i<<' ';
		cout<<'\n';
		return;
	}
	int ta=dq.front(); dq.pop_front();
	int tb=dq.front(); dq.pop_front();
	dq.pb(ta^tb); stk.pb(1);
	dfs(dq);
	dq.pop_back(); stk.pop_back();
	dq.push_front(tb);
	dq.push_front(ta);
	ta=dq.back(); dq.pop_back();
	tb=dq.back(); dq.pop_back();
	dq.push_front(ta^tb); stk.pb(2);
	dfs(dq);
	dq.pop_front(); stk.pop_back();
	dq.pb(tb);
	dq.pb(ta);
}
void solve() {
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	deque<int> dq;
	for(int i=1;i<=n;i++) dq.pb(a[i]);
	ok=0;
//	bst.clear();
	dfs(dq);
	if(!ok) cout<<"No\n";
}
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	int c,t;
	cin>>c>>t;
	while(t--)
		solve();
	return 0;
}

