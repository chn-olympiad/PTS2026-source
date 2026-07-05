#include<bits/stdc++.h>
using namespace std;
const int N=560,del=260;
int id,t;
int n,m;
int a[N],b[N];
int rem[N];
deque<int> q;

bool check(){
	bool ok=1;
	for(int i=1;i<=m;i++){
		if(q.front()!=b[i]) ok=0;
		a[i]=q.front();
		q.pop_front();
	}
	if(ok) return true;
	for(int i=1;i<=m;i++) q.push_back(a[i]);
	return false;
}

bool dfs(int u){
	if(u>n-m){
		if(check()) return true;
		return false;
	}
	int d1=q.front();
	q.pop_front();
	int d2=q.front();
	q.pop_front();
	q.push_back(d1^d2);
	rem[u]=1;
	if(dfs(u+1)) return true;
	q.pop_back();
	q.push_front(d2),q.push_front(d1);
	
	d2=q.back(),q.pop_back();
	d1=q.back(),q.pop_back();
	q.push_front(d1^d2);
	rem[u]=2;
	if(dfs(u+1)) return true;
	q.pop_front();
	q.push_back(d1),q.push_back(d2);
	
	return false;
}

void solve1(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++) scanf("%d",&a[i]);
	for(int i=1;i<=m;i++) scanf("%d",&b[i]);
	for(int i=1;i<=n;i++) q.push_back(a[i]);
	
	if(dfs(1)){
		puts("Yes");
		for(int i=1;i<=n-m;i++) printf("%d ",rem[i]);
		printf("\n");
	}
	else puts("No");
	
	while(q.size()) q.pop_back();
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&id,&t);
	while(t--){
		solve1();
	}
	return 0;
}
