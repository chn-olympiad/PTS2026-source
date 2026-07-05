#include<bits/stdc++.h>
using namespace std;
const int N=255;
int n,m,a[N],b[N];
namespace brute_force {
	deque<int>que;
	inline void solve() {
		for(int S=0;S<(1<<(n-m));S++) {
			for(;!que.empty();que.pop_back());
			for(int i=1;i<=n;i++)
				que.push_back(a[i]);
			for(int i=1;i<=n-m;i++) {
				if((S>>(i-1))&1) {
					int u=que.front();que.pop_front();
					int v=que.front();que.pop_front();
					que.push_back(u^v);
				}
				else {
					int u=que.back();que.pop_back();
					int v=que.back();que.pop_back();
					que.push_front(u^v);
				}
			}
			bool flag=true;
			for(int i=1;i<=m;i++) {
				int u=que.front();que.pop_front();
				if(b[i]!=u){flag=false;break;}
			}
			if(flag) {
				puts("Yes");
				for(int i=1;i<=n-m;i++)
					printf("%d ",2-((S>>(i-1))&1));
				puts("");return;
			}
		}
		puts("No");return;
	}
}
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int id,T;scanf("%d %d",&id,&T);
	for(;T--;) {
		scanf("%d %d",&n,&m);
		for(int i=1;i<=n;i++)scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)scanf("%d",&b[i]);
		if(n-m<=16){brute_force::solve();continue;}
		int xorA=0,xorB=0;
		for(int i=1;i<=n;i++)xorA^=a[i];
		for(int i=1;i<=m;i++)xorB^=b[i];
		if(xorA==xorB) {
			puts("Yes");
			for(int i=1;i<=n-m;i++)
				printf("1 ");puts("");
		}
		else puts("No");
	}
	return 0;
}
