#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N = 505,M = N*N;
int e[N][N];
void init(int c, int t) {
    return;
}
int a[N],b[N],top,an[N],num,cnt;
int n,m,k,p;
void dfs(int x){
	if(top + (n-2-x+1) < k)	return;
	if(top == k){
		int C = 0;
		for(int i = 1;i <= k;i++){
			for(int j = 1;j < i;j++){
				if(e[b[i]][b[j]])	C--;
				else	C++;
			}
		}
		if(C > num){
			num = C;
			for(int i = 1;i <= k;i++)	an[i] = b[i];
		}
		return;
	}
	if(x > cnt)	return;
	dfs(x+1);
	b[++top] = a[x];
	dfs(x+1);
	top--;
}
void df(int x){
	if(top + (n-x+1) < k)	return;
	if(top == k){
		int C = 0;
		for(int i = 1;i <= k;i++){
			for(int j = 1;j < i;j++){
				if(e[b[i]][b[j]])	C--;
				else	C++;
			}
		}
		if(C > num){
			num = C;
			for(int i = 1;i <= k;i++)	an[i] = b[i];
		}
		return;
	}
	if(x > n)	return;
	df(x+1);
	b[++top] = x;
	df(x+1);
	top--;
}
int cn;
vector<int> f[M];
void starmap(int nn, int mm, int kk, int pp,vector<int> u,vector<int> v){
	n = nn,m = mm,k = kk,p = pp;
	cn = 0;
	for(int i = 1;i <= n;i++)
		for(int j = 1;j <= n;j++)	e[i][j] = 0;
	for(int i = 0;i < m;i++)	e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
	int ans = m;
	if(n <= 18){
		while(p--){
			top = num = 0;
			df(1);
			if(num){
				ans += num;
				f[++cn].resize(k);
				for(int q = 1;q <= k;q++)	f[cn][q-1] = an[q];
	//			fprintf(stderr,"    an[](%d) = ",k);for(int q = 1;q <= k;q++)	fprintf(stderr,"%d%c",an[q]," \n"[q==k]);
				for(int x = 1;x <= k;x++)
					for(int y = 1;y < x;y++)	e[an[x]][an[y]] ^= 1,e[an[y]][an[x]] ^= 1;
	//			for(int i = 1;i <= n;i++)
	//				for(int j = 1;j < i;j++)	if(e[i][j])	printf("      %d<->%d\n",i,j);
			}
			else	break;
		}
	}
	while(1){
		int F = 0;
		for(int i = 1;i <= n;i++){
			for(int j = 1;j < i;j++){
				if(e[i][j])	continue;
				cnt = 0;
				for(int q = 1;q <= n;q++)
					if(q != i && q != j)	a[++cnt] = q;
				if(cnt < k-2)	continue;
				top = num = 0;
				b[++top] = i,b[++top] = j;
				dfs(1);
	//			fprintf(stderr,"  (%d,%d):num = %d\n",i,j,num);
				if(num){
					ans += num;
					f[++cn].resize(k);
					for(int q = 1;q <= k;q++)	f[cn][q-1] = an[q];
	//				fprintf(stderr,"    an[](%d) = ",k);for(int q = 1;q <= k;q++)	fprintf(stderr,"%d%c",an[q]," \n"[q==k]);
					for(int x = 1;x <= k;x++)
						for(int y = 1;y < x;y++)	e[an[x]][an[y]] ^= 1,e[an[y]][an[x]] ^= 1;
	//				for(int i = 1;i <= n;i++)
	//					for(int j = 1;j < i;j++)	if(e[i][j])	printf("      %d<->%d\n",i,j);
					F = 1;
					p--;
				}
				if(!p)	break;
			}
			if(!p)	break;
		}
		if(!F)	break;
	}
	report(ans);
	for(int i = 1;i <= cn;i++)	invert(f[i]); 
}