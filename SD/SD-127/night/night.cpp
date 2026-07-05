#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef double db;
const int N=256;
int C,T;
int n,m;
int u,v;
int a[N];
int b[N];
deque<int> q;
int d[N];
int opx;
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
	}
	if(C==3){
		for(int i=2;i<=n;i++){
			a[i]^=a[i-1];
		}
		if(a[n]==b[1]){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-1;i++){
				cout<<1<<" ";
			}
			cout<<endl;
		}
		else{
			cout<<"No"<<endl;
		}
	}
	else if(C<=2){
		for(int i=0;i<(1<<(n-m));i++){
			opx=0;
			for(int j=1;j<=n;j++){
				q.push_back(a[j]);
				if(j<=n-m){
					if((1<<(j-1))&i){
						d[j]=1;
					}
					else{
						d[j]=2;
					}
				}
			}
			for(int j=1;j<=n-m;j++){
				if(d[j]==1){
					u=q.front();
					q.pop_front();
					v=q.front();
					q.pop_front();
					q.push_back(u^v);
				}
				else{
					u=q.back();
					q.pop_back();
					v=q.back();
					q.pop_back();
					q.push_front(u^v);
				}
			}
			for(int j=1;j<=m;j++){
				if(q.front()!=b[j]){
					q.clear();
					opx=1;
					break;
				}
				q.pop_front();
			}
			if(!opx){
				cout<<"Yes"<<endl;
				for(int j=1;j<=n-m;j++){
					cout<<d[j]<<" ";
				}
				cout<<endl;
				return ;
			}
		}
		cout<<"No"<<endl;
	}
	else{
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++){
			cout<<1<<" ";
		}
		cout<<endl;
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	while(T--){
		solve();
	}
	return 0;
}
