#include<bits/stdc++.h>
#define ll long long

using namespace std;

const int N = 251;

int c,T;
int n,m;
ll a[N],b[N];

namespace S1 {
	list<ll> q;
	bool op[N];
	bool flag=0;
	void dfs(int i) {
		if(flag)return ;
		if(i>n-m){
			for(int i=1;i<=n;i++)
				q.push_back(a[i]);
			
			for(int i=1;i<=n-m;i++){
				if(op[i]==0){
					ll x=q.front();
					q.pop_front();
					ll y=q.front();
					q.pop_front();
					q.push_back(x^y);
				}
				else {
					ll x=q.back();
					q.pop_back();
					ll y=q.back();
					q.pop_back();
					q.push_front(x^y);
				}
			}
			int pos=1;
			while(!q.empty() && q.front()==b[pos])q.pop_front(),pos++;
			if(pos>m){
				cout<<"Yes\n";
				flag=1;
				for(int i=1;i<=n-m;i++)
					cout<<op[i]+1<<" ";
				cout<<"\n";
			}
			while(!q.empty())q.pop_front();
			return ;
		}
		op[i]=0;
		dfs(i+1);
		if(flag)return ;
		op[i]=1;
		dfs(i+1);
	}
	void solve() {
		while(T--) {
			cin>>n>>m;
			
			flag=0;
			q.clear();
			for(int i=1;i<=n;i++)
				cin>>a[i];
			for(int i=1;i<=m;i++)
				cin>>b[i];
			
			dfs(1);
			if(!flag)cout<<"No\n";
		}
	}
}
namespace S2 {
	void solve() {
		while(T--) {
			cin>>n>>m;
			
			ll ans=0;
			for(int i=1;i<=n;i++)
				cin>>a[i],ans^=a[i];
			for(int i=1;i<=m;i++)
				cin>>b[i];
			
			if(ans==b[1]) {
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)
					cout<<1<<" ";
				cout<<"\n";
			}
			else cout<<"No\n";
		}
	}
}
int main() {
	freopen("night2.in","r",stdin);
	freopen("night.out","w",stdout); 
	cin>>c>>T;
	
	if(c<=2)S1::solve();
	else if(c==3)S2::solve();
	return 0;
}
