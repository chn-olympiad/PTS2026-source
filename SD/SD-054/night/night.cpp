#include<bits/stdc++.h>
using namespace std;
const int N=255;
int cas,T;
int a[N],b[N],c[N],t,n,m;
void solve3(){
	int x=0;
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		x^=a[i];
	}
	cin>>t;
	if(x==t){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<"1 ";
		cout<<'\n';
	}
	else cout<<"No\n";
}
deque<int>qa;
int cho[N],len;
bool f;
void dfs(int now){
	if(now==n-m+1){
		if(f)return;
		qa.clear();
		for(int i=1;i<=n;i++)qa.push_back(a[i]);
		for(int i=1;i<=n-m;i++){
			if(cho[i]==1){
				int x=qa.front();qa.pop_front();
				int y=qa.front();qa.pop_front();
				qa.push_back(y^x);
			}
			else{
				int x=qa.back();qa.pop_back();
				int y=qa.back();qa.pop_back();
				qa.push_front(y^x);
			}
		}
		len=0;
		while(!qa.empty()){
			c[++len]=qa.front();
			qa.pop_front();
		}
		for(int i=1;i<=m;i++){
			if(c[i]!=b[i])return;
		}
		cout<<"Yes\n";
		f=1;
		for(int i=1;i<=n-m;++i)cout<<cho[i]<<' ';
		cout<<'\n';
		return;
	}
	cho[now]=1;dfs(now+1);
	cho[now]=2;dfs(now+1);
}
void solve1(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int j=1;j<=m;j++){
		cin>>b[j];
	}
	dfs(1);
	if(!f)cout<<"No\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>cas>>T;
	if(cas==3){
		while(T--)solve3();
	}
	else{
		while(T--){
			f=0;
			solve1();
		}
	}
	return 0;
}

