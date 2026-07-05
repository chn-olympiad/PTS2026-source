#include <bits/stdc++.h>
using namespace std;
const int N=260;
inline int read(){
	int a=0,f=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		a=a*10+c-'0';
		c=getchar();
	}
	return a*f;
}
int id,T,n,m,a[N],b[N];
deque<int> q;
int ans[N],cnt,c[N];
bool dfs(int dep){
	if(dep==n-m){
		for(int i=1;i<=m;i++){
			c[i]=q.front();
			q.pop_front();
		}
		for(int i=1;i<=m;i++){
			q.push_back(c[i]);
		}
		for(int i=1;i<=m;i++){
			if(b[i]!=c[i]){
				return 0;
			}
		}
		cout<<"Yes\n";
		for(int i=1;i<=dep;i++){
			cout<<ans[i]<<" ";
		}
		cout<<'\n';
		return 1;
	}
	int a,b;
	a=q.front(),q.pop_front();
	b=q.front(),q.pop_front();
	q.push_back(a^b);
	ans[dep+1]=1;
	if(dfs(dep+1)) return 1;
	q.pop_back();
	q.push_front(b);
	q.push_front(a);
	a=q.back(),q.pop_back();
	b=q.back(),q.pop_back();
	q.push_front(a^b);
	ans[dep+1]=2;
	if(dfs(dep+1)) return 1;
	q.pop_front();
	q.push_back(b);
	q.push_back(a);
	return 0;
}
void solve1(){
	n=read();
	m=read();
	q.clear();
	for(int i=1;i<=n;i++){
		a[i]=read();
		q.push_back(a[i]);
	}
	for(int i=1;i<=m;i++){
		b[i]=read();
	}
	if(!dfs(0)) cout<<"No\n";
}
void solve2(){
	n=read();
	m=read();
	int cnt=0;
	for(int i=1;i<=n;i++){
		a[i]=read();
		cnt^=a[i];
	}
	b[1]=read();
	if(cnt==b[1]){
		cout<<"Yes\n";
		for(int i=1;i<n;i++){
			cout<<"1 ";
		}
		cout<<'\n';
	}else{
		cout<<"No\n";
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	id=read();
	T=read();
	while(T--){
		if(id<=2){
			solve1();
		}
		if(id==3){
			solve2();
		}
	}
	return 0;
}

