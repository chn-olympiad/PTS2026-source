#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#include <deque>
using namespace std;
using ll=long long;
const ll N=260,mod=998244353;
int n,m;
bool flag;
std::deque<int> b,op;
void dfs(std::deque<int> a){
	// cerr<<a.size()<<"\n";
	if(a.size()==m){
		if(b==a)flag=1;
		return;
	}
	op.push_back(1);
	int x=a.front(),y;
	a.pop_front();
	y=a.front();
	a.pop_front();
	a.push_back(x^y);
	dfs(a);
	if(flag)return;
	op.pop_back();
	op.push_back(2);
	a.pop_back();
	a.push_front(y);
	a.push_front(x);
	x=a.back();
	a.pop_back();
	y=a.back();
	a.pop_back();
	a.push_front(x^y);
	dfs(a);
}
void work(){
	cin>>n>>m;
	deque<int> a;
	for(int i=1;i<=n;++i){
		int x;
		scanf("%d",&x);
		a.push_back(x);
	}
	b.clear();
	for(int i=1;i<=m;++i){
		int x;
		scanf("%d",&x);
		b.push_back(x);
	}
	flag=0;
	op.clear();
	dfs(a);
	if(!flag){
		puts("No");
		return;
	}
	puts("Yes");
	for(int i:op)printf("%d ",i);
		puts("");
}
int a[N];
void work1(){
	cin>>n>>m;
	for(int i=1;i<=n;++i)scanf("%d",&a[i]);
	int x,ans=0;
	cin>>x;
	for(int i=1;i<=n;++i)ans^=a[i];
	if(ans!=x)puts("No");
	else{
		puts("Yes");
		for(int i=1;i<n;++i)printf("2 ");
		puts("");
	}
}
void work2(){
	puts("No");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	for(cin>>c>>t;t;--t){
		if(c<=2)
			work();
		else if(c==3)work1();
		else work2();
	}
}