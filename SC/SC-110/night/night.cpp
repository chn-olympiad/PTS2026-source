#include<bits/stdc++.h>
using namespace std;
int n, m, c, T;
const int M = 505;
int a[M], b[M], s[M];
deque<int>dq;
bool sol(){
	for(int msk = 0; msk <= (1 << (n - m)); msk++){
		dq.clear();
		for(int i = 1; i <= n; i++) dq.push_back(a[i]);
		for(int i = 1; i <= n-m; i++){
			if(s[i] == 0){
				int q1 = dq.front();
				dq.pop_front();
				int q2 = dq.front();
				dq.pop_front();
				dq.push_back(q1 ^ q2);
			}else{
				int q1 = dq.back();
				dq.pop_back();
				int q2 = dq.back();
				dq.pop_back();
				dq.push_front(q1 ^ q2);
			}
		}
		int flg = 1;
		for(int i = 1; i <= m; i++){
			//cout << dq.front() << '\n';
			if(dq.front() != b[i]) {flg = 0; break;}
			dq.pop_front();
		}
		if(flg == 1) return 1;
		int pos = 1;
		s[pos] ++;
		while(1){
			if(s[pos] > 1){
				s[pos] = 0;
				s[++pos] ++;
			}else break;
		}
	}
	return 0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		int xr1 = 0, xr2 = 0;
		for(int i = 1; i <= n; i++){
			scanf("%d", &a[i]);
			xr1 ^= a[i];
		}
		for(int i = 1; i <= m; i++){
			scanf("%d", &b[i]);
			xr2 ^= b[i];
		}
		if(c <= 2){
			for(int i = 1; i <= n + m; i++) s[i] = 0;
			bool ans = sol();
			if(ans == 0){printf("No\n");}
			else{
				printf("Yes\n");
				for(int i = 1; i <= n-m; i++){
					printf("%d ", s[i] + 1);
				}
				printf("\n");
			}
		} else {
			if(xr1 == xr2){
				printf("Yes\n");
				for(int i =1;i <= n-m; i++)printf("1 ");
				printf("\n");
			}else{
				printf("No\n");
			}
		}
	}
	return 0;
}