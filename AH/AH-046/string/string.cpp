#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int a=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		a=a*10+c-'0';
		c=getchar();
	}
	return a*f;
}
int cid;
int n,m;
int a[50005],ans[1000005];
int ls[1000]={0,1,3,6,10,15,21,28,36,45,55,66,78,91,105,120,136,153,171,190,210,231,253,276,300,325,351,378,406,435,465,496,528,561,595,630,666,703,741,780,820,861,903,946,990,1035,1081,1128,1176,1225,1275,1326,1378,1431,1485,1540,1596,1653,1711,1770,1830,1891,1953};
int tot=INT_MAX;
bool pd(int x){
	if(x<n)return 0;
	bool ff=0;
	for(int i=1;i<=x-n+1;i++){
		bool f=1;
		for(int j=1;j<=n;j++)
			if(a[j]!=ans[i+j-1]){
				f=0;
				break;
			}
		if(f==1){
			ff=1;
			break;
		}
	}
	if(!ff)return 0;
	int cnt=0;
	for(int i=1;i<=x;i++){
		for(int j=i;j<=x;j++){
			int f=1;
			for(int k=1;k<=j-i+1;k++){
				if(ans[i+k-1]<a[k]){f=2;
					break;
				}
				if(ans[i+k-1]>a[k]){
					f=0;
					break;
				}
			}
			if(f!=0){
				if(f==2)cnt++;
				else
				if(j-i+1!=n)cnt++;
			}
		}
	}
	return cnt==m;
}
void dfs(int u,int ll){
	if(tot!=INT_MAX)return;
	if(u>ll){
		if(pd(ll))
			tot=ll;
		return;
	}
	ans[u]=0;
	dfs(u+1,ll);
	if(tot!=INT_MAX)return;
	ans[u]=1;
	dfs(u+1,ll);
	if(tot!=INT_MAX)return;
}
int ll[20005];
void cl(){
	n=read(),m=read();
	for(int i=1;i<=n;i++){
		char c;
		cin>>c;
		a[i]=c-'0';
	}
	for(int i=n+1;i<=500;i++)a[i]=-1;
	if(cid>=0&&cid<=3){
		tot=INT_MAX;
		for(int i=1;i<=15;i++){
			dfs(1,i);
			if(tot!=INT_MAX){
				for(int j=1;j<=i;j++)
					printf("%d",ans[j]);
				printf("\n");
				return;
			}
		}
		printf("Impossible\n");
	}
	if(cid>=4&&cid<=6){
		int k=(n-1)*n/2+n-1;
		m-=k;
		if(m<0){
			printf("Impossible\n");
			return;
		}
		int mi=INT_MAX;
		for(int i=0;i<=m/(n-1);i++){
			int mm=m;
			m-=i*(n-1);
			int cnt=i;
			for(int j=n-1;j>=1;j--)
				ll[j]=(m/ls[j]),m%=ls[j],cnt+=ll[j]*j+ll[j];
			if(m==0)
				mi=min(mi,cnt);
			m=mm;
		}
		if(mi==INT_MAX){
			printf("Impossible\n");
			return;
		}
		for(int i=0;i<=m/(n-1);i++){
			int mm=m;
			m-=i*(n-1);
			int cnt=i;
			for(int j=n-1;j>=1;j--)
				ll[j]=(m/ls[j]),m%=ls[j],cnt+=ll[j]*j+ll[j];
			if(cnt==mi){
				for(int j=1;j<=i+n;j++)
					printf("0");
				for(int j=1;j<=n-1;j++){
					if(!ll[j])continue;
					for(int k=1;k<=ll[j];k++){
						printf("1");
						for(int q=1;q<=j;q++)
							printf("0");
					}
				}
				printf("\n");
				return;
			}
			m=mm;
		}
	}
	if(cid>=7&&cid<=9){
		int x=INT_MAX,y=INT_MAX,mi=INT_MAX;
		for(int i=0;i<=100;i++){
			for(int j=0;j<=100;j++){
				long long k=(j+n-1)*1ll*(j+n)/2+n-1;
				if(i!=0)
					k+=(i+j+n+j+n+1)*i/2;
				if(k==m){
					if(i+j+n<mi)
						mi=i+j+n,x=i,y=j;
				}
			}
		}
		if(mi==INT_MAX){
			printf("Impossible\n");
			return;
		}
		for(int i=1;i<=x;i++)printf("0");
		for(int i=1;i<=n;i++)printf("1");
		for(int i=1;i<=y;i++)printf("0");
		printf("\n");
		return;
	}
	printf("Impossible\n");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cid=read();int t=read();
	while(t--)cl();
	return 0;
}
/*
Win@2026SX_Day1#AK!
*/