#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<queue>
#include<algorithm>
#define ll long long
using namespace std;
const int N=255;
int n,m;
int a[N],b[N];
deque<int> q;
vector<int> op;
int flag=0;
void dfs(int len){
	if(flag) return ;
	if(len==m){
		int fl=1;
		for(int i=1;i<=m;i++){
			if(q[i-1]!=b[i]){
				fl=0;
				break;
			}
		}
		if(fl){
			flag=1;
			cout<<"Yes\n";
			for(int i=0;i<op.size();i++){
				cout<<op[i]<<' ';
			}
		}
		return ;
	}
	op.push_back(1);
	int t1=q.front();
	q.pop_front();
	int t2=q.front();
	q.pop_front();
	q.push_back(t1^t2);
	dfs(len-1);
	op.pop_back();
	op.push_back(2);
	q.pop_back();
	q.push_front(t2);
	q.push_front(t1);
	t1=q.back();
	q.pop_back();
	t2=q.back();
	q.pop_back();
	q.push_front(t1^t2);
	dfs(len-1);
	op.pop_back();
	q.pop_front();
	q.push_back(t2);
	q.push_back(t1);
}
void solve1(){
	while(!q.empty()) q.pop_back();
	for(int i=1;i<=n;i++){
		q.push_back(a[i]);
	}
	dfs(n);
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		flag=0;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(C<=2){
			solve1();
			if(!flag) cout<<"No";
			cout<<'\n';
		}
		else if(C<=3){
			int sum=0;
			for(int i=1;i<=n;i++) sum^=a[i];
			if(sum==b[1]){
				cout<<"Yes"<<'\n';
				cout<<1<<'\n';
			}
			else{
				cout<<"No"<<'\n';
			}
		}
		else{
			solve1();
			if(!flag) cout<<"No";
			cout<<'\n';
		}
	}
	return 0;
}
