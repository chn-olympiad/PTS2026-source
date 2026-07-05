#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,cnt,dp[10005],gh[10005],cz[10005];
struct node{
	int w,val;
}a[10005];
char s[10005],ans[10005],fp[10005];
int check1(int x){
	return (x+x-n+2)*(n-1)/2;
}
int depmi=1e9;
int check(int x){
	int fg=1,endans=0;
	for(int i=1;i<=x;i++){
		int pf=1;
		for(int j=i;j<i+n;j++){
			if(s[j-i+1]!=fp[j]) pf=0;
		}
		if(pf){
			fg=0;
			break;
		}
	}
	if(fg) return -1;
	for(int i=1;i<=x;i++){
		for(int j=i;j<=x;j++){
			for(int kd=i;kd<=j;kd++){
				if(fp[kd]<s[kd-i+1]){
					endans++;
					break;
				}
				if(fp[kd]>s[kd-i+1]){
					break;
				}
				if(kd==j&&j-i+1<n){
					endans++;
					break;
				}
			}
		}
	}
	return endans;
}
void dfs(int dep){
	if(dep>15) return;
	if(check(dep)==k){
		if(dep<depmi){
			depmi=dep;
			for(int i=1;i<=dep;i++) ans[i]=fp[i];
		}
	}
	fp[dep+1]='1';
	dfs(dep+1);
	fp[dep+1]='0';
	dfs(dep+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		scanf("%d%d",&n,&k);
		scanf("%s",s+1);
		if((c>=1&&c<=3)||c==0){
			depmi=1e9;memset(fp,-1,sizeof(fp));
			dfs(0);
			if(depmi==1e9) puts("Impossible");
			else{
				for(int i=1;i<=depmi;i++) printf("%c",ans[i]);
				puts("");
			}
		}
		if(c>=4&&c<=6){
			if(check1(n)>k){
				puts("Impossible");
				continue;
			}
			int sum=1,kp=2,pos=1;
			while(sum<=k+n+1){
				a[pos].w=pos+1;
				a[pos].val=sum;
				cz[a[pos].val]=a[pos].w;
				sum+=kp;
				if(kp<n-1) kp++;
				pos++;
			}
			memset(dp,0x3f,sizeof(dp));
			dp[0]=0;
			for(int i=1;i<=k;i++){
				for(int j=1;j<pos;j++){
					if(i-a[j].val>=0){
						if(dp[i]>dp[i-a[j].val]+a[j].w){
							gh[i]=i-a[j].val;
						}
						dp[i]=min(dp[i],dp[i-a[j].val]+a[j].w);
					} 
				}
			}
			int f=k,lst=k;
			cnt=dp[k];
			while(gh[f]!=0){
				int allsum=cz[lst-gh[f]];
				for(int i=1;i<=allsum;i++){
					if(i==allsum) ans[--cnt]='1';
					else ans[--cnt]='0';
				}
				lst=gh[f];f=gh[f];
			}
			for(int i=cnt-1;i>=1;i--) ans[i]='0';
			for(int i=1;i<dp[k];i++) printf("%c",ans[i]);
			puts("");
		}
	}
	return 0;
}
