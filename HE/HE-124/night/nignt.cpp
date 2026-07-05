#include<bits/stdc++.h>
using namespace std;
const int MXN=255;
int C,T,n,m,a[MXN],b[MXN],path[MXN];
deque<int>dq;
bool dfs(int siz){
	if(siz==m){
		for(int i=0;i<m;i++){
			if(dq[i]!=b[i])return false;
		}
		puts("Yes");
		for(int i=0;i<n-m;i++)cout<<path[i]<<' ';
		cout<<endl;
		return true;
	}
	int t1=dq[0],t2=dq[1];
	dq.pop_front();
	dq.pop_front();
	dq.push_back(t1^t2);
	path[n-siz]=1;
	bool res=dfs(siz-1);
	dq.pop_back();
	dq.push_front(t2);
	dq.push_front(t1);
	if(res)return true;
	t1=dq.back();
	t2=dq[dq.size()-2];
	dq.pop_back();
	dq.pop_back();
	dq.push_front(t1^t2);
	path[n-siz]=2;
	res=dfs(siz-1);
	dq.pop_front();
	dq.push_back(t2);
	dq.push_back(t1);
	return res;
}
void run(){
	cin>>n>>m;
	for(int i=0;i<n;i++)cin>>a[i];
	for(int i=0;i<m;i++)cin>>b[i];
	if(m==1){
		int x=0;
		for(int i=0;i<n;i++)x^=a[i];
		if(x!=b[0]){
			puts("No");
			return;
		}
		puts("Yes");
		for(int i=1;i<n;i++)cout<<"1 ";
		cout<<endl;
		return;
	}
	dq.resize(n);
	for(int i=0;i<n;i++)dq[i]=a[i];
	if(!dfs(n))puts("No");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	while(T--){
		run();
	}
	return 0;
}

