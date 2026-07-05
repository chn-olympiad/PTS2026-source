#include<bits/stdc++.h>
using namespace std;
int C,n,m,a[255],b[255];
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(C<=2){
		int mx=(1<<(n-m))-1;
		for(int s=0;s<=mx;s++){
			int tmp=s;
			deque<int> q;
			for(int i=1;i<=n;i++)q.push_back(a[i]);
			for(int i=1;i<=n-m;i++){
				if(tmp%2==0){
					int a1=q.front();q.pop_front();
					int a2=q.front();q.pop_front();
					q.push_back(a1^a2);
				}
				else{
					int a1=q.back();q.pop_back();
					int a2=q.back();q.pop_back();
					q.push_front(a1^a2);
				}
				tmp>>=1;
			}
			int flag=1;
			for(int i=1;i<=m;i++){
				int t=q.front();q.pop_front();
				if(t!=b[i]){
					flag=0;break;
				}
			}
			if(flag){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){
					cout<<s%2+1<<' ';
					s>>=1;
				}
				cout<<'\n';
				return;
			}
		}
		cout<<"No\n";
	}
	else if(C==3){
		int res=0;
		for(int i=1;i<=n;i++){
			res^=a[i];
		}
		if(res==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;i++)cout<<"1 ";
			cout<<"\n";
		}
		else cout<<"No\n";
	}
	else{
		int res1=0,res2=0;
		for(int i=1;i<=n;i++){
			res1^=a[i];
		}
		for(int i=1;i<=m;i++){
			res2^=b[i];
		}
		if(res1==res2){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<"1 ";
			cout<<"\n";
		}
		else cout<<"No\n";
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int T;cin>>C>>T;
	while(T--)solve();
}
