#include<bits/stdc++.h>
using namespace std;
int id,T,n,pp;
char s[15];
bool vis[15];
bool ceck=0; 
void dfs(int ss,int k){
	if(ss==k+1){
		bool ff=0;
		for(int i=1;i<=k;i++){
			bool flag=0;
			for(int j=1;j<=n;j++)
				if(vis[i-1+j]!=(int)(s[j]-'0')){
					flag=1; 
					break;
				}
			if(!flag){
				ff=1;
				break;
			}
		}
		if(ff){
//			puts("*|");
			unsigned long long cnt=0;
			for(int i=1;i<=k;i++){
				bool check=0;
				for(int j=i;j<=k;j++){
					if(j-i+1>n)
						break;
					if(vis[j]>s[j-i+1]-'0'){
						break;
					}
					if(vis[j]==s[j-i+1]-'0'){
						if(check)
							cnt++; 
					}else{
						check=1;
						cnt++;
					}
				} 
			}
			if(cnt==1ll*pp){
				ceck=1;
				for(int i=1;i<=k;i++)
					printf("%d",vis[i]);
				putchar('\n');
			}
		}
		return;
	}
	if(ceck)
		return;
	vis[ss]=0;
	dfs(ss+1,k);
	if(ceck)
		return;
	vis[ss]=1;
	dfs(ss+1,k);
	if(ceck)
		return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&id,&T);
	while(T--){
		ceck=0;
		scanf("%d%d%s",&n,&pp,(s+1));
		for(int i=n+1;i<=min(15,n+n+n);i++){
			dfs(1,i);
//			puts("*");
			if(ceck)
				break;
		}
//		cout<<ceck<<'\n';
		if(ceck==0)
			puts("Impossible");
	} 
	return 0;
}
