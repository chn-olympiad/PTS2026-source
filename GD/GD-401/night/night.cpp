#include<bits/stdc++.h>
using namespace std;
using ll=long long;using ull=unsigned long long;using uint=unsigned int;

constexpr int N=1e2+9;
int n,m;

bool check(vector<int> a,vector<int> b,int x){
	int len=a.size()-b.size();
	for(int i=0;i<len;i++){
		if(x&1<<i){
			int p=a.back();
			a.pop_back();
			int q=a.back();
			a.pop_back();
			a.insert(a.begin(),p^q);
		}
		else{
			int p=*a.begin();
			a.erase(a.begin());
			int q=*a.begin();
			a.erase(a.begin());
			a.push_back(p^q);
		}
	}
	for(int i=b.size()-1;~i;i--){
		if(b[i]!=a[i]) return 0;
	}
	return 1;
}

void solve(){
	cin>>n>>m;
	vector<int> a(n),b(m);
	for(auto& at:a) cin>>at;
	for(auto& at:b) cin>>at;
	for(int i=0;i<1<<n-m;i++){
		if(!check(a,b,i)) continue;
		cout<<"Yes\n";
		for(int j=0;j<n-m;j++) cout<<1+bool(i&1<<j)<<' ';
		cout<<'\n';
		return;
	}
	cout<<"No\n";
}

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int c,t;
	cin>>c>>t;
	while(t--) solve();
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
