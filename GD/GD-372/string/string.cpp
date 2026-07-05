#include <bits/stdc++.h>
using namespace std;
const int N = 3005;
int n, m, i, j, k, x, y, len, ans, f[N];
char a[N], b[N];
void out0(int k){
	while(k--) putchar(48);
}
void work2(){
	scanf("%d%d%s", &n, &m, a+1);
	m -= n*(n+1)/2-1;
	if(m<0 || n==1 && m>0) puts("Impossible");
	else{
		for(i=1; i<N; i++) f[i] = 1e9;
		for(i=1; i<=m; i++){
			for(j=1; j<n&&j*(j+1)/2<=i; j++){
				f[i] = min(f[i], f[i-j*(j+1)/2]+j+1);
			}
		}
		for(ans=1e9, k=0; k*(n-1)<=m; k++){
			ans = min(ans, f[m-k*(n-1)]+k);
		}
		for(k=0; k*(n-1)<=m; k++){
			if(ans == f[m-k*(n-1)]+k){
				out0(n+k);
				ans -= k, m -= k*(n-1); break;
			}
		}
		while(m){
			for(j=1; j<n&&j*(j+1)/2<=m; j++){
				if(f[m] == f[m-j*(j+1)/2]+j+1){
					putchar('1'), out0(j);
					ans -= j+1, m -= j*(j+1)/2;
				}
			}
		}
		puts("");
	}
}
void work1(){
	for(i=0; i<105; i++) a[i] = 0;
	scanf("%d%d%s", &n, &m, a+1);
	for(len=1; len<=15; len++){
		for(k=0; k<1<<len; k++){
			for(i=1; i<=len; i++) b[i] = 48+(k>>i-1&1);
			for(x=0, i=1; i<=len-n+1; i++) x |= strncmp(a+1, b+i, n)==0;
			if(!x) continue;
			for(x=0, i=1; i<=len; i++){
				for(j=i; j<=len; j++) y = strncmp(b+i, a+1, j-i+1), x += y<0||y==0&&n>j-i+1;
			}
			if(x == m) break;
		}
		if(k < 1<<len){
			for(i=1; i<=len; i++) putchar(b[i]);
			puts("");
			break;
		}
	}
	if(len > 15) puts("Impossible");
}
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, T;
	scanf("%d%d", &c, &T);
	if(c <= 3){
		while(T--) work1();
	}
	else{
		while(T--) work2();
	}
	return 0;
}
