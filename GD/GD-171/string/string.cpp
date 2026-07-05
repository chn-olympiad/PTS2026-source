#include<bits/stdc++.h>
using namespace std;
const int N=5010,mo=998244353;
int n,k,t,c,as,cnt,st;
int w[N],f[N],pre[N],p[N];
char s[N],s1[N];
int cmp(int l1,int l2){
	for(int i=1;i<=min(l1,l2);i++){
		if(s[i]<s1[i])return -1;
		if(s[i]>s1[i]) return 1;
	}
	if(l1==l2)return 0;
	if(l1<l2)return -1;
	if(l1>l2)return 1;
}
int check(int m,int t){
	int cnt=0,f=0,x;
	for(int i=1;i<=m;i++){
		for(int j=i;j<=m;j++){
			if((t>>j-1)&1)s1[j-i+1]='1';
			else s1[j-i+1]='0';
			x=cmp(n,j-i+1);
			if(x==0)f++;
			if(x==1)cnt++;
		}
	}
//	cout<<m<<' '<<t<<' '<<cnt<<endl;
	if(cnt==k&&f)return 1;
	else return 0;
}
void prnt(int m,int t){
	for(int i=1;i<=m;i++){
		if((t>>i-1)&1)printf("1");
		else printf("0"); 
	}
	printf("\n");
	return ;
}
void prt(int m){
	for(int i=1;i<=m;i++)printf("0");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d",&n,&k);
		scanf("%s",s+1),as=0;
		if(c<=3){
			for(int i=n;i<=15;i++){
				for(int j=0;j<(1<<i);j++){
					if(check(i,j)){
						prnt(i,j);
						as=1;
					}
					if(as)break;
				}
				if(as)break;
			}
			if(!as)printf("Impossible\n");
		}else{
			as=1e8;
			if(k<n*(n+1)/2-1){
				printf("Impossible\n");
				continue;
			}
			for(int i=1;i<=k;i++){
				f[i]=1e8;
			}
			for(int i=1;i;i++){
				w[i]=w[i-1]+min(i,n-1);
				if(w[i]>k){
					cnt=i-1;
					break;
				}
			}
//			cout<<w[cnt]<<endl;
			for(int i=cnt;i>=1;i--){
				for(int j=w[i];j<=k;j++){
					if(f[j-w[i]]+cnt+1<f[j]){
						f[j]=f[j-w[i]]+cnt+1;
						pre[j]=i;
					}
				}
			}
			as=n;
			for(int i=n;i<=cnt;i++){
				if(f[k-w[i]]+i<f[k-w[as]]+as)as=i;
			}
//			cout<<as<<endl;
			prt(as);
			for(int i=k-w[as];i;i-=w[pre[i]]){
				printf("1"),prt(pre[i]);
			}
			printf("\n");
//			for(int i=k-w[as];i;i=pre[i]){
//				cout<<i-pre[i]<<' ';
//			}cout<<endl;
		}
	}
	return 0;
}
