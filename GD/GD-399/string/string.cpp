#include<bits/stdc++.h>
using namespace std;
const int MAXN=200+5,MAXM=3e3+5;
int c,t;
int n,k;
char a[MAXN];
bool check(int l,int r,int x){
	for(int i=l;i<=r;i++){
		if(i-l+1>n){
			break;
		}
		if(a[i-l+1]-'0'!=((x>>(i-1))&1)){
			return a[i-l+1]-'0'>((x>>(i-1))&1);
		}
	}
	return r-l+1<n;
}
bool check2(int l,int x){
	for(int i=1;i+n-1<=l;i++){
		bool flag=true;
		for(int j=i;j<=i+n-1;j++){
			flag&=a[j-i+1]-'0'==((x>>(j-1))&1);
		}
		if(flag){
			return true;
		}
	}
	return false;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d",&n,&k);
		for(int i=1;i<=n;i++){
			scanf(" %c",&a[i]);
		}
		if(c>=4&&c<=6){
			int ans=0;
			for(int i=1;i<=MAXM;i++){
				if(k<=0){
					break;
				}
				ans=i;
				k-=min(n-1,i);
			}
			if(k==0){
				printf("%d\n",ans);
			}
			else{
				printf("Impossible\n");
			}
		}
		else{
			int ans1=-1,ans2;
			for(int i=1;i<=15;i++){
				for(int j=0;j<(1<<i);j++){
					int sum=0;
					for(int p=1;p<=i;p++){
						for(int l=p;l<=i;l++){
							sum+=check(p,l,j);
						}
					}
					if(sum==k&&check2(i,j)){
						ans1=j;
						ans2=i;
						break;
					}
				}
				if(ans1!=-1){
					break;
				}
			}
			if(ans1!=-1){
				for(int i=1;i<=ans2;i++){
					printf("%d",ans1&1);
					ans1>>=1;
				}
				printf("\n");
			}
			else{
				printf("Impossible\n");
			}
		}
	}
}
