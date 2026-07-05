#include <bits/stdc++.h>
using namespace std;
const int N = 260;
int n,m,a[N],b[N];
deque<int> q;
bool check(int x){
	while(!q.empty())q.pop_front();
	for(int i = 1; i <= n; i++)q.push_back(a[i]);
	int f,g;
	for(int i = 0; i < n - m; i++){
		if(!((x >> i) & 1)){
			f = q.front(),q.pop_front();
			g = q.front(),q.pop_front();
			q.push_back(f ^ g);
		}else{
			f = q.back(),q.pop_back();
			g = q.back(),q.pop_back();
			q.push_front(f ^ g);
		}
	}
	for(int i = 1; i <= m; i++){
		if(q.front() != b[i])return false;
		q.pop_front();
	}
	return true;
}
void solve1(){
	for(int i = 0; i < (1 << (n - m)); i++){
		if(check(i)){
			printf("Yes\n");
			for(int j = 0; j < n - m; j++){
				if(!((i >> j) & 1))printf("1 ");
				else printf("2 ");
			}
			printf("\n");
			return;
		}
	}
	printf("No\n");
}
void solve2(){
	int x = 0;
	for(int i = 1; i <= n; i++)x ^= a[i];
	if(x == b[1]){
		printf("Yes\n");
		for(int i = 1; i <= n - m; i++)printf("1 ");
		printf("\n");
	}else printf("No\n");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--){
		//mInit();
		scanf("%d%d",&n,&m);
		for(int i = 1; i <= n; i++)scanf("%d",&a[i]);
		for(int i = 1; i <= m; i++)scanf("%d",&b[i]);
		if(c <= 2)solve1();
		else if(c <= 3)solve2();
		//solve2();
	}
	return 0;
}
