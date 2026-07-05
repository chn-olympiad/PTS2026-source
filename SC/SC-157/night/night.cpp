//12pts
#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,t,n,m,a[N],b[N],res[N];
deque<int> dq;
bool dfs(int cur){
	if((int)dq.size()==m){
		for(int i=1;i<=m;++i)
			if(dq[i-1]!=b[i])
				return 0;
		cout<<"Yes\n";
		for(int i=1;i<cur;++i)
			cout<<res[i]<<' ';
		cout<<'\n';
		return 1;
	}
	bool ret=0;
	int x=dq.front();
	dq.pop_front();
	int y=dq.front();
	dq.pop_front();
	dq.emplace_back(x^y);
	res[cur]=1;
	ret=dfs(cur+1);
	dq.pop_back();
	dq.emplace_front(y);
	dq.emplace_front(x);
	if(ret)	return ret;
	x=dq.back();
	dq.pop_back();
	y=dq.back();
	dq.pop_back();
	dq.emplace_front(x^y);
	res[cur]=2;
	ret=dfs(cur+1);
	dq.pop_front();
	dq.emplace_back(y);
	dq.emplace_back(x);
	return ret;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	for(cin>>c>>t;t--;){
		cin>>n>>m;
		for(int i=1;i<=n;++i)
			cin>>a[i];
		for(int i=1;i<=m;++i)
			cin>>b[i];
		if(m==1){
			int xs=0;
			for(int i=1;i<=n;++i)
				xs^=a[i];
			if(xs==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<n;++i)
					cout<<"1 ";
				cout<<'\n';
			}
			else
				cout<<"No\n";
			continue;
		}
		dq.clear();
		for(int i=1;i<=n;++i)
			dq.emplace_back(a[i]);
		if(!dfs(1))
			cout<<"No\n";
	}
	return 0;
}