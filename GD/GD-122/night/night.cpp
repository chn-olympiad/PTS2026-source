#include<bits/stdc++.h>
using namespace std;
int read(){
	int s = 0, f = 1;char ch = getchar();
	while(!isdigit(ch)){if(ch == '-')f = -1;ch = getchar();}
	while(isdigit(ch)){s = s * 10 + ch - '0';ch = getchar();}
	return s * f;
}
const int MAXN = 255, MN = 150005;
int c, t, n, m, cnt, flag, a[MAXN], b[MAXN], ans[MAXN];
void calc(){
	deque <int> q;
	for(int i = 1;i <= n;i ++)q.push_back(a[i]);
	for(int i = 1;i <= n - m;i ++){
		if(ans[i] == 1){
			int h = q.front();q.pop_front();
			int g = q.front();q.pop_front();
			q.push_back(g ^ h);
		}
		else{
			int h = q.back();q.pop_back();
			int g = q.back();q.pop_back();
			q.push_front(g ^ h);
		}
	}
	for(int i = 1;i <= m;i ++){
		if(q.front() != b[i])return ;
		q.pop_front();
	}
	flag = 1;
}
void dfs(int x){
	if(flag)return ;
	if(x > (n - m)){
		calc();
		return ;
	}
	cnt ++;
	ans[x] = 2;
	dfs(x + 1);
	if(flag || cnt > MN)return ;
	cnt ++;
	ans[x] = 1;
	dfs(x + 1);
}
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	c = read(), t = read();
	while(t --){
		n = read(), m = read(), flag = 0, cnt = 0;
		int ct = 0, ct2 = 0;
		for(int i = 1;i <= n;i ++)a[i] = read(), ct ^= a[i];
		for(int i = 1;i <= m;i ++)b[i] = read(), ct2 ^= b[i];
		if(ct != ct2){
			puts("No");
			continue;
		}
		if(m == 1){
			puts("Yes");
			for(int i = 1;i <= n - m;i ++)printf("1 ");
			puts("");
			continue;
		}
		if(n <= 16 && m <= 16)MN = 1e7;
		dfs(1);
		if(flag){
			puts("Yes");
			for(int i = 1;i <= n - m;i ++)printf("%d ", ans[i]);
			puts("");
		}
		else puts("No");
	}
	return 0;
}

