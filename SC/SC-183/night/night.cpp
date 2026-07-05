#include<bits/stdc++.h>
using namespace std;

const int N=255;
int n,m,a[N],b[N];
vector<int> opt;
int c[N];
bool fgg=0;

void dfs(int x){
	if(x==n-m+1){
		list<int> l;
		for(int i=1;i<=n;i++) l.push_back(a[i]);
		for(int i:opt){
			if(i==1){
				int x=l.front();l.pop_front();
				int y=l.front();l.pop_front();
				l.push_back(x^y);
			}
			else{
				int x=l.back();l.pop_back();
				int y=l.back();l.pop_back();
				l.push_front(x^y);
			}
		}
		bool fg=0;
		for(int i=1;i<=m;i++){
			int x=l.front();l.pop_front();
			if(b[i]!=x){
				fg=1;
				break;
			}
		}
		if(!fg){
			fgg=1;
			cout<<"Yes"<<endl;
			for(int i:opt) cout<<i<<' ';
			cout<<endl;
		}
		return;
	}
	opt.push_back(1);
	dfs(x+1);
	opt.pop_back();
	if(fgg) return;
	opt.push_back(2);
	dfs(x+1);
	opt.pop_back();
}

void solve1(){
	fgg=0;
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	opt.clear();
	dfs(1);
	if(!fgg){
		cout<<"No"<<endl;
	}
}
void solve2(){
	cin>>n>>m;
	int xo=0;
	for(int i=1;i<=n;i++){
		int x;cin>>x;
		xo^=x;
	}
	for(int i=1;i<=m;i++){
		int x;cin>>x;
		xo^=x;
	}
	if(xo) cout<<"No"<<endl;
	else{
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++) cout<<1<<' ';
		cout<<endl;
	}
}

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int _,T;cin>>_>>T;
	if(1<=_&&_<=2) while(T--) solve1();
	else while(T--) solve2();
	return 0;
}