#include <bits/stdc++.h>
using namespace std;
const int MAXN = 205;
const int MAXK = 3005;
int C,T,n,k;
char s[MAXN];
char t[MAXN];

int dp[2005][2005][55][2];

inline int encode(int j,int lst,int x,int num){
	return num | x << 2 | lst << 3 | j << 14;
}

void brute(){
	for (int i = n;i <= 15;i ++){
		for (int S = 0;S < (1 << i);S ++){
			for (int j = 1;j <= i;j ++)t[j] = '0' + (S >> (j - 1) & 1);
			t[i + 1] = 0;
			
			int cnt = 0;
			bool ok = false;
			for (int j = 1;j <= i;j ++){
				for (int k = j;k <= i && k - j + 1 <= n;k ++){
					char b = s[k - j + 1],a = t[k];
					if (a < b){
						cnt += i - k + 1;
						// printf("j %d k %d cnt += %d\n",j,k,cnt);
						break;
					}else if (a > b)break;
					if (k - j + 1 == n)ok = true;
					else cnt ++;
				}
			}
			// if (i == 4 && S == 10)printf("cnt %d ok %d\n",cnt,ok);
			if (ok && cnt == k){
				printf("%s\n",t + 1);
				return;
			}
		}
	}
	printf("Impossible\n");
}

void DP1(){
	memset(dp,0,sizeof(dp));
	dp[0][0][1][0] = encode(-114,-114,0,1);
	for (int i = 0;i <= 2000;i ++){
		for (int j = 0;j <= k;j ++){
			for (int lst = 0;lst <= n;lst ++){
				for (int x = 0;x <= 1;x ++){
					if (!(dp[i][j][lst][x] & 3))continue;
					// printf("%d %d %d %d\n",i,j,lst,x);
					if (j == k && x == 1){
						for (int XC = i;XC >= 1;XC --){
							int val = dp[XC][j][lst][x];
							// printf("%d %d %d (%d)\n",j,lst,x,val & 3);
							j = val >> 14;
							lst = val >> 3 & 2047;
							x = val >> 2 & 1;
							int lnum = val & 3;
							if (lnum == 1)t[XC] = '0';
							else if (lnum == 2){
								t[XC] = '1';
								// printf("t %d = 1\n",XC);
							}
							else assert(0);
						}
						for (int XC = 1;XC <= i;XC ++)printf("%c",t[XC]);
						printf("\n");
						return;
					}
					int delta = min(lst,n - 1);
					// case 1: place 0
					if (j + delta <= k){
						dp[i + 1][j + delta][min(lst + 1,n)][x || lst == n] = encode(j,lst,x,1);
						// printf("%d %d %d %d -> %d %d %d %d\n",i,j,lst,x,i + 1,j + delta,min(lst + 1,n),x || lst == n);
					}
					// case 2: place 1
					dp[i + 1][j][1][x] = encode(j,lst,x,2);
				}
			}
		}
	}
	printf("Impossible\n");
}

void DP2(){
	memset(dp,0,sizeof(dp));
	dp[0][0][1][0] = encode(-114,-114,0,1);
	for (int i = 0;i <= 2000;i ++){
		for (int j = 0;j <= k;j ++){
			for (int lst = 0;lst <= n;lst ++){
				for (int x = 0;x <= 1;x ++){
					if (!(dp[i][j][lst][x] & 3))continue;
					// printf("%d %d %d %d\n",i,j,lst,x);
					if (j == k && x == 1){
						for (int XC = i;XC >= 1;XC --){
							int val = dp[XC][j][lst][x];
							// printf("%d %d %d (%d)\n",j,lst,x,val & 3);
							j = val >> 14;
							lst = val >> 3 & 2047;
							x = val >> 2 & 1;
							int lnum = val & 3;
							if (lnum == 1)t[XC] = '0';
							else if (lnum == 2){
								t[XC] = '1';
								// printf("t %d = 1\n",XC);
							}
							else assert(0);
						}
						for (int XC = i;XC >= 1;XC --)printf("%c",t[XC]);
						printf("\n");
						return;
					}
					int delta = (lst == n ? n - 1 : i + 1);
					// case 1: place 1
					if (j + delta <= k){
						dp[i + 1][j + delta][min(lst + 1,n)][x || lst == n] = encode(j,lst,x,2);
						// printf("%d %d %d %d -> %d %d %d %d\n",i,j,lst,x,i + 1,j + delta,min(lst + 1,n),x || lst == n);
					}
					// case 2: place 0
					int delta2 = i + 1;
					if (j + delta2 <= k)dp[i + 1][j + delta2][1][x] = encode(j,lst,x,1);
				}
			}
		}
	}
	printf("Impossible\n");
}

int main(){
	#ifndef kevin
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	#endif

	scanf("%d%d",&C,&T);
	while (T --){
		memset(s,0,sizeof(s));
		memset(t,0,sizeof(t));
		scanf("%d%d",&n,&k);
		scanf("%s",s + 1);
		if (C <= 3){
			brute();
			continue;
		}else if (C <= 6){
			DP1();
			continue;
		}else if (C <= 9){
			DP2();
			continue;
		}
	}
	return 0;
}