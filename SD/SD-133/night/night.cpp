#include<bits/stdc++.h>
using namespace std;
int cas,T;
constexpr int N=1e5+10;
int a[N],b[N];
int n,m;
int o[N];
int flag=false;
void dfs(int now){
	if (flag) return;
	if (now==n-m+1){
		deque<int> q;
		for (int i=1; i<=n; i++){
			q.push_back(a[i]);
		}
		for (int i=1; i<=n-m; i++){
			if (o[i]==1){
				int x=q.front(); q.pop_front();
				int y=q.front(); q.pop_front();
				q.push_back(x^y);
			}
			else{
				int x=q.back(); q.pop_back();
				int y=q.back(); q.pop_back();
				q.push_front(x^y);
			}
		}
		for (int i=1; i<=m; i++){
			int u=q.front();
		//	cout<<u<<' ';
			q.pop_front();
			if (u!=b[i]){
				goto ed; 
			}
		}
		flag=true;
		cout<<"Yes\n";
		for (int i=1; i<=n-m; i++){
			cout<<o[i]<<' ';
		}
		cout<<'\n';
		ed:;
		return ;
	}
	o[now]=1;
	dfs(now+1);
	o[now]=2;
	dfs(now+1);
	o[now]=0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin>>cas>>T;
	while (T--){
		cin>>n>>m;
	//	cout<<"\n-----\n"<<n-m<<"\n-----\n";
		flag=false;
		for (int i=1; i<=n;i ++){
			cin>>a[i];
		}
		for (int i=1; i<=m;i ++) cin>>b[i];
		if (cas==3){
			int sum=0;
			for (int i=1; i<=n;i ++) sum^=a[i];
			if (sum==b[1]){
				cout<<"Yes\n";
				for (int i=1; i<=n-m; i++){
					cout<<"1 ";
				}
				cout<<'\n';
			}
			else{
				cout<<"No\n";
			}
			continue;
		}
		dfs(1);
		if (!flag){
			cout<<"No\n";
		}
	}
	return 0;
}
/*

*/

