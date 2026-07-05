#include<bits/stdc++.h>
using namespace std;
int c,T,n,k,flag;
int s[110],t[210];
void dfs(int cs,int l,int r,int en){
//	printf("%d %d %d %d\n",cs,l,r,en);
	if(flag)return;
	if(cs==en+1){
		int tot=0;
		for(int sl=1;sl<=en;sl++){
			for(int sr=sl;sr<=en&&sr-sl+1<=n;sr++){
				if(t[sr]>s[sr-sl+1])break;
				if(t[sr]<s[sr-sl+1]){
					tot+=en-sr+1;
					break;
				}
				if(sr-sl+1!=n)tot++;
			}
		}
//		for(int i=1;i<=en;i++)
//			printf("%d",t[i]);
//		printf(" %d\n",tot);
		if(tot==k){
			flag=1;
			for(int i=1;i<=en;i++)
				printf("%d",t[i]);
			printf("\n");
		}
		return;
	}
	if(cs>=l&&cs<=r){
		t[cs]=s[cs-l+1];
		dfs(cs+1,l,r,en);
		return;
	}
	else{
		t[cs]=1;
		dfs(cs+1,l,r,en);
		t[cs]=0;
		dfs(cs+1,l,r,en);
		return;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		flag=0;
		scanf("%d%d",&n,&k);
		for(int i=1;i<=n;i++){
			char ch;
			cin>>ch;
			s[i]=ch-'0';
		}
		for(int i=n;i<=15;i++){
			for(int j=1;j<=i-n+1;j++){
				for(int o=1;o<=i;o++)
					t[o]=0;
//				printf("   %d %d\n",i,j);
				dfs(1,j,j+n-1,i);
				if(flag)break;
			}
			if(flag)break;
		}
		if(!flag)printf("Impossible\n");
//		printf("\n\n\n\n");
	}
	return 0;
}
