#include<bits/stdc++.h>
using namespace std;
int c,t,n,nn,k,cnt,tot,flag1,flag2,tmp,x,pw[1005],id[3005],dp[3005],pre[3005];
char a[205],sum[205],ans[205];
void dfs(int dep,int len,int ok){
	if(dep==0){
		cnt=tot=0;
		for(int i=1;i<=len;i++){
			if(sum[i]=='2') for(int j=1;j<=n;j++) ans[++cnt]=a[j];
			else ans[++cnt]=sum[i];
		}
		for(int i=1;i<=cnt;i++){
			for(int j=i;j<=min(cnt,i+n-1);j++){
				if(ans[j]<a[j-i+1]){
					tot+=cnt-j+1;
					break;
				}else if(ans[j]>a[j-i+1]){
					break;
				}else if(j!=i+n-1) tot++;
			}
			if(tot>k) return;
		}
		if(tot==k) x=1;
		return;
	}
	if(ok==0&&dep==1){
		sum[dep]='2';
		dfs(dep-1,len,1);
		return;
	}else if(ok==0){
		sum[dep]='2';
		dfs(dep-1,len,1);
	}
	if(x==1) return;
	sum[dep]='0';
	dfs(dep-1,len,ok);
	if(x==1) return;
	sum[dep]='1';
	dfs(dep-1,len,ok);
	if(x==1) return;
}
int main(){
	freopen("string2.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		x=0;
		scanf("%d%d%s",&n,&k,a+1);
		if(c>=1&&c<=3){
			for(int i=n;i<=15;i++){
				dfs(i-n+1,i-n+1,0);
				if(x==1){
					for(int j=1;j<=i;j++) cout<<ans[j];
					printf("\n");
					break;
				}
			}
			if(x==0) printf("Impossible\n");
		}else if(c>=4&&c<=6){
			if(k<n*(n+1)/2-1||n==1) printf("Impossible\n");
			else{
				for(int i=1;i<n;i++) pw[i]=i*(i+1)/2,id[i*(i+1)/2]=i;
				for(int i=1;i<=3000;i++) dp[i]=2e9,pre[i]=0;
				cnt=k-n*(n+1)/2+1;
				for(int i=1;i<=n;i++){
					for(int j=pw[i];j<=cnt;j++){
						if(dp[j]>dp[j-pw[i]]+i+1){
							dp[j]=dp[j-pw[i]]+i+1;
							pre[j]=j-pw[i];
						}
					}
				}
				tmp=cnt;
				tot=0;
				while(tmp>0){
					ans[++tot]='1';
					for(int i=1;i<=id[tmp-pre[tmp]];i++) ans[++tot]='0';
					tmp=pre[tmp];
				}
				flag1=flag2=0;
				while(cnt>=n-1){
					cnt-=n-1;
					sum[++flag1]='0';
					for(int i=1;i<=3000;i++) dp[i]=2e9,pre[i]=0;
					for(int i=1;i<=n;i++){
						for(int j=pw[i];j<=cnt;j++){
							if(dp[j]>dp[j-pw[i]]+i+1){
								dp[j]=dp[j-pw[i]]+i+1;
								pre[j]=j-pw[i];
							}
						}
					}
					tmp=cnt;
					flag2=flag1;
					while(tmp>0){
						sum[++flag2]='1';
						for(int i=1;i<=id[tmp-pre[tmp]];i++) sum[++flag2]='0';
						tmp=pre[tmp];
					}
					//if(flag2<=345){
					//	for(int i=1;i<=tot;i++) cout<<sum[i];
					//	printf("qwqwqwq%d\n%d\n\n",cnt,flag2);
					//}
					if(flag2<tot){
						tot=flag2;
						for(int i=1;i<=tot;i++) ans[i]=sum[i];
						if(flag2>345) continue;
						//for(int i=1;i<=tot;i++) cout<<ans[i];
						//printf("qwqwqwq%d\n%d\n\n",cnt,flag2);
					}
					//if(cnt==5) break;
				}
				for(int i=1;i<=n;i++) cout<<a[i];
				for(int i=1;i<=tot;i++) cout<<ans[i];
				printf("\n");
			}
		}else printf("Impossible\n");
	}
	return 0;
}
