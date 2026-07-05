#include <bits/stdc++.h>
using namespace std;
const int N=260;
int c,t,n,m,a[N],b[N],pre[N],suf[N];
deque <int> q;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		int x=0,y=0;
		for(int i=1;i<=n;i++) cin>>a[i],x=x^a[i];
		for(int i=1;i<=m;i++) cin>>b[i],y=y^b[i];
		if(x!=y) cout<<"No\n";
		else if(c<=2){
			bool mk=1;
			for(int i=0;i<(1<<n-m);i++){
				while(q.size()) q.pop_back();
				for(int j=1;j<=n;j++) q.push_back(a[j]);
				for(int j=0;j<n-m;j++){
					if((i>>j)&1){
						int x=q.back();q.pop_back();
						int y=q.back();q.pop_back();
						q.push_front(x^y); 
					}
					else{
						int x=q.front();q.pop_front();
						int y=q.front();q.pop_front();
						q.push_back(x^y); 
					}
				}
				mk=1;
				for(int j=1;j<=m;j++) mk&=(q.front()==b[j]),q.pop_front();
				if(mk){
					cout<<"Yes\n";
					for(int j=0;j<n-m;j++) cout<<((i>>j)&1)+1<<" ";
					cout<<"\n";
					break;
				}
			}
			if(!mk) cout<<"No\n";
		}
		else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<1<<" ";
			cout<<"\n"; 
		}
	}
	return 0;
}

