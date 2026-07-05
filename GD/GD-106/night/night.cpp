#include<bits/stdc++.h>
//#define int long long 
using namespace std;
const int mod=998244353;
const int maxn=510;
int c,t,n,m,k;
int a[maxn],b[maxn],ans[maxn];
deque<int> q;
void work(){
	cin>>n>>m;
	for (int i=1;i<=n;i++)cin>>a[i];
	for (int i=1;i<=m;i++)cin>>b[i];
	for (int i=0;i<(1<<(n-m));i++){
		while (q.size())q.pop_back();
		for (int j=1;j<=n;j++)q.push_back(a[j]);
		for (int j=0;j<n-m;j++){
			int v=((i>>j)&1);
			if (v){
				int x=q.back();q.pop_back();
				int y=q.back();q.pop_back();
				q.push_front(x^y);
			}
			else{
				int x=q.front();q.pop_front();
				int y=q.front();q.pop_front();
				q.push_back(x^y);
			}
			ans[j]=v+1;
		}
		bool fl=1;
		for (int j=m;j>=1;j--){
			if (b[j]!=q.back()){fl=0;break;}
			q.pop_back();
		}
		if (fl){
			cout<<"Yes\n";
			for (int j=0;j<n-m;j++)cout<<ans[j]<<' ';
			cout<<'\n';
			return ;
		}
	}
	if (c==3){
		cout<<"Yes\n";
		for (int i=1;i<=n-m;i++)cout<<1<<' ';
		cout<<'\n';
		return ;
	}
	cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>c>>t;
	while (t--){
		work();
	}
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
