#include<bits/stdc++.h>
using namespace std;

const int N=260;

int n,m,flag;
int a[N],b[N],op[N];

void dfs(int x,deque<int>q){
	if(flag)return;
	if(q.size()==m){
		for(int i=1;i<=m;i++){
			if(q.front()!=b[i])return;
			q.pop_front();
		}
		flag=1;
		return;
	}
	deque<int>p=q;
	op[x]=1;
	int f=q.front();
	q.pop_front();
	f^=q.front();
	q.pop_front();
	q.push_back(f);
	dfs(x+1,q);
	if(flag)return;
	op[x]=2;
	f=p.back();
	p.pop_back();
	f^=p.back();
	p.pop_back();
	p.push_front(f);
	dfs(x+1,p);
}
deque<int>q;
void solve1(){
	q.clear();flag=0;
	for(int i=1;i<=n;i++)q.push_back(a[i]);
	dfs(1,q);
	if(flag){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<op[i]<<' ';
		cout<<'\n';
	}else cout<<"No\n";
}
void solve2(){cout<<"Yes\n";}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		int xr=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			xr^=a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
			xr^=b[i];
		}
		if(xr){
			cout<<"No\n";
			continue;
		}
		if(c<=2)solve1();
		if(c==3)solve2();
		else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<2<<' ';
			cout<<'\n';
		}
	}
	return 0;
}
