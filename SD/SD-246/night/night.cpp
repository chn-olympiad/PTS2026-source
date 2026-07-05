#include<bits/stdc++.h>
using namespace std;
int cc,t,a[255],b[255],n,m,c[255],opt[255],cnt,l[255],cnt2;
bool flag2;
deque<int>q;
void dfs(int x,int f){
	if(x==f+1){
		cnt2=0;
		bool flag=1;
		for(int i=1;i<=m;i++){
			int x=q.front();
			q.pop_front();
			l[++cnt2]=x;
			if(x!=b[i]){
				flag=0;
				break;
			}
		}
		for(int i=1;i<=cnt2;i++)q.push_front(l[i]);
		if(flag)flag2=1;
		return;
	}
	opt[++cnt]=1;
	int xx=q.front();
	q.pop_front();
	int y=q.front();
	q.pop_front();
	q.push_back(xx^y);
	dfs(x+1,f);
	if(flag2)return;
	cnt--;
	opt[++cnt]=2;
	q.push_front(y);
	q.push_front(xx);
	q.pop_back();
	int a=q.back();
	q.pop_back();
	int b=q.back();
	q.pop_back();
	q.push_front(a^b);
	dfs(x+1,f);
	if(flag2)return;
	cnt--;
	q.push_back(b);
	q.push_back(a);
	q.pop_front();
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>cc>>t;
	while(t--){
		cnt=0;
		flag2=0;
		q.clear();
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			q.push_back(a[i]);   
		}
		for(int i=1;i<=m;i++)cin>>b[i];
		dfs(1,n-m);
		if(flag2){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<opt[i]<<' ';
			cout<<'\n';
		}
		else cout<<"No\n";
	}
}
