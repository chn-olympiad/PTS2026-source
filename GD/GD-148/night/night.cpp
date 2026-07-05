#include<bits/stdc++.h>
#define N 260
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
#define INF 0x3f3f3f3f
#define lowbit(x) (x&-x)
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
using namespace std;
int _,T,n,m;
int a[N],b[N];
int tmp[N],front,tail;
int op[N],ans[N];bool flag;
void dfs(int dep){
//	printf("now:");
//	for(int i = front;i <= tail;++i)printf("[%d]",tmp[i]);printf("\n");
	if(tail - front + 1 == m){
		for(int i = 1;i <= m;++i)if(tmp[front + i - 1] != b[i])return ;
		flag = 1;
		for(int i = 1;i <= n-m;++i)ans[i] = op[i];
		return ;
	}
	int s1,s2;
	// ×ó²àµÝ¹é
	s1 = tmp[front],s2 = tmp[front+1];
	op[dep] = 1,tmp[++tail] = (s1^s2);front += 2;
	dfs(dep+1);
	front -= 2;tmp[front] = s1,tmp[front+1] = s2;--tail;
	if(flag)return ;
	// ÓÒ²àµÝ¹é
	s1 = tmp[tail-1],s2 = tmp[tail];
	op[dep] = 2,tmp[--front] = (s1^s2);tail -= 2;
	dfs(dep+1);
	tail += 2;tmp[tail-1] = s1,tmp[tail] = s2;++front;
}

int main(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);
	cin >> _ >> T;
	while(T--){cin >> n >> m;
		int sum1 = 0,sum2 = 0;flag = 0;
		for(int i = 1;i <= n;++i)cin >> a[i],sum1 ^= a[i];
		for(int i = 1;i <= m;++i)cin >> b[i],sum2 ^= b[i];
		if(sum1 != sum2){cout << "No\n";continue;}
		// ×¼±¸±¬ËÑ 
		front = tail = 100;
		for(int i = 1;i <= n;++i)tmp[tail++] = a[i];--tail;
		dfs(1);
		if(flag){
			cout << "Yes\n";
			for(int i = 1;i <= n-m;++i)cout << ans[i] << ' ';cout << '\n';
		}else cout << "No\n";
	}
	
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
