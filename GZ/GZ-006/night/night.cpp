#include <bits/stdc++.h>
#define int long long
#define PII pair<int,int>
#define upp(a,x,y) for(int a=x;a<=y;a++)
#define dww(a,x,y) for(int a=x;a>=y;a--)
#define pb push_back
#define endl '\n'
using namespace std;
const int N=300;
int cid,n,m;
int a[N],b[N];
vector<int> ops;
bool flag;
void dfs(vector<int> vec) {
	if(flag) return;
	if(vec.size()==m) {
		upp(i,0,m-1) if(vec[i]!=b[i+1]) return;
		flag=1;
		return;
	} 
	vector<int> tmp;
	upp(i,2,(int)vec.size()-1) {
		tmp.pb(vec[i]);
	}
	tmp.pb((vec[0]^vec[1]));
	ops.pb(1);
	dfs(tmp);
	if(flag) return;
	ops.pop_back();
	tmp.clear();
	tmp.pb((vec[vec.size()-1]^vec[vec.size()-2]));
	upp(i,0,(int)vec.size()-3) {
		tmp.pb(vec[i]);
	}
	ops.pb(2);
	dfs(tmp);
	if(flag) return;
	ops.pop_back();
}
void solve() {
	cin>>n>>m;
	upp(i,1,n) cin>>a[i];
	upp(i,1,m) cin>>b[i];
	ops.clear();
	flag=0;
	if(cid==3) {
		int sum=0;
		upp(i,1,n) sum^=a[i];
		if(sum==b[1]) {
			cout<<"Yes"<<endl;
			upp(i,1,n-m) cout<<'1'<<' ';
			cout<<endl;
			return;
		}
		else {
			cout<<"No"<<endl;
		}
		return;
	}
	vector<int> vec;
	upp(i,1,n) vec.pb(a[i]);
	dfs(vec);
	if(!flag) cout<<"No"<<endl;
	else {
		cout<<"Yes"<<endl;
		for(auto i:ops) {
			cout<<i<<' ';
		}
		cout<<endl;
	}
}
signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int cid,tt;cin>>cid>>tt;
	while(tt--) solve();
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
