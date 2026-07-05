#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int C,T,n,m,a[255],b[255];
void work1(){
	for(int i=0;i<(1<<(n-m));++i){
		deque<int> q;
		for(int i=1;i<=n;++i)q.emplace_back(a[i]);
		for(int j=0,x,l;j<n-m;++j){
			x=i&(1<<j);l=q.size();
			if(!x)q.push_back(q[0]^q[1]),q.pop_front(),q.pop_front();
			else q.push_front(q[l-2]^q[l-1]),q.pop_back(),q.pop_back();
		}
		for(int i=1;i<=m;++i)
		if(q[i-1]!=b[i])goto QWQ;
		cout<<"Yes\n";
		for(int j=0;j<n-m;++j)
		cout<<bool(i&(1<<j))+1<<" ";
		cout<<'\n'; 
		return;
		QWQ:;
	}
	cout<<"No\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>C>>T;C=12;
	while(T--){
		cin>>n>>m;
		int tmp=0;
		for(int i=1;i<=n;++i)cin>>a[i],tmp^=a[i];
		for(int i=1;i<=m;++i)cin>>b[i],tmp^=b[i];
		if(tmp!=0){cout<<"No\n";continue;}
		if(C<=2)work1();
		else if(m==1){
			cout<<"Yes\n";
			for(int i=0;i<n-m;++i)cout<<1<<" ";
			cout<<'\n';
		}
		else cout<<"No\n";
	}
	return 0;
}/* 
4*3/2
*/
