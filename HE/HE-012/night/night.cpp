#include<bits/stdc++.h>
using namespace std;
int c,T,n,m;
namespace sub1{
	int a[1005],b[1005];
	bool check(int s){
		deque<int> c,d;
		for(int i=1;i<=n;i++) c.push_back(a[i]);
		for(int i=1;i<=m;i++) d.push_back(b[i]);
		for(int i=0;i<n-m;i++){
			if((s>>i)&1){
				int a=c.back();
				c.pop_back();
				int b=c.back();
				c.pop_back();
				c.push_front(a^b);
			}else{
				int a=c.front();
				c.pop_front();
				int b=c.front();
				c.pop_front();
				c.push_back(a^b);
			}
		}
		return c==d;
	}
	void solve(){
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		int ans=-1;
		for(int s=0;s<(1<<(n-m));s++){
			if(check(s)){
				ans=s;
				break;
			}
		}
		if(ans==-1) cout<<"No"<<'\n';
		else{
			cout<<"Yes"<<'\n';
			for(int i=0;i<n-m;i++) cout<<((ans>>i)&1)+1<<' ';
			cout<<'\n';
		}
	}
}
namespace sub2{
	int a[10005],b[10005];
	void solve(){
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		int sum=0;
		for(int i=1;i<=n;i++) sum^=a[i];
		if(sum==b[1]){
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;i++) cout<<1<<' ';
			cout<<'\n';
		}else{
			cout<<"No"<<'\n';
		}
	}
}
namespace sub3{
	int a[10005],b[10005];
	struct node{
		int bas[35];
		bool insert(int k){
			for(int i=30;i>=0;i--){
				if(k&(1<<i)){
					if(bas[i]) k^=bas[i];
					else{
						bas[i]=k;
						return true;
					}
				}
			}
			return false;
		}
		bool check(int k){
			for(int i=30;i>=0;i--){
				if(k&(1<<i)) k^=bas[i];
			}
			return (!k);
		}
		void clear(){
			memset(bas,0,sizeof(bas));
		}
	}T;
	void solve(){
		T.clear();
		int cnt=0;
		for(int i=1;i<=n;i++) cin>>a[i],cnt+=T.insert(a[i]);
		for(int i=1;i<=m;i++) cin>>b[i];
		int suma=0,sumb=0;
		for(int i=1;i<=n;i++) suma^=a[i];
		for(int i=1;i<=m;i++) sumb^=b[i];
		bool flag=(suma==sumb);
		for(int i=1;i<=m;i++) if(!b[i] && cnt==n) flag=false;
		for(int i=1;i<=m;i++) if(!T.check(b[i])) flag=false;
		if(flag){
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;i++) cout<<1<<' ';
			cout<<'\n';
		}else cout<<"No"<<'\n';
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		if(c<=2) sub1::solve();
		else if(c==3) sub2::solve();
		else sub3::solve();
	}
}
