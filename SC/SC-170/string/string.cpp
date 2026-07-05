#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
const int N=209;
bool s[N];
void work(){
	for(int len=n+1;len<=15;len++)
		for(int i=0;i<1<<len;i++){
			int cnt=0;bool F=0;
			for(int l=0;l<len;l++){
				bool d=false,f=false;
				for(int r=l;r<len;r++){
					if(r-l<n&&!d&&(i>>r&1)<s[r-l])
						d=1,f=1;
					if(r-l<n&&!d&&(i>>r&1)>s[r-l])
						d=1,f=0;
					if(r-l==n-1&&!d)F=1;
					cnt+=d?f:r-l<n-1;
				}
			}
			if(cnt==k&&F){
				for(int j=0;j<len;j++)
					printf("%d",i>>j&1);
				puts("");
				return;
			}
		}
	printf("Impossible\n");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d\n",&n,&k);
		for(int i=0;i<n;i++)
			s[i]=getchar()-'0';
		work();
	}
}
