#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,m;
int a[114514];
int b[114514];
int num[114514];
bool flag;
inline void check(){
	deque<int> q;
	for(int i=1;i<=n;i++)q.push_back(a[i]);
	for(int i=1;i<=n-m;i++){
		if(num[i]==1){
			int sum=0;
			sum^=q.front();
			q.pop_front();
			sum^=q.front();
			q.pop_front();
			q.push_back(sum);
		}
		else{
			int sum=0;
			sum^=q.back();
			q.pop_back();
			sum^=q.back();
			q.pop_back();
			q.push_front(sum);
		}
	}
	for(int i=1;i<=m;i++){
		if(q.front()!=b[i])return;
		q.pop_front();
	}
	flag=true;
	return;
}
void dfs(int p,int c){
	if(flag)return;
	if(c==p+1){
		check();
		return;
	}
	num[c]=1;
	dfs(p,c+1);
	if(flag)return;
	num[c]=2;
	dfs(p,c+1);
} 
inline void solve1(){
	int t;
	cin>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		flag=(n==m);
		dfs(n-m,1);
		if(flag){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++)cout<<num[i]<<" ";
			cout<<endl;
		}
		else{
			cout<<"No"<<endl;
		}
	}
}
inline void solve2(){
	int t;
	cin>>t;
	while(t--){
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		int sum=0,sum2=0;
		for(int i=1;i<=n;i++)sum^=a[i];
		for(int i=1;i<=m;i++)sum2^=b[i];
		if(sum==sum2){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++)cout<<1<<" ";
			cout<<endl;
		}
		else{
			cout<<"No"<<endl;
		}
	}
}
main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c;
	cin>>c;
	if(c==1||c==2)solve1();
	if(c==3)solve2();
	if(c>=4)solve2();
	return 0;
}
