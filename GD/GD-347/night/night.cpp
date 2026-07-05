#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=1e5+5;
int C,n,m,a[MAXN],b[MAXN];
inline void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	for(int S=0;S<(1<<n-m);S++){
		deque<int>q;
		for(int i=1;i<=m;i++)q.push_back(i);
		for(int i=0;i<n-m;i++){
			if(S>>i&1){
				int u=q.back();q.pop_back();
				q.push_front(u);q.push_front(u);
			}else{
				int u=q.front();q.pop_front();
				q.push_back(u);q.push_back(u);
			}
		}
		vector<int>now;
		while(q.size())now.push_back(q.front()),q.pop_front();
		map<int,int>cnt;
		for(int i=0;i<now.size();i++){
			cnt[now[i]]^=a[i+1];
		}
		bool flg=1;
		for(auto [x,y]:cnt)flg&=(b[x]==y);
		if(flg){
			cout<<"Yes\n";
			for(int i=0;i<n-m;i++){
				int now=S>>(n-m-i-1)&1;
				cout<<3-(now+1)<<" ";
			}
			cout<<"\n";
			return ;
		}
	}
	cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	int T;cin>>C>>T;while(T--)solve();
}
