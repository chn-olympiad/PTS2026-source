#include<iostream>
#include<deque>
using namespace std;
const int N=255;
int c,T,n,m,a[N],b[N],ans[N];
deque<int> q;
bool flag;
bool check(){
	while(q.size())q.pop_front();
	for(int i=1;i<=n;i++)q.push_back(a[i]);
	for(int i=1;i<=n-m;i++){
		if(ans[i]==1){
			int x=q.front();q.pop_front();
			int y=q.front();q.pop_front();
			q.push_back(x^y);
		}else{
			int x=q.back();q.pop_back();
			int y=q.back();q.pop_back();
			q.push_front(x^y);
		}
	}
	for(int i=1;i<=m;i++){
		if(q.front()!=b[i])return false;
		q.pop_front();
	}
	return true;
}
void dfs(int x){
	if(x>n-m){
		if(check())flag=true;
		return ;
	}
	ans[x]=1;
	dfs(x+1);
	if(flag)return ;
	ans[x]=2;
	dfs(x+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;flag=false;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m==1){
			int s=0;
			for(int i=1;i<=n;i++)s^=a[i];
			if(s==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<"1 ";
				cout<<"\n";
			}else cout<<"No\n";
		}else{
			dfs(1);
			if(flag){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<ans[i]<<" ";
				cout<<"\n";
			}else cout<<"No\n";
		}
	}
	return 0;
}

