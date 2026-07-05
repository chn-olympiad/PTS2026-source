#include<bits/stdc++.h>
using namespace std;
int read(){
	int s = 0, f = 1;char ch = getchar();
	while(!isdigit(ch)){if(ch == '-')f = -1;ch = getchar();}
	while(isdigit(ch)){s = s * 10 + ch - '0';ch = getchar();}
	return s * f;
}
const int MAXN = 255;
int c, t, n, k, len, flag, s[MAXN], s2[MAXN];
int comp(int l, int r){//0 : <, 1 : =, 2 : >
	for(int i = l, j = 1;i <= r && j <= n;i ++, j ++){
		if(s2[i] < s[j])return 0;
		if(s2[i] > s[j])return 2;
	}
	if((r - l + 1) > n)return 2;
	if((r - l + 1) == n)return 1;
	return 0;
}
void dfs(int x){
	if(flag)return ;
	if(x > len){
		int ct = 0, fl = 0;
		for(int i = 1;i <= len;i ++){
			for(int j = i;j <= len;j ++){
				int h = comp(i, j);
				if(h == 0)ct ++;
				if(h == 1)fl = 1;
				if(ct > k)break;
			}
			if(ct > k)break;
		}
		if((ct == k) && fl)flag = 1;
		return ;
	}
	s2[x] = 0;
	dfs(x + 1);
	if(flag)return ;
	s2[x] = 1;
	dfs(x + 1);
	if(flag)return ;
	s2[x] = 0;
}
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	c = read(), t = read();
	while(t --){
		memset(s2, 0, sizeof(s2));
		n = read(), k = read(), flag = 0;
		for(int i = 1;i <= n;i ++)scanf("%1d", &s[i]);
		for(len = n;len <= 15;len ++){
			dfs(1);
			if(flag)break;
		}
		if(!flag)puts("Impossible");
		else{
			printf("ANS : %d %d\n", comp(1, 1), comp(1, 2));
			for(int i = 1;i <= len;i ++)printf("%d", s2[i]);
			puts("");
		}
	}
	return 0;
}

