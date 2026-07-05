#include<bits/stdc++.h>
using namespace std;
const int N=250+5;
int test_id;
int n,m,a[N],b[N];
deque<int>star;
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	for(int i=1;i<=m;i++)
		cin>>b[i];
	if(test_id<=2){
		bool fa=0;
		for(int i=0;i<(1<<(n-m));i++){
			while(star.size()) star.pop_back();
			for(int j=1;j<=n;j++) star.push_back(a[j]);
			for(int j=0;j<(n-m);j++){
				bool op=(i>>j)&1;
				if(!op){
					int f1=star.front(); star.pop_front();
					int f2=star.front(); star.pop_front();
					star.push_back(f1^f2); 
				}else{
					int b1=star.back(); star.pop_back();
					int b2=star.back(); star.pop_back();
					star.push_front(b1^b2); 					
				}
			}
			bool fl=1;
			for(int j=1;j<=m;j++){
				int f=star.front(); star.pop_front();
				if(f!=b[j]) fl=0;
			}
			if(fl){
				fa=1;
				cout<<"Yes\n";
				for(int j=0;j<(n-m);j++){
					bool op=(i>>j)&1;
					cout<<(op+1)<<" "; 
				}
				cout<<"\n";
				break;
			}
		}
		if(!fa) cout<<"No\n";
		return;
	}else if(test_id==3){
		int xos=0;
		for(int i=1;i<=n;i++) xos^=a[i];
		if(xos==b[1]){
			cout<<"Yes\n";
			for(int j=0;j<(n-m);j++)
				cout<<1<<" ";
			cout<<"\n";
		}else
			cout<<"No\n";
	}
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T; cin>>test_id>>T;
	while(T--) solve();
	return 0;
}
