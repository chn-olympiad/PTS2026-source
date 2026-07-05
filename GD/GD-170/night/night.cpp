#include<algorithm>
#include<stdio.h>
#define ll long long
#define N 255

using namespace std;

ll rd() {
	char c=getchar(); ll x=0, y=1;
	while(!(c >= '0' && c <= '9' || c == '-')) c=getchar();
	if(c == '-') y=-1, c=getchar();
	while(c >= '0' && c <= '9') x=x*10+c-'0', c=getchar();
	return x*y;
}

int C, T;
int n, m;
int a[N], b[N];

namespace C1 {
	bool TF=false;
	int L, R;
	int lis[N];
	void dfs(int s) {
		if(s == m) {
			bool tf=true;
			for(int i=L, j=1; i<=R, j<=m; i++, j++) {
				if(a[i] != b[j]) tf=false;
			}
			if(tf) {
				TF=true;
				printf("Yes\n");
				for(int i=n; i>m; i--) printf("%d ", lis[i]); printf("\n");
				return;
			}
			return;
		}
		int x=a[L], y=a[L+1];
		L+=2;
		a[++R]=x^y; lis[s]=1;
		dfs(s-1); 
		R--, L-=2;
		a[L]=x, a[L+1]=y;
		if(TF) return;
		
		x=a[R], y=a[R-1];
		R-=2;
		a[--L]=x^y; lis[s]=2;
		dfs(s-1);
		L++, R+=2;
		a[R]=x, a[R-1]=y;		 
	}
	void case1() {
		TF=false; L=1, R=n;
		dfs(n);
		if(!TF) printf("No\n");	
	}
}

namespace C2 {
	void case2() {
		int sum=0;
		for(int i=1; i<=n; i++) {
			sum^=a[i];
		}
		if(sum == b[1]) {
			printf("Yes\n");
			for(int i=1; i<n; i++) printf("1 "); printf("\n");
		}
		else printf("No\n");
	}
}


int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	C=rd(), T=rd();
	while(T--) {
		n=rd(), m=rd();
		for(int i=1; i<=n; i++) a[i]=rd();
		for(int i=1; i<=m; i++) b[i]=rd(); 
		if(C >= 1 && C <= 2) C1::case1();
		if(C == 3) C2::case2();
	}
	return 0;
}

