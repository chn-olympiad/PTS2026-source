#include<bits/stdc++.h>
using namespace std;
//后：fi,j,S 填 i 个，border j 
//1.不等于 sj+1 j' = c==s1
const int N = 55;
int c,T,n,K;
char s[N],t[N];
void solve1(){
	int rk = 0;
	s[n] = '?';
	for(int l = n;l<=15;l++){
		for(int p = 0,mp = (1<<l);p<mp;p++){
			for(int i = 0;i<l;i++)t[i] = ((p>>i)&1)+'0';
			t[l] = '!';
			rk = 0;
			bool fg = 0;
			for(int i = 0,j = 0;i<l;i++){
				j = 0;
				while(j+1<n&&s[j]==t[i+j])j++;
				if(j==n-1&&s[j]==t[i+j])fg = 1;
				rk+=j;
				if(t[i+j]<s[j])rk+=l-i-j;
			}
			if(fg&&rk==K){
				t[l] = '\0';
				printf("%s\n",t);
				return;
			}
		}
	}
	puts("Impossible");
}
int f[2005],pre[2005];
void solve2(){
	if(n==1){
		puts("Impossible");
		return;
	} 
	memset(f,0x3f,sizeof(f));
	for(int i = n,x;;i++){
		x = (i-n+1)*(n-1)+n*(n-1)/2;
		if(x>K)break;
		pre[x] = -i;
		f[x] = i;
	}
	for(int i = 1,tx;i<=K;i++){
		if(!pre[i])continue;
		for(int j = 1;j<n;j++){
			tx = i+j*(j+1)/2;
			if(tx<=K){
				if(f[i]+j+1<f[tx]){
					f[tx] = f[j]+j+1;
					pre[tx] = j; 
				}
			}
		}
	}
	if(!pre[K])puts("Impossible");
	else{
		while(pre[K]>0){
			for(int i = 1;i<=pre[K];i++)putchar('0');
			putchar('1');
			K-=(pre[K]+1)*pre[K]/2;
		}
		for(int i = pre[K];i<0;i++)putchar('0');
		puts("");
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&K);
		scanf("%s",s);
		if(c<=3)solve1();
		else if(c<=6)solve2();
		else puts("Impossible");
	}
	return 0;
}

