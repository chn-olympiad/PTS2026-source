#include<bits/stdc++.h>
using namespace std;
const int N=303;
int c,t,n,m,a[N],b[N],s;
bool f;
deque<int>q;
vector<int>p;
void dfs(){
	if(q.size()==m){
		deque<int>t=q;
		for(int i=1;i<=m;i++){
			if(t.front()!=b[i])return;
			t.pop_front();
		}
		f=1;
		cout<<"Yes\n";
		for(int i:p)cout<<i<<' ';
		cout<<'\n'; 
		return;
	}
	int x=q.front(),y;
	q.pop_front();
	y=q.front();
	q.pop_front();
	q.push_back(x^y);
	p.push_back(1);
	dfs();
	p.pop_back();
	q.pop_back();
	q.push_front(y);
	q.push_front(x);
	if(f)return;
	x=q.back();
	q.pop_back();
	y=q.back();
	q.pop_back();
	q.push_front(x^y);
	p.push_back(2);
	dfs();
	p.pop_back();
	q.pop_front();
	q.push_back(y);
	q.push_back(x);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		s=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			s^=a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
			s^=b[i];
		}
		if(s){
			cout<<"No\n";
			continue;
		}
		if(n-m<16){
			f=0;
			while(!q.empty())q.pop_back();
			for(int i=1;i<=n;i++)q.push_back(a[i]);
			dfs();
			if(!f)cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<"1 ";
		cout<<'\n';
	}
}