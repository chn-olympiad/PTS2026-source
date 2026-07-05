#include<bits/stdc++.h>
using namespace std;
#define N 3010
typedef long long ll;
int D,T,n,k,a[N],b[N],c[N],pre[N];
char buf[N];
inline bool cmp(int *c,int len){
	for(int i=1;i<=min(n,len);i++)
		if(a[i]!=c[i])return c[i]<a[i];
	return len<n;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&D,&T);
	while(T--){
		scanf("%d%d",&n,&k);
		scanf("%s",buf+1);
		for(int i=1;i<=n;i++)a[i]=buf[i]-'0';
		if(D!=0&&D<=3){//
			int pp=0,ff=0;
			for(int i=1;i<=n;i++)pp=pp<<1|a[i];
			for(int len=n;len<=15&&!ff;len++){
				for(int s=1;s<(1<<len)&&!ff;s++){
					bool f=0;int res=0;
					for(int i=0;i<=len-n;i++)
						if(((s>>i)&pp)==pp)f=1;
					if(!f)continue;
					for(int i=1;i<=len;i++){
						b[i]=((s>>(len-i))&1);
					}
					for(int l=1;l<=len;l++){
						for(int r=l;r<=len;r++){
							if(cmp(b+(l-1),r-l+1))res++;
						}
					}
					if(res==k){
						for(int i=1;i<=len;i++){
							printf("%d",b[i]);
						}
						printf("\n");ff=1;
					}
				}
			}
			if(!ff)printf("Impossible\n");
		}
		else if(D<=6){
			for(int i=1;i<N;i++){
				b[i]=0;
				for(int j=1;j<n;j++){
					b[i]+=max(i-j+1,0);
				}
			}
			if(b[n]>k||n==1){printf("Impossible\n");continue;}
			memset(c,0x3f,sizeof c);c[0]=-1;
			for(int i=1;i<N&&b[i]<=k;i++){
				for(int j=b[i];j<=k;j++){
					if(c[j]>c[j-b[i]]+i+1){
						c[j]=c[j-b[i]]+i+1;pre[j]=i;
					}
				}
			}
			for(int p=k;p;p=p-b[pre[p]]){
				for(int i=1;i<=pre[p];i++)printf("0");
				if(p-b[pre[p]])printf("1");
			}
			printf("\n");
		}
		else printf("Impossible\n");
	}
	return 0;
}