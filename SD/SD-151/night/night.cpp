#include<bits/stdc++.h>
using namespace std;
int n,m;
const int N=300;
int a[N],b[N];
deque<int>dq;
int stk[N],top;
bool f;
void dfs(int p){
	if(p==n-m){
		int j=1;
		for(int v:dq){
			if(b[j]!=v)return;
			j++;
		}f=1;
		cout<<"Yes\n";
		for(int i=1;i<=top;i++){
			cout<<stk[top]<<' ';
		}
		cout<<'\n';
		return;
	}int l1=dq.front();dq.pop_front();
	int l2=dq.front();dq.pop_front();
	dq.push_back(l1^l2),stk[++top]=1;
	if(f==0)dfs(p+1);
	dq.pop_back();
	dq.push_front(l2),dq.push_front(l1);
	top--;
	stk[++top]=2;
	int r1=dq.back();dq.pop_back();
	int r2=dq.back();dq.pop_back();
	dq.push_front(r1^r2);
	if(f==0)dfs(p+1);
	dq.pop_front();
	dq.push_back(r2);
	dq.push_back(r1);
	top--;
}
void sol(){
	cin>>n>>m;int tmp=0;
	for(int i=1;i<=n;i++){
		cin>>a[i];tmp^=a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
	}
	if(m==1){
		if(tmp==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=(n-m);i++){
				cout<<"1 ";
			}
			cout<<'\n';
		}
		else{
			cout<<"No\n";
		}return;
	}
	if(n<=16){
		dq.clear();
		for(int i=1;i<=n;i++)dq.push_back(a[i]);
		f=0;top=0;
		dfs(0);
		if(f==0){
			cout<<"No\n";
		}
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,t;
	cin>>C>>t;
	while(t--)sol();
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
