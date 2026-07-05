#include<bits/stdc++.h>
using namespace std;
int n,m;
int c,t;
int a[100005],b[100005];
int cc[100005];
bool flag=0;
bool check(int front){
	for(int i=1;i<=m;i++){
		if(a[front+i-1]!=b[i])return 0;
	}
	return 1;
}
void dfs(int front,int last){
	if(last-front+1==m){
		if(check(front)){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<cc[i]<<" ";
			cout<<endl;
			flag=1;
			return;
		}
	}
	if(flag)return;
	int x=a[front],y=a[front+1];
	a[last+1]=x^y;
	cc[n-last+front]=1;
	dfs(front+2,last+1);
	a[front]=x,a[front+1]=y;
	x=a[last],y=a[last-1];
	a[front-1]=x^y;
	cc[n-last+front]=2;
	dfs(front-1,last-2);
	a[last]=x,a[last-1]=y;
}
void work1(){
	flag=0;
	dfs(n+1,n*2);
	if(!flag)cout<<"No\n";
}
void work2(){
	int ans=0;
	for(int i=1;i<=n;i++){
		ans=ans^a[i+n];
	}
	if(ans==b[1]){
		cout<<"Yes\n";
		for(int i=1;i<n;i++){
			cout<<1<<" ";
		}
		cout<<endl;
	}
	else{
		cout<<"No\n";
	}
}
void work3(){
	int ans=0,ans1=0;
	for(int i=1;i<=n;i++){
		ans=ans^a[i+n];
	}
	for(int i=1;i<=m;i++){
		ans1=ans1^b[i];
	}
	if(ans!=ans1)cout<<"No\n";
	else{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++){
			cout<<rand()%2+1<<" ";
		}
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	srand(time(NULL));
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[n+i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(n<=16)work1();
		else if(m==1)work2();
		else work3();
	}
	return 0;
}
