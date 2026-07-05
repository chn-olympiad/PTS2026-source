#include<bits/stdc++.h>
using namespace std;
const int maxn=250;
int c,t,n,m;
int a[maxn],b[maxn],ans[maxn];
bool f=0;
bool work(){
	bool flag=1;
	deque<int>q;
	for(int i=1;i<=n;i++)q.push_back(a[i]); 
	for(int i=1;i<=n-m;i++){
		int x1,x2;
		if(ans[i]==1){
			x1=q.front();q.pop_front();
			x2=q.front();q.pop_front();
			q.push_back(x1^x2);
		}
		else{
			x1=q.back();q.pop_back();
			x2=q.back();q.pop_back();
			q.push_front(x1^x2); 
		}
	}
	for(int i=1;i<=m;i++){
		if(q.front()!=b[i]){
			flag=0;
			break;
		}
		q.pop_front();
	}
	if(flag)return 1;
	return 0;
}

void dfs(int x){
	if(x==n-m){
		if(work()){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++)cout<<ans[i]<<" ";
			cout<<endl;
			f=1;
		}
		return;
	}
	ans[x+1]=1;
	dfs(x+1);
	if(f==1)return;
	ans[x+1]=2;
	dfs(x+1);
	if(f==1)return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		memset(ans,0,sizeof(ans));
		f=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		dfs(0);
		if(f==1)continue;
		cout<<"No"<<endl;
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
} 
