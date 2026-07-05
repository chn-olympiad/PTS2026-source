#include<bits/stdc++.h>
using namespace std;
const int N=20,M=2010,INF=1e9;
int c,t,n,a[N],k,f[M],pre[M],e[M];
string s;
bool check(int x){
	int f=0,sum=0;
	for(int i=1;i+n-1<=x;i++){
		for(int j=1;j<=n;j++){
			if(a[i+j-1]!=(s[j]-'0')){
				break;
			}
			if(j==n)f=1;
		}
		if(f)break;
	}
	if(!f)return 0;
	for(int i=1;i<=x;i++){
		f=1;
		for(int j=1;j<=n&&(i+j-1)<=x;j++){
			if(f&&a[i+j-1]>(s[j]-'0')){
				break;
			}
			if(a[i+j-1]!=(s[j]-'0')){
				f=0;
			}
			if(f==1&&j==n){
				break;
			}
			sum++;
		}
		if(f==0){
			sum+=x-min(i+n-1,x);
		}
	}
	if(sum==k){
		for(int i=1;i<=x;i++){
			printf("%d",a[i]);
		}
		printf("\n");
	}
	
	return sum==k;
}
void solve(){
	scanf("%d %d",&n,&k);
	cin>>s;
	s=" "+s;
	if(c>=1&&c<=3){
		for(int i=n;i<=15;i++){
			for(int j=0;j<(1<<i);j++){
				for(int k=1;k<=i;k++){
					a[k]=(j>>(k-1))&1;
				}
				if(check(i))return ;
			}
		}
		printf("Impossible\n");
		return ;
	}
	if((c>=4&&c<=6)){
		for(int i=0;i<=k;i++){
			f[i]=INF;
			pre[i]=0;
			e[i]=0;
		}
		for(int j=n;j<=k;j++){
			int x=0;
			if(j<n){
				x=j*(j+1)/2;
			}else{
				x=(n-1)*(j-n+1)+(n-1)*n/2;
			}
			if(x>k)break;
			f[x]=1;
			e[x]=j;
		}
		for(int j=1;j<=k;j++){
			int x=0;
			if(j<n){
				x=j*(j+1)/2;
			}else{
				x=(n-1)*(j-n+1)+(n-1)*n/2;
			}
			for(int i=x;i<=k;i++){
				f[i]=min(f[i],f[i-x]+j+1);
				if(f[i]==(f[i-x]+j+1)){
					pre[i]=i-x;
					e[i]=j;
				}
			}
		}
		if(f[k]==INF){
			printf("Impossible\n");
			return ;
		}
		while(k){
			for(int i=1;i<=e[k];i++){
				printf("0");
			}
			if(pre[k])printf("1");
			k=pre[k];
		}
		printf("\n");
		return ;
	}
	if(c>=7&&c<=9){
		
		return ;
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d %d",&c,&t);
	while(t--){
		solve();
	}
	return 0;
}
