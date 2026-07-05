#include<algorithm>
#include<stdio.h>
#include<string>
#include<iostream>
#define N (1<<16)
#define ll long long

using namespace std;

ll rd() {
	char c=getchar(); ll x=0, y=1;
	while(!(c >= '0' && c <= '9' || c == '-')) c=getchar();
	if(c == '-') y=-1, c=getchar();
	while(c >= '0' && c <= '9') x=x*10+c-'0', c=getchar();
	return x*y;
}
int C, T;
int n, k;
string str;
namespace C1 {
	int f[(1<<16)], f1[(1<<16)], g[(1<<16)];
	bool case1() {
		for(int j=0; j<(1<<16); j++) f[j]=0, g[j]=0;
		for(int i=1; i<=15; i++) {
			for(int j=0; j<(1<<i); j++) {
				int num=0; int cur=0;
				bool key=false;
				for(int k=i-1; k>=0; k--) {
					int x=(j&(1<<k) ? 1 : 0), y=str[cur]-'0';
					if(!key && x > y) break;
					if(x < y) key=true;
					if(!key && cur == n-1 && x == y) {
						g[j]=1;
						break;
					}
					num++;
					cur++;
				}
				f1[j]=(num+f[j&((1<<(i-1))-1)]), g[j]|=g[j&((1<<(i-1))-1)];
				if(f1[j] == k && g[j]) {
					for(int k=i-1; k>=0; k--) {
						int x=(j&(1<<k) ? 1 : 0);
						printf("%d", x);
					}
					printf("\n");
					return true;
				}
			}
			for(int j=0; j<(1<<i); j++) {
				f[j]=f1[j];
	//			for(int k=i-1; k>=0; k--) {
	//				int x=(j&(1<<k) ? 1 : 0); printf("%d", x);
	//			}
	//			printf(": %d\n", f[j]);
			}
	//		printf("\n");
		}
		return false;
	}	
};

namespace C2 {
	int f[N], g[N][2], h[N][2], l[N][2];
	bool case2() {
		for(int i=1; i<=k; i++) {
			f[i]=f[i-1]+min(i, (n-1));
		}
		g[0][1]=1e9;
		for(int i=1; i<=k; i++) {
			g[i][0]=1e9, g[i][1]=1e9, h[i][0]=0, h[i][1]=0, l[i][0]=0, l[i][1]=0;
			for(int j=1; f[j]<=i; j++) {
				if(g[i-f[j]][0]+j+1 < g[i][0]) g[i][0]=g[i-f[j]][0]+j+1, h[i][0]=j, l[i][0]=0;
				if(g[i-f[j]][0]+j+1 < g[i][1] && j >= n) g[i][1]=g[i-f[j]][0]+j+1, h[i][1]=j, l[i][1]=0;
				if(g[i-f[j]][1]+j+1 < g[i][1]) g[i][1]=g[i-f[j]][1]+j+1, h[i][1]=j, l[i][1]=1;
			}
		}
		if(g[k][1] == 1e9) return false;
		int now=k, st=1;
		while(now) {
			for(int j=1; j<=h[now][st]; j++) printf("0");
			int st1=l[now][st];
			now-=f[h[now][st]], st=st1;
			if(now) printf("1");
		}
		printf("\n");
		return true;
	}	
};

namespace C3 {
	struct node {
		int x, y, k1, k2, kind;
	};
	int f[2005][4005][2][2]; node g[2005][4005][2][2];
	int lis[N], n1;
	void solve(int x, int y, int k1, int k2) {
		n1=0;
		for(;;) {
			node cur=g[x][y][k1][k2];
			if(cur.kind == 1) lis[++n1]=0;
			if(cur.kind == 2) lis[++n1]=1;
			if(cur.kind == 3) {
				for(int i=1; i<=n; i++) lis[++n1]=1;
			}
			x=cur.x, y=cur.y, k1=cur.k1, k2=cur.k2;
			if(!x) {
				break;
			}
		}
//		for(int i=1; i<=n1; i++) printf("%d", lis[i]); printf("\n");
		for(int i=n1; i>0; i--) printf("%d", lis[i]); printf("\n");
	}
	bool case3() {
		for(int i=0; i<=k; i++) for(int j=0; j<=k; j++) for(int k1=0; k1<2; k1++) for(int k2=0; k2<2; k2++) f[i][j][k1][k2]=0;
		f[0][0][0][0]=1;
		int i=0, j=0;
		int val=(j+j+n)*(n-1)/2;
		if(i+val <= k && f[i][j][0][0]) f[i+val][j+n][1][1]|=f[i][j][0][0], g[i+val][j+n][1][1]={i, j, 0, 0, 3};
		for(i=0; i<=k; i++) {
			for(j=1; j<=k; j++) {
				for(int k1=0; k1<2; k1++) {
					for(int k2=0; k2<2; k2++) {
						if(i-j >= 0 && f[i-j][j-1][k1][k2]) f[i][j][k1][0]|=f[i-j][j-1][k1][k2], g[i][j][k1][0]={i-j, j-1, k1, k2, 1};
						if(k2 && i >= (n-1) && f[i-(n-1)][j-1][k1][k2]) f[i][j][k1][k2]|=f[i-(n-1)][j-1][k1][k2], g[i][j][k1][k2]={i-(n-1), j-1, k1, k2, 2};
						int val=(j+j+n)*(n-1)/2+(n-1);
						if(i+val <= k && f[i][j][k1][0]) f[i+val][j+n][1][1]|=f[i][j][k1][0], g[i+val][j+n][1][1]={i, j, k1, 0, 3};
						if(i == k && f[i][j][k1][k2]) {
							solve(i, j, k1, k2);
							return true;
						}						
					}
				}
			}
		}
		return false;
	}	
}


int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	C=rd(), T=rd();
	while(T--) {
		n=rd(), k=rd();
		cin>>str;
		if(C >= 1 && C <= 3) {
			bool tf=C1::case1();
			if(!tf) printf("Impossible\n"); 
		}	
		if(C >= 4 && C <= 6) {
			bool tf=C2::case2();
			if(!tf) printf("Impossible\n");
		}
		if(C >= 7 && C <= 9) {
			bool tf=C3::case3();
			if(!tf) printf("Impossible\n");
		}
	}
	return 0;
}

