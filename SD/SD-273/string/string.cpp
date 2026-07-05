#include<bits/stdc++.h>
using namespace std;
const long long N=1e4+6;
long long n,m,c,k,a[N],q,b[N],flag=0,ans[N];
string s,s1;
void dfs(long long x){
	if(flag){
		return ;
	}
	if(x==q){
		long long f=0;
		for(int i=1;i<=x;i++){
			long long X=1;
			while((b[i+X-1]==a[X])&&(i+X-1<=x)){
				if(X==n){
					f=1;
				}
				X++;
			}
		}
		if(!f)return ;
		//printf("()"); 
		long long cnt=0,flag1=0;
		for(long long l=1;l<=x;l++){
			for(long long r=l;r<=x;r++){
			flag1=0;
			for(long long i=1;i<=min(r-l+1,n);i++){
				if(b[l+i-1]<a[i]){
					cnt++;
					flag1=1;
					break;
				}
				else if(b[l+i-1]>a[i]){
					flag1=1;
					break;
				}
			}
			if((!flag1)&&(r-l+1<n)){
				cnt++;
			}
			}
		}
		if(cnt==k){
			flag=1;
			for(int i=1;i<=x;i++){
				ans[i]=b[i];
			}
		}
		return ;
	}
	b[x+1]=0;
	dfs(x+1);
	b[x+1]=1;
	dfs(x+1);
	return ;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>m;
	while(m--){
		flag=0;
		cin>>n>>k;
		cin>>s;
		for(int i=1;i<=n;i++){
			a[i]=s[i-1]-'0';
		}
		for(int i=n;i<=15;i++){
			q=i;
			dfs(0);
			if(flag){
				for(int j=1;j<=i;j++){
					printf("%lld",ans[j]);
				}
				printf("\n");
				break;
			}
		}
		if(!flag){
			printf("Impossible\n");
		}
	}
	return 0;
}
