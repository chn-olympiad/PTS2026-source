#include<bits/stdc++.h>
using namespace std;
#define N 5555
#define int long long
void open(string s){
	freopen((s+".in").c_str(),"r",stdin);
	freopen((s+".out").c_str(),"w",stdout);
}
const int mod=998244353;
int tid,t,n,m,a[N],b[N],f;
deque<int>q;
vector<int>op;
void dfs(int id){
	if(f)return;
	if(id>=n-m){
		for(int i=1;i<=m;i++)
			if(q[i-1]!=b[i])return;
		cout<<"Yes"<<endl;
		for(auto i:op)
			cout<<i<<' ';
		cout<<endl;
		f=1;
		return;
	}
	op.push_back(1);
	int a=q[0],b=q[1];
	q.pop_front(),q.pop_front(),q.push_back(a^b);
	dfs(id+1);
	q.pop_back(),q.push_front(b),q.push_front(a);
	op.back()=2;
	a=q.back(),q.pop_back(),b=q.back(),q.pop_back(),q.push_front(a^b);
	dfs(id+1);
	q.pop_front(),q.push_back(b),q.push_back(a);
	op.pop_back();
}
signed main(){
	open("night");
	cin>>tid>>t;
	while(t--){
		f=0;
		cin>>n>>m;
		while(q.size())q.pop_back();
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		int s=0;
		for(int i=1;i<=n;i++)s^=a[i];
		for(int i=1;i<=m;i++)s^=b[i];
		if(s){cout<<"No"<<endl;continue;}
		if(m==1){
			cout<<"Yes"<<endl;
			for(int i=1;i<n;i++)
				cout<<1<<' ';
			cout<<endl;
		}else if(n-m<=24){
			for(int i=1;i<=n;i++)
				q.push_back(a[i]);
			dfs(0);
			if(!f)cout<<"No"<<endl;
		}else{
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++)
				cout<<1<<' ';
			cout<<endl;
		}
	}
	return 0;
}
