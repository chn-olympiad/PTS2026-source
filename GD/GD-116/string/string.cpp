#include<bits/stdc++.h>
using namespace std;
#define N 205
#define M 3005
int n,m,i,j,ans,c,T,K,len,cnt[M];
char s[M],t[M],res[M];

int dp[M],pre[M],flag[M];
bool check(int L){
	int flag=0,cnt;
	for(int i=1;i<=L;i++){
		cnt=0;
		for(int j=1;j<=n;j++){
			if(i+j-1>L) break;
			if(t[i+j-1]==s[j]) cnt++;
			else break;
		}
		if(cnt==n){
			flag=1;
			break;
		}
	}
	if(!flag) return 0;
	cnt=0;
	for(int i=1;i<=L;i++){
		for(int j=i;j<=L;j++){
			if(j-i+1==n){
				if(t[j]<s[j-i+1]) cnt+=L-j+1;
				break;
			}
			if(t[j]<s[j-i+1]){
				cnt+=L-j+1;
				break;
			}
			else if(t[j]==s[j-i+1]) cnt++;
			else break;
		}
	}
	if(cnt==K) return 1;
	return 0;
}
void dfs(int k){
	if(k-1>=len) return;
	if(k-1>=n && check(k-1)){
		len=k-1;
		for(int i=1;i<=len;i++) res[i]=t[i];
		return;
	}
	if(k>16) return;
	t[k]='0',dfs(k+1);
	t[k]='1',dfs(k+1);
}
void solve1(){
	while(T--){
		scanf("%d%d%s",&n,&K,s+1);
		len=1e9,dfs(1);
		if(len==1e9) puts("Impossible");
		else{
			for(i=1;i<=len;i++) printf("%c",res[i]);
			puts("");
		}
	}
}
void solve2(){
	while(T--){
		scanf("%d%d%s",&n,&K,s+1);
		int les=n*(1+n)/2-1;
		if(K<les){
			puts("Impossible");
			continue;
		}
		for(i=1;i<=n;i++) t[i]='0';
		for(i=1;i<=n-1;i++) cnt[i]=cnt[i-1]+i; 
		for(i=n;i<=K;i++) cnt[i]=cnt[i-1]+n-1;
		for(i=1;i<=K;i++) dp[i]=1e9;
		for(i=1;i<=K;i++){
			for(j=K;j>=1;j--){
				if(i>=cnt[j] && dp[i-cnt[j]]+j+1<dp[i]){
					dp[i]=min(dp[i],dp[i-cnt[j]]+j+1);
					pre[i]=i-cnt[j],flag[i]=j;
				}
			}
		}
		if(dp[K]==1e9){
			puts("Impossible");
			continue;
		}		
		int p=K,len=0;
		while(p){
			for(i=1;i<=flag[p];i++) t[++len]='0';
			if(pre[p]) t[++len]='1';
			p=pre[p];
		}
		for(i=1;i<=len;i++) printf("%c",t[i]);
		puts("");
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	if(c<=3) solve1();
	if(c>=4 && c<=6) solve2();
	
	return 0;
}

/*

±³°ü 

0 5
5 3000
00000
5 3000
00000
5 3000
00000
5 3000
00000
5 3000
00000

0 1
7 2000
0000000


0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
