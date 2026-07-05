#include<bits/stdc++.h>
using namespace std;
const int N=252;
int Tid,T,n,m,a[N],b[N];
signed main(){
	freopen("night.in","r",stdin);freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>Tid>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(n<=16&&m<=16){
			for(int S=0;S<1<<(n-m);S++){
				deque<int>q;
				for(int i=1;i<=n;i++)q.push_back(a[i]);
				for(int i=n-m-1;~i;i--)if(!(S>>i&1)){
					int x=q.front();q.pop_front();
					int y=q.front();q.pop_front();
					q.push_back(x^y);
				}else{
					int x=q.back();q.pop_back();
					int y=q.back();q.pop_back();
					q.push_front(x^y);
				}
				for(int i=1;i<=m;i++)if(q[i-1]!=b[i])goto G1;
				cout<<"Yes\n";
				for(int i=n-m-1;~i;i--)if(!(S>>i&1))cout<<"1"<<(i?' ':'\n');
					else cout<<"2"<<(i?' ':'\n');
				goto G2;
				G1:;
			}
			cout<<"No\n"; 
			G2:;
		}else if(m==1){
			int x=0;
			for(int i=1;i<=n;i++)x^=a[i];
			if(x==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<"1 ";
				cout<<'\n';
			}else cout<<"No\n";
		}else{
			
		}
	}
}
