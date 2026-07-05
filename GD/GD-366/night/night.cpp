#include<bits/stdc++.h>
using namespace std;
const int maxn = 260;
int a[maxn],b[maxn];
deque<int> dq;
int n,m;
vector<int> ans;
bool dfs(int x){
	if(x > n - m){
		if(dq == deque<int>(b+1,b+m+1)){
			puts("Yes");
			for(int i:ans)printf("%d ",i);
			puts("");
			return true;
		}
		return false;
	}
	int v1 = dq.back();
	dq.pop_back();
	int v2 = dq.back();
	dq.pop_back();
	dq.push_front(v1 ^ v2);
	ans.push_back(2);
	if(dfs(x + 1))return true;
	dq.pop_front();
	dq.push_back(v1);
	dq.push_back(v2);
	v1 = dq.front();
	dq.pop_front();
	v2 = dq.front();
	dq.pop_front();
	dq.push_back(v1 ^ v2);
	ans.back() = 1;
	if(dfs(x + 1))return true;
	dq.push_front(v1);
	dq.push_front(v2);
	dq.pop_back();
	ans.pop_back();
	return false;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d",&n,&m);
		int x1 = 0;
		for(int i = 1;i <= n;i++){
			scanf("%d",a+i);
			x1 ^= a[i];
		}
		int x2 = 0;
		for(int i = 1;i <= m;i++){
			scanf("%d",b+i);
			x2 ^= b[i];
		}
		if(x1 != x2){
			puts("No");
			continue;
		}
		if(m == 1){
			puts("Yes");
			for(int i = m + 1;i <= n;i++){
				putchar('1'); 
				putchar(' ');
			}
			puts("");
			continue;
		}
		if(n <= 16 && m <= 16){
			ans.clear();
			dq = deque<int>(a+1,a+n+1);
			if(!dfs(1))puts("No");
		}
	} 
}
