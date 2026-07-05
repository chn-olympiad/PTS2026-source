#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,m;
int a[256],b[256];
deque<int> at;
bool ans;
int f[256];
void dfs(int step){
	if(ans)return;
	if(step==n-m+1){
		for(int i=0;i<at.size();i++){
			if(at[i]!=b[i+1])return;
		}
		ans=1;
		return ;
	}
	int x=at.back();
	at.pop_back();
	int y=at.back();
	at.pop_back();
	at.push_front(x^y);
	f[step]=2;
	dfs(step+1);
	if(ans)return;
	at.pop_front();
	at.push_back(y);
	at.push_back(x);
	x=at.front();
	at.pop_front();
	y=at.front();
	at.pop_front();
	at.push_back(x^y);
	f[step]=1;
	dfs(step+1);
	if(ans)return;
	at.pop_back();
	at.push_front(y);
	at.push_front(x);
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>c>>t;
	while(t--){
		ans=0;
		cin>>n>>m;
		at.clear();
		for(int i=1;i<=n;i++){
			cin>>a[i];
			at.push_back(a[i]);
		}
		for(int j=1;j<=m;j++){
			cin>>b[j];
		}
		if(c==3){
			int sum=0;
			for(int i=1;i<=n;i++){
				sum^=a[i];
			}
			if(sum==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<"1 ";
			}else cout<<"No";
			cout<<'\n';
			continue;
		}else{
			dfs(1);
			if(ans){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){
					cout<<f[i]<<' ';
				}
				cout<<'\n';
			}else cout<<"No\n";
			continue;
		}
	}
	return 0;
}
