#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=505;
int a[N],b[N],n,m;
bool check_A() {return n<=16&&m<=16;}
void work_A() {
	if(n==m) {
		bool flag=true;
		for(int i=1;i<=n;i++) 
			if(a[i]!=b[i]) flag=false;
		if(flag) cout<<"Yes\n\n";
		else     cout<<"No\n";
		return ;
	s}
	for(int S=0;S<(1<<(n-m));S++) {
		bool flag=true;
		deque<int> q;;
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		for(int i=0;i<n-m;i++) {
			if((S>>i)&1) {
				int x=q.front(); q.pop_front();
				int y=q.front(); q.pop_front();
				q.push_back(x^y);
			}
			else {
				int x=q.back(); q.pop_back();
				int y=q.back(); q.pop_back();
				q.push_front(x^y);
			}
		}
		vector<int> vec; vec.clear();
		while(!q.empty()) vec.push_back(q.front()),q.pop_front();

		for(int i=0;i<vec.size();i++) 
			if(b[i+1]!=vec[i]) {flag=false; break;}
//		for(int x:vec) cout<<x<<' ';
//		cout<<'\n';
		if(flag) {
			cout<<"Yes\n";
			for(int i=0;i<n-m;i++) {
				if((S>>i)&1) cout<<"1 ";
				else         cout<<"2 ";
			}
			cout<<'\n';
			return ;
		}
	}
	cout<<"No\n";
}
bool check_B() {return m==1;}
void work_B() {
	int res=0;
	for(int i=1;i<=n;i++) res^=a[i];
	if(res==b[1]) {
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<"1 ";
		cout<<'\n';
	}
	else cout<<"No\n";
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--) {
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(check_A()) work_A();
		else if(check_B()) work_B();
	}
}
/*
6 1
1 2 3 4 5 6
0
*/
