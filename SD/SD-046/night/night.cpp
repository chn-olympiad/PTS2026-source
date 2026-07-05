#include<bits/stdc++.h>
#define endl '\n'
#define int long long
using namespace std;
const int N=1e5+5;
int c,kkll,n,m,b[N],a[N];
deque<int> q;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>kkll;
	while(kkll--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++) cin>>b[i];
		if(n==m){
			int f=1;
			for(int i=1;i<=n;i++) if(a[i]!=b[i]) f=0;
			if(f) cout<<"Yes"<<endl<<endl;
			else cout<<"No"<<endl;
			continue;
		}
		if(m==1){
			int sum=0;
			for(int i=1;i<=n;i++) sum^=a[i];
			if(sum==b[1]){
				cout<<"Yes"<<endl;
				for(int i=1;i<n;i++) cout<<1<<' ';
				cout<<endl;
			}
			else cout<<"No"<<endl;
			continue;
		}
		int p=(1<<(n-m))-1;
		int f=1;
		for(int i=0;i<=p;i++){
			f=1;
			q.clear();
			for(int j=1;j<=n;j++) q.push_back(a[j]);
			for(int j=0;j<n-m;j++){
				if(i&(1<<j)){
					int o=q.front();
					q.pop_front();
					int w=q.front();
					q.pop_front();
					q.push_back(o^w);
				}
				else{
					int o=q.back();
					q.pop_back();
					int w=q.back();
					q.pop_back();
					q.push_front(o^w);
				}
			} 
			for(int j=1;j<=m;j++){
				if(q.front()!=b[j]){
					f=0;
					break;
				}
				q.pop_front();
			}
			if(f){
				cout<<"Yes"<<endl;
				for(int j=0;j<n-m;j++){
					if(i&(1<<j)) cout<<1<<' ';
					else cout<<2<<" ";
				}
				cout<<endl;
				break;
			}
		}
		if(!f) cout<<"No"<<endl;
	}
	return 0;
}
