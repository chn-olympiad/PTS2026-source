#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,v1[500005],v2[500005],cnt,s[10000005];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		memset(s,0,sizeof(s));
		scanf("%d%d",&n,&k);
		int ans=0;
		cnt=0;
		for(int i=1;i<=n;i++){
			scanf("%d",&s[i]);
		}
		if((n-1)*n>k*2){
            printf("Impossible\n");
		}
		else {
			if((k+((n-1)*(n-2))/2)%(n-1)==0){
                ans=(k+((n-1)*(n-2))/2)/(n-1);
                for(int i=1;i<=ans;i++){
                	printf("0");
				}
			}
			else {
				int ans1=(k+((n-1)*(n-2))/2)/(n-1)+1;
				int ans2=(k+((n-1)*(n-2))/2)/(n-1);
				int dk1=(k+((n-1)*(n-2))/2)%(n-1);
				int dk2=dk1+n-1;
				while(dk1!=0){
					for(int i=n;i>=1;i--){
						if(dk1-((i+1)*i)/2>=0){
							dk1-=((i+1)*i)/2;
							ans1=ans1+i+1;
							cnt++;
							v1[cnt]=i;
						}
					}
				}
				int cnt2=0;
				while(dk2!=0){
					for(int i=n;i>=1;i--){
						if(dk2-((i+1)*i)/2>=0){
							dk2-=((i+1)*i)/2;
							ans2=ans2+i+1;
							cnt2++;
							v2[cnt2]=i;
						}
					}
				}
				for(int i=1;i<(k+((n-1)*(n-2))/2)/(n-1);i++){
					printf("0");
				}
				if(ans2<=ans1){
					for(int i=1;i<=cnt2;i++){
						printf("1");
						while(v2[i]--) printf("0");
					}
				}
				else{
                    for(int i=1;i<=cnt;i++){
						printf("1");
						while(v1[i]--) printf("0");
					}
				}
			}
			printf("\n");
		}
	}
	return 0;
}