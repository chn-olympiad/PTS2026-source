//~ #include<bits/stdc++.h>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<iomanip>
#include<cstdio>
#include<string>
#include<vector>
#include<cmath>
#include<ctime>
#include<deque>
#include<queue>
#include<stack>
#include<list>
using namespace std;
constexpr const int N=250,M=250;
int n,m,a[N+1],b[M+1];
namespace Subtask1{
	int op[N+1];
	bool ans=false;
	deque<int>q;
	void dfs(int p){
		if(p>n-m){
			vector<int>s;
			for(int i:q){
				s.push_back(i);
			}
			for(int i=0;i<s.size();i++){
				if(s[i]!=b[i+1]){
					return;
				}
			}
			ans=true;
			return;
		}
		int x=q.back();q.pop_back();
		int y=q.back();q.pop_back();
		int z=x^y;
		q.push_front(z);
		op[p]=2;
		dfs(p+1);
		q.pop_front();
		q.push_back(y);
		q.push_back(x);
		if(ans){
			return;
		}
		x=q.front();q.pop_front();
		y=q.front();q.pop_front();
		z=x^y;
		q.push_back(z);
		op[p]=1;
		dfs(p+1);
		q.pop_back();
		q.push_front(y);
		q.push_front(x);
	}
	void solve(){
		ans=false;
		q.resize(0);
		for(int i=1;i<=n;i++){
			q.push_back(a[i]);
		}
		dfs(1);
		if(ans){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<op[i]<<' ';
			}
			cout<<'\n';
		}else{
			cout<<"No\n";
		}
	}
	int main(int T){
		while(T--){
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			solve();
		}
		return 0;
	}
}
namespace Subtask2{
	void solve(){
		int pl=0;
		for(int i=1;i<=n;i++){
			pl^=a[i];
		}
		if(pl==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;i++){
				cout<<"1 ";
			}
			cout<<'\n';
		}else{
			cout<<"No\n";
		}
	}
	int main(int T){
		while(T--){
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			solve();
		}
		return 0;
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	
	int c,T;
	cin>>c>>T;
	if(c<=2){
		Subtask1::main(T);
	}else if(c==3){
		Subtask2::main(T);
	}else{
		while(T--){
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			if(m==1){
				Subtask2::solve();
			}else{
				Subtask1::solve();
			}
		}
	}
	
	cout.flush();
	
	//~ fclose(stdin);
	//~ fclose(stdout);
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

Yes

Yes
2
Yes
1 1
No
Yes
2 1 2 1 1
*/
