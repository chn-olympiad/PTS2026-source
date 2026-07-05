#include<bits/stdc++.h>
using namespace std;
const int N=255;
int cid,T,n,m,a[N],b[N];
void work() {
	cin>>n>>m;
	for(int i=1; i<=n; i++) cin>>a[i];
	for(int i=1; i<=m; i++) cin>>b[i];
	if(m==1) {
		int sum=0;
		for(int i=1; i<=n; i++) sum^=a[i];
		if(sum==b[1]) {
			cout<<"Yes\n";
			for(int i=1; i<n; i++) cout<<1<<" ";cout<<"\n";
		} else cout<<"No\n";
	} else {
		for(int i=0; i<1<<n-m; i++) {
			deque<int> dq;
			vector<int> ans;
			for(int j=1; j<=n; j++) dq.push_back(a[j]);
			for(int j=0; j<n-m; j++) {
				ans.push_back((i>>j)&1);
				if((i>>j)&1) {
					int a=dq.back();dq.pop_back();
					int b=dq.back();dq.pop_back();
					dq.push_front(a^b);
				} else {
					int a=dq.front();dq.pop_front();
					int b=dq.front();dq.pop_front();
					dq.push_back(a^b) ;
				}
			}
			int flag=true;
			for(int j=1; j<=m; j++) {
				if(dq.front()!=b[j]) flag=false;
				dq.pop_front();
			}
			if(flag) {
				cout<<"Yes\n";
				for(int i:ans) cout<<i+1<<" ";cout<<"\n";
				return;
			}
		}
		cout<<"No\n";
	}
}
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr),cout.tie(nullptr);
	cin>>cid>>T;
	while(T--) work();
	return 0;
}
