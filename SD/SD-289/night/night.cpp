#include <bits/stdc++.h>
using namespace std;
const int N=200005;
int c,T,n,m,ans[N],flag=0;
deque<int> a,b,tt;
void dfs(int t){
	if(flag==1) return ;
	if(t==n-m){
		tt=a;
		for(int i=0;i<t;i++){
			if(ans[i]==1){
				int x=tt.front();
				tt.pop_front();
				int y=tt.front();
				tt.pop_front();
				tt.push_back(x^y);
			}else{
				int x=tt.back();
				tt.pop_back();
				int y=tt.back();
				tt.pop_back();
				tt.push_front(x^y);
			}
		} 
		if(tt==b){
			cout<<"Yes"<<endl;
			for(int i=0;i<t-1;i++) cout<<ans[i]<<" ";
			cout<<ans[t-1];
			cout<<endl;
			flag=1; 
		}
	
		return ;
	}
	ans[t]=1;
	dfs(t+1);
	if(flag==1) return ;
	ans[t]=2;
	dfs(t+1);
	if(flag==1) return ;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		int s=0;
		flag=0;
		cin>>n>>m;
		a.resize(n),b.resize(m); 
		for(int i=0;i<n;i++){
			cin>>a[i];
			s^=a[i];
		} 
		for(int i=0;i<m;i++){
			cin>>b[i];
		} 
		if(c==1||c==2||c==3){
			if(m==1){
			if(s==b[0]){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-2;i++) cout<<2<<" ";
				cout<<2;
				cout<<endl;
			}else{
				cout<<"No"<<endl;
			}
			}else if(n==m){
				int f=1;
				for(int i=0;i<n;i++) if(a[i]!=b[i]) f=0;
				if(f==1){
					cout<<"Yes"<<endl<<endl; 
				}else cout<<"No"<<endl;
			}else{
				dfs(0);
				if(flag==0) cout<<"No"<<endl;
			}
		}else{
			cout<<"No"<<endl;
		}
	} 
	return 0;
}

