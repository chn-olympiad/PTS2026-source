#include<bits/stdc++.h>
using namespace std;
int t,c,n,m;
int a[255],b[255],cc[255];
int dis[255];
deque<int>dq;
bool fl=false;
bool check(){
	bool f=true;
	for(int i=1;i<=m;i++){
		cc[i]=dq.front();dq.pop_front();
		if(cc[i]!=b[i])f=false;
	}
	for(int i=1;i<=m;i++)dq.push_back(cc[i]);
	return f; }
void dfs(int x){
	if(x>n-m){
		if(check()&&!fl){
			fl=true;
			cout<<"Yes\n";
			for(int i=1;i<x;i++)cout<<dis[i]<<" ";
			cout<<"\n";return;
		}
		return ;
	}
	int l1=dq.front(),l2;dq.pop_front();
	l2=dq.front();dq.pop_front();
	dq.push_back(l1^l2);
	dis[x]=1;
	dfs(x+1);
	dq.pop_back();
	dq.push_front(l2),dq.push_front(l1);
	int r1=dq.back(),r2;dq.pop_back();
	r2=dq.back();dq.pop_back();
	dq.push_front(r1^r2);
	dis[x]=2;
	dfs(x+1);
	dq.pop_front();
	dq.push_back(r2),dq.push_back(r1);
	return;
}                           
void solve(){
	fl=false;
	while(!dq.empty())dq.pop_back();
	//cout<<"a";
	for(int i=1;i<=n;i++)dq.push_back(a[i]);
	//cout<<"b";
	dfs(1);
	//cout<<"c";
	//cout<<fl<<" ";
	if(fl==false)cout<<"No\n"; 
}                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		int xora=0,xorb=0;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		//for(int i=1;i<=n;i++)cout<<a[i]<<" ";cout<<"\n";
		//for(int i=1;i<=m;i++)cout<<b[i]<<" ";cout<<"\n";
		if(c<3)solve();
		else if(c==3){
			for(int i=1;i<=n;i++)xora^=a[i];
			if(xora==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<"1 ";
				cout<<"\n";
			}
			else cout<<"No\n";}
		else {
			for(int i=1;i<=n;i++)xora^=a[i];
			for(int i=1;i<=m;i++)xorb^=b[i];
			if(xora!=xorb)cout<<"No\n";
			else cout<<"Yes\n";}
	}
	
	return 0;
}
