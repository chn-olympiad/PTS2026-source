#include <bits/stdc++.h>
using namespace std;
int c,T,n,m,a[255],b[255],op[255];
bool flag;
deque<int> dq;
void dfs(int now,deque<int> q){
	if(now==m){
		flag=true;
		for(int i=1;i<=m;++i){
			if(q.front()!=b[i]){
				flag=false;
				return;
			}
			q.pop_front();
		}
		if(flag){
			puts("Yes");
			for(int i=1;i<=n-m;++i) cout<<op[i]<<' ';
			cout<<'\n';
		}
		return;
	}
	deque<int> d=q;
	int u=d.front();
	d.pop_front();
	u^=d.front();
	d.pop_front();
	d.push_back(u);
	op[n+1-now]=1;
	dfs(now-1,d);
	if(flag) return;
	op[n+1-now]=2;
	d=q;
	u=d.back();
	d.pop_back();
	u^=d.back();
	d.pop_back();
	d.push_front(u);
	dfs(now-1,d);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		dq.clear();
		flag=false;
		for(int i=1;i<=n;++i) op[i]=0;
		cin>>n>>m;
		for(int i=1;i<=n;++i){
			cin>>a[i];
			dq.push_back(a[i]);
		}
		for(int i=1;i<=m;++i) cin>>b[i];
		if(c==3){
			for(int i=1;i<=n;++i) b[1]^=a[i];
			if(b[1]) puts("No");
			else{
				puts("Yes");
				for(int i=1;i<n;++i) cout<<"1 ";
				cout<<'\n';
			}
			continue;
		}
		dfs(n,dq);
		if(!flag) puts("No");
	}
	return 0;
}
