#include<bits/stdc++.h>
using namespace std;
int c,T;
int n,m;
int a[255],b[255];
int tmp[255];
deque<int>q;
bool dfs(int x){
	if(x==n-m+1){
		for(int i=1;i<=n;i++)q.push_back(a[i]);
		for(int i=1;i<=n-m;i++){
			int x,y;
			if(tmp[i]==1){
				x=q.front();q.pop_front();
				y=q.front();q.pop_front();
				q.push_back(x^y);
			}
			if(tmp[i]==2){
				x=q.back();q.pop_back();
				y=q.back();q.pop_back();
				q.push_front(x^y);
			}
		}
		int tot=0,f=1;
		while(!q.empty()){
			int x=q.front();
			q.pop_front();
			tot++;
			if(x!=b[tot])f=0;
		}
		return f;
	}
	tmp[x]=1;
	if(dfs(x+1))return 1;
	tmp[x]=2;
	return dfs(x+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(c==3){
			int sum=0;
			for(int i=1;i<=n;i++)sum^=a[i];
			if(sum!=b[1])cout<<"No\n";
			else{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<1<<' ';
				cout<<'\n';
			}
			continue;
		}
		if(c<=2){
			if(dfs(1)){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<tmp[i]<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
