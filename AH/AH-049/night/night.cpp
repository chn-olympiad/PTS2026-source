#include<iostream>
#include<cstdio>
using namespace std;
const int N = 1000;
int n,m,k;
bool ifend;
int a[N],b[N],opt[N],d[N];
void dfs(int cur){
	if(ifend) return;
	if(cur == k+1){
		for(int i=1;i<=n;i++){
			d[i+n] = a[i+n];
		}
		int top = n+1,tail = n*2;
		for(int i=1;i<=k;i++){
			if(opt[i] == 1){
				d[++tail] = (d[top] ^ d[top+1]);
				top += 2;
			}else if(opt[i] == 2){
				d[--top] = (d[tail] ^ d[tail-1]);
				tail -= 2;
			}
		}
		int ok = 1;
		for(int i=top;i<=tail;i++){
			if(d[i] != b[i-top+1]){
				ok = 0;
				break;
			}
		}
		if(ok){
			printf("Yes\n%d",opt[1]);
			for(int i=2;i<=k;i++){
				printf(" %d",opt[i]);
			}
			printf("\n");
			ifend = true;
		}
		return;
	}
	opt[cur] = 1;
	dfs(cur+1);
	opt[cur] = 2;
	dfs(cur+1);
}
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c,T;
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i+n]);
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
		}
		if(n < m){printf("No\n"); continue;}
		if(n == m){
			int ok = 1;
			for(int i=1;i<=n;i++){
				if(a[i+n] != b[i]){
					ok = 0;
					break;
				}
			}
			if(ok)printf("Yes\n\n");
			else printf("No\n");
			continue;
		}
		k = n-m; ifend = false;
		dfs(1);
		if(!ifend) printf("No\n");            
	}
	return 0;
}
