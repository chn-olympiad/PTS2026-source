#include<bits/stdc++.h>
using namespace std;
const int N=255;

int n,m;
int a[N],b[N];
int l[N];

bool dfs(int x){
	if(x==n-m+1){
		deque<int> q;
		for(int i=1;i<=n;i++)
			q.push_back(a[i]);
		for(int i=1;i<=n-m;i++){
			int x,y;
			if(l[i]==1){
				x=q.front();
				q.pop_front();
				y=q.front();
				q.pop_front();
				q.push_back(x^y);
			}else{
				x=q.back();
				q.pop_back();
				y=q.back();
				q.pop_back();
				q.push_front(x^y);
			}
		}
		for(int i=1;i<=m;i++){
			if(q.front()!=b[i])return false;
			q.pop_front();
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)
			cout<<l[i]<<' ';
		cout<<'\n';
		return true;
	}
	l[x]=1;
	if(dfs(x+1))return true;
	l[x]=2;
	if(dfs(x+1))return true;
	return false;
}

void Solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	for(int i=1;i<=m;i++)
		cin>>b[i];
	if(!dfs(1))cout<<"No\n";
}

void Solve2(){
	cin>>n>>m;
	int sum=0;
	for(int i=1;i<=n;i++)
		cin>>a[i],sum^=a[i];
	cin>>b[1];
	if(sum==b[1]){
		cout<<"Yes\n";
		for(int i=1;i<=n-1;i++)
			cout<<"1 ";
		cout<<'\n';
	}else{
		cout<<"No\n";
	}
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		if(c==3)Solve2();
		else Solve();
	}
	return 0;
}