#include<bits/stdc++.h>
using namespace std;
const int N=205;
int c,t,n,k,cnt,mn;
char s[N],p[N],ans[N],sum1,sum2;
void dfs(int x){
//	for(int i=1;i<=x;++i)putchar(p[i]);
//	putchar('\n');
	if(x>=n){
		sum1=sum2=0;
		for(int i=1;i<=x;++i){
			for(int j=i;j<=x;++j){
				int k=i;
				while(k<=j&&s[k-i+1]==p[k])++k;
				if(k==j+1){
					if(j-i+1==n)++sum1;
					if(j-i+1<n)++sum2;
				}
				else{
					if(p[k]<s[k-i+1])++sum2;
				}
			}
		}
		if(sum1>0&&sum2==k){
			mn=x;
			for(int i=1;i<=mn;++i)ans[i]=p[i];
		}
	}
	if(x+1<mn&&x+1<=15)p[x+1]='0',dfs(x+1);
	if(x+1<mn&&x+1<=15)p[x+1]='1',dfs(x+1);
}
void run(){
	scanf("%d%d",&n,&k);
	scanf(" %s",s+1);
	if(1<=c&&c<=3){
		mn=0x3f3f3f3f,dfs(0);
		if(mn==0x3f3f3f3f)printf("Impossible\n");
		else{
			for(int i=1;i<=mn;++i)putchar(ans[i]);
			putchar('\n');
		}
	}
	else if(4<=c&&c<=6){
		if((n==1&&k>0)||(k<n*(n+1)/2-1)){
			printf("Impossible\n");
			return;
		}
		int sum=n-1,S=n*(n+1)/2-1;
		k-=n*(n+1)/2-1;
		printf("%s",s+1);
		while(k){
			if(sum>k)sum=1,putchar('1');
			k-=sum,putchar('0');
			sum=min(n-1,sum+1);
		}
		putchar('\n');
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--)run();
	return 0;
}