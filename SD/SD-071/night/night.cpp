#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,flag;
deque<int> a,b;
vector<int> v,ve;
void dfs(int u,int len){
	if(flag) return;
	if(u>len){
		flag=(a==b);
		if(flag) ve=v;
		return;
	}
	deque<int> tmp=a;
	int x=a.front();
	a.pop_front();
	int y=a.front();
	a.pop_front();
	a.push_back(x^y);
	v.push_back(1);
	if(flag) return;
	dfs(u+1,len);
	v.pop_back();
	a=tmp;
	x=a.back();
	a.pop_back();
	y=a.back();
	a.pop_back();
	a.push_front(x^y);
	v.push_back(2);
	if(flag) return;
	dfs(u+1,len);
	v.pop_back();
	a=tmp;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		flag=0;
		v.clear();
		a.clear();
		b.clear();
		int sum=0,sum2=0;
		for(int i=0;i<n;i++){
			int x;
			cin>>x;
			sum^=x;
			a.push_back(x);
		}
		for(int i=0;i<m;i++){
			int x;
			cin>>x;
			sum2^=x;
			b.push_back(x);
		}
		if(m==1){
			if(sum==sum2){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<"1 ";
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
		dfs(1,n-m);
		if(flag) cout<<"Yes\n";
		else{
			cout<<"No\n";
			continue;
		}
		for(int i=0;i<ve.size();i++) cout<<ve[i]<<' ';
		cout<<'\n';
	}
	return 0;
}
