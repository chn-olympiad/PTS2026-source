#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll c,T,n,m,a[255],b[255],stk[255],top,c2[255],ans[255];
deque<ll> q;
bool flag;
void dfs(int dep){
	if(dep==n-m+1){
		top=0;
		while(!q.empty()){
			stk[++top]=q.front();
			q.pop_front();
//			cout <<stk[top]<<" ";
		}
//		cout <<" ";
		bool f=1;
		for(int i=1;i<=m;i++){
			if(stk[i]!=b[i])f=0;
		}
//		cout <<f<<" "<<c2[1]<<"\n";
		if(f&&!flag){
			flag=1;
			for(int i=1;i<=n-m;i++)ans[i]=c2[i];
		}
		for(int i=1;i<=m;i++)q.push_back(stk[i]);
		return;
	}
	ll x=q.front();
	q.pop_front();
	ll y=q.front();
	q.pop_front();
	q.push_back(x^y);
	c2[dep]=1;
	dfs(dep+1);
	q.pop_back();
	q.push_front(y);
	q.push_front(x);
//	cout <<q.size()<<"\n";
	x=q.back();
	q.pop_back();
	y=q.back();
	q.pop_back();
	q.push_front(x^y);
	c2[dep]=2;
	dfs(dep+1);
	q.pop_front();
	q.push_back(y);
	q.push_back(x);
}
void print(int i,int j){
	ll sum4=i-1,sum5=n-j;
	flag=1;
	cout <<"Yes\n";
	for(int i=1;i<=top;i++){
		if(stk[i]==1){
			for(int j=1;j<=sum4/2;j++)cout <<1<<" ";
			sum5+=sum4/2;
			sum4=sum4%2;
		}else{
			for(int j=1;j<=sum5/2;j++)cout <<2<<" ";
			sum4+=sum5/2;
			sum5=sum5%2;
		}
	}
	cout <<"\n";
}
void solve(){
	cin >>n>>m;
	for(int i=1;i<=n;i++)cin >>a[i];
	for(int i=1;i<=m;i++)cin >>b[i];
	while(!q.empty())q.pop_back();
	for(int i=1;i<=n;i++)q.push_back(a[i]);
	flag=0;
	if(m==1){
		ll sum=0;
		for(int i=1;i<=n;i++)sum^=a[i];
		if(sum!=b[1])cout <<"No\n";
		else{
			cout <<"Yes\n";
			for(int i=1;i<=n-m;i++)cout <<1<<" ";
			cout <<"\n";
		}
		return;
	}
	dfs(1);
	if(flag){
		cout <<"Yes\n";
		for(int i=1;i<=n-m;i++)cout <<ans[i]<<" ";
		cout <<"\n";
	}else{
		cout <<"No\n";
	}
}
int main(){
    freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >>c>>T;
	while(T--){
		solve();
	}
}
