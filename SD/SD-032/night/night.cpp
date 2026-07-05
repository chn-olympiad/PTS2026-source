#include <bits/stdc++.h>
using namespace std;
const int N=260;
int n,m,a[N],b[N],c[N];
int v[N];
deque<int> q;
bool fl;
void dfs(int nw){
	if(nw==n-m+1){
		if(!fl) return ;
		q.clear();
		for(int i=1;i<=n;++i) q.push_back(a[i]);
		for(int i=1;i<=n-m;++i){
			if(v[i]==1){
				int x=q.front();
				q.pop_front();
				int y=q.front();
				q.pop_front();
				q.push_back(x^y);
			}
			else{
				int x=q.back();
				q.pop_back();
				int y=q.back();
				q.pop_back();
				q.push_front(x^y);
			}
		}
		int len=0;
//		memset(c,0,sizeof c);
		while(!q.empty()){
			c[++len]=q.front();
			q.pop_front();
		}
//		for(int i=1;i<=n-m;++i) cout<<v[i]<<" ";
		for(int i=1;i<=m;++i){
			if(b[i]!=c[i]){
				fl=0;
				return ;
			}
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;++i) cout<<v[i]<<" ";
		cout<<"\n";
		return ;
	}
	v[nw]=1;dfs(nw+1);
	v[nw]=2;dfs(nw+1);
}
int main(){
//	freopen("night.in","r",stdin);
//	freopen("night.out","w",stdout);
	int c,T;
	cin>>c>>T;
	if(c==3){
		while(T--){
			int Xor=0;
			cin>>n>>m;
			for(int i=1;i<=n;++i) cin>>a[i],Xor^=a[i];
			cin>>b[1];
			if(Xor!=b[1]) cout<<"No\n";
			else{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;++i) cout<<"1 ";
				cout<<"\n";
			}
		}
		return 0;
	}
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;++i) cin>>a[i];
		for(int i=1;i<=m;++i) cin>>b[i];
		fl=1;
		dfs(1);
		if(!fl) cout<<"No\n";
	}
	return 0;
}
/*
1 1
3 2
3 4 2
6 3

1 1
7 2
3 3 5 6 1 2 8
11 3
*/
