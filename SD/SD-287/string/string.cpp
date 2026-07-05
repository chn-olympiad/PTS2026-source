#include <bits/stdc++.h>
using namespace std;
const int N=205;
char str[N],t[N];
int n,k; 
#define ll long long
ll f[2005],dp[2005];

void s1(){
	scanf("%d%d",&n,&k);
	scanf("%s",str+1);
	for(int i=1;i<n;++i) f[i]=(i+1)*i/2;
	for(int i=n;i<=2000;++i) f[i]=1ll*(i+(i-n+2))*(n-1)/(ll)2;
	
	if(f[n]>k){
		printf("Impossible\n");
		return ;
	}
	
	int tmp=1e9,ans;
	for(int st=2000;st>=n;st--){
		if(f[st]>k) continue;
		int opt=0,r=0,K=k;
		for(int i=st;i>=1;i--){
		while(f[i]<=K){
			r+=opt;
			r+=i;
			opt=1;
			K-=f[i];
		}
		}
		
		if(tmp>r) tmp=r,ans=st;
	}
	
	int opt=0;
	for(int i=ans;i>=1;i--){
		while(f[i]<=k){
			if(opt) printf("1");
			k-=f[i];
			for(int j=1;j<=i;++j) printf("0");
			opt=1;
		}
	}
	
	printf("\n");
}

void s2(){
	scanf("%d%d",&n,&k);
	scanf("%s",str+1);
//	printf("go\n");
	for(int len=n;len<=15;++len){
		for(int i=1;i<=len;++i) t[i]='0';
		int tmp=(1<<len);
		while(tmp--){
//			for(int i=1;i<=len;++i) printf("%c",t[i]);
//			printf("\n");
			
			int ans1=0,ans2=0;
			for(int i=1;i<=len;++i)
			    for(int j=i;j<=len;++j){
			    	int opt=0;
			    	for(int k=1;k<=min(n,j-i+1);++k){
			    		if(str[k]>t[k+i-1]){opt=1;break;}
			    		if(str[k]<t[k+i-1]){opt=-1;break;}
					}
					if(opt==0 && j-i+1==n) ++ans1;
					if(opt==1 || (opt==0&&j-i+1<n)) ++ans2;
				}
			if(ans1&&ans2==k){
				for(int i=1;i<=len;++i) printf("%c",t[i]);
				printf("\n");
				return ;
			}
			
			t[1]++;
			int now=1;
			while(t[now]>'1'){
				t[now]='0'; t[now+1]++;
				++now;
			}
		}
	}
	printf("Impossible\n");
} 

void s3(){
	scanf("%d%d",&n,&k);
	scanf("%s",str+1);
	
	for(int i=1;i<n;++i) f[i]=(i+1)*i/2;
	for(int i=n;i<=2000;++i) f[i]=1ll*(i+(i-n+2))*(n-1)/(ll)2;
	
	if(f[n]>k){
		printf("Impossible\n"); return; 
	} 
	
	
} 

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	int c,T;
	scanf("%d%d",&c,&T);
	if(1<=c && c<=3) while(T--) s2();
	if(4<=c && c<=6) while(T--) s1();
}
