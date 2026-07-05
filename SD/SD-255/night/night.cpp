#include<bits/stdc++.h>
//longlong,memrey,time,file
using namespace std;
constexpr int N=250;
int a[N+5],b[N+5];
deque<int>d,e;
int k;
int f;
	int n,m;
void dfs(int i){
	if(i==m){
		for(int i=1;i<=m;i++){
			if(d[i-1]!=b[i]){
				goto lll;
			}
		}
		cout<<"Yes\n";
		f=1;
		for(int i:e){
			cout<<i<<" ";
		}
		return;
	}
	lll:
	if(f){
		return;
	}
	e.push_back(1);
	int l=d.front();
	d.pop_front();
	int r=d.front();
	d.pop_front();
	d.push_back(l^r);
	dfs(i-1);
	d.pop_back();
	d.push_front(r);
	d.push_front(l);
	l=d.back();
	d.pop_back();
	r=d.back();
	d.pop_back();
	d.push_front(l^r);
	dfs(i-1);
	d.pop_front();
	d.push_back(r);
	d.push_back(l); 
}
void tmin(int c){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		d.push_back(a[i]);
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
	}
	f=0;
	dfs(0);
	if(f==0){
		cout<<"No";
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		tmin(c);
	}
}
