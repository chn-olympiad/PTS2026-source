#include<bits/stdc++.h>
//#define int long long
using namespace std;
const int N=1e6+5;
int c,T,n,m,a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int j=1;j<=m;j++) cin>>b[j];
		if(c<=2){
			deque<int> q;int f=0;
			for(int i=0;i<(1<<n-m);i++){
				while(!q.empty()) q.pop_back();
				for(int j=1;j<=n;j++) q.push_back(a[j]);
				for(int j=1;j<=n-m;j++){
					if((i>>j-1)&1) {
						int c1=q.front();q.pop_front();
						int c2=q.front();q.pop_front();
						q.push_back(c1^c2);
					} else {
						int c1=q.back();q.pop_back();
						int c2=q.back();q.pop_back();
						q.push_front(c1^c2);
					}
				} 
				int fl=1;
				for(int j=1;j<=m;j++){
					if(q.front()!=b[j]){
						fl=0;
						break;
					}
					q.pop_front();
				}
				if(fl){
					cout<<"Yes\n";
					for(int j=0;j<n-m;j++) cout<<2-(i>>j)%2<<' ';
					f=1;break;
				}
			} 
			if(!f) cout<<"No";
			cout<<'\n';
			continue;
		}else{
			int r1=0,r2=0;
			for(int i=1;i<=n;i++) r1^=a[i];
			for(int i=1;i<=m;i++) r2^=b[i];
			if(r1==r2){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<1<<' ';
				cout<<'\n'; 
			}else{
				cout<<"No\n";
			}
		}
	}
//	cout<<1.0*clock()/CLOCKS_PER_SEC;
	return 0;
}

