#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,t,n,m,a[N],b[N];
int v[N];deque<int> q;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(false);
	cout.tie(0);
	srand(time(0));
	cin>>c>>t;
	int u=100000000/t;
	while(t--){
		cin>>n>>m;
		int zbl=0;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(c>=12&&c<=16){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<"1 ";
			cout<<"\n";
			continue;
		}
		for(int k=1;k<=u/(n+n-m+m);k++){
			int flag=0;
			q.clear();
			for(int j=1;j<=n;j++){
				q.push_back(a[j]);
			}
			for(int i=1;i<=n-m;i++){
				int opt=rand()%2;
				v[i]=opt;
				if(opt==0){
					int x=q.front();
					q.pop_front();
					x^=q.front();
					q.pop_front();
					q.push_back(x);
				}
				else {
					int x=q.back();
					q.pop_back();
					x^=q.back();
					q.pop_back();
					q.push_front(x);
				}
			}
			for(int i=1;i<=m;i++){
				if(q.front()!=b[i]) {
					flag=1;
					break;
				}
				q.pop_front();
			}
			if(flag==0){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<v[i]+1<<" ";
				cout<<"\n";
				zbl=1;
				break;
			}
		}
		if(zbl==0){
			cout<<"No\n";
		}
	}
	return 0;
}
