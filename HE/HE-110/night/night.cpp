#include<bits/stdc++.h>
using namespace std;
constexpr int N=251;
int Id,T,n,m,a[N],b[N],sum,pl[N],fl,p[N];
bool check(){
	static deque<int>q;
	while(!q.empty())
		q.pop_back();
	for(int i=1;i<=n;i++)
		q.push_back(a[i]);
	for(int i=1;i<=n-m;i++){
		int a,b;
		if(pl[i]==1){
			a=q.front();
			q.pop_front();
			b=q.front();
			q.pop_front();
			q.push_back(a^b);
		}
		else{
			a=q.back();
			q.pop_back();
			b=q.back();
			q.pop_back();
			q.push_front(a^b);
		}
	}
	for(int i=1;i<=m;i++){
		if(q.front()!=b[i])
			return 0;
		q.pop_front();
	}
	return 1;
}
void dfs(int st){
	if(st>n-m){
		if(check()){
			fl=1;
			for(int i=1;i<st;i++)
				p[i]=pl[i];
		}
		return;
	}
	pl[st]=1;
	dfs(st+1);
	pl[st]=2;
	dfs(st+1);
	return;
}
void Main(){
	cin>>n>>m;
	sum=0;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		sum^=a[i];
	}
	for(int i=1;i<=m;i++)
		cin>>b[i];
	if(m==1){
		if(b[1]==sum){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
				cout<<1<<" \n"[i==n-m];
		}
		else
			cout<<"No\n";
		return;
	}
	fl=0;
	dfs(1);
	if(fl){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)
			cout<<p[i]<<" \n"[i==n-m];
	}
	else
		cout<<"No\n";
	return;
}
int main(){
	freopen("night.in","r",stdin),
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(nullptr),cout.tie(nullptr);
	for(cin>>Id>>T;T;T--)
		Main();
	return 0;
}
