#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=300;
int c,t,n,m,a[N],b[N];
list<int>qq;
vector<int>ps;
int can=0;
void dfs(int len){
	if(len==m){
		int i=1,ff=1;
		for(int x:qq){
			if(x!=b[i]){
				ff=0;break;
			}
			i++;
		}
		if(ff){
			can=1;
			printf("Yes\n");
			for(int x:ps)printf("%d ",x);
			puts("");
		}
		return;
	}
	ps.emplace_back(1);
	int t1=qq.front(),t2;
	qq.pop_front();t2=qq.front();qq.pop_front();
	qq.emplace_back(t1^t2);
	dfs(len-1);
	qq.emplace_front(t2);qq.emplace_front(t1);qq.pop_back();
	ps.pop_back();
	if(can)return;
	ps.emplace_back(2);
	t1=qq.back();qq.pop_back();t2=qq.back();qq.pop_back();
	qq.emplace_front(t1^t2);
	dfs(len-1);
	qq.emplace_back(t2);qq.emplace_back(t1);qq.pop_front();
	ps.pop_back();
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d",&n,&m);
		int yh1=0,yh2=0;
		for(int i=1;i<=n;i++)scanf("%d",&a[i]),yh1^=a[i];
		for(int i=1;i<=m;i++)scanf("%d",&b[i]),yh2^=b[i];
		if(yh1!=yh2){
			printf("No\n");continue;
		}
		qq.clear();
		for(int i=1;i<=n;i++)qq.emplace_back(a[i]);
		can=0;
		dfs(n);
		if(!can){
			printf("No\n");continue;
		}
	}
	return 0;
}
/*
for faith
for future
*/