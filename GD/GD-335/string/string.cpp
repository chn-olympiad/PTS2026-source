#include<cstdio>
#include<algorithm>
using namespace std;
int c,T,n,k,idt,kmp[205];
char s[205],ans[605];
bool dfs(int top){
	// s[1]='1';
//	for(int i=1;i<top;i++)printf("%c",ans[i]);
//	printf("\n");
	if(top>idt){
		bool v=false;
		for(int i=1,j=0;i<=idt;i++){
			while(j>0 && ans[i]!=s[j+1])j=kmp[j];
			if(ans[i]==s[j+1])j++;
			
			if(j==n){
				v=true;
				break;
			}
		}
		if(v){
			int mrs=0;
			for(int i=1,j;i<=idt;i++){
				j=1;
				while(j<=min(n,idt-i+1) && s[j]==ans[i+j-1])j++;
				if(j>min(n,idt-i+1))mrs+=min(n-1,idt-i+1);
				else if(s[j]>ans[i+j-1])mrs+=idt-i+1;
				else mrs+=max(0,j-1);
				if(mrs>k)return false;
			}
			if(mrs==k)return true;
		}
		return false;
	}
	ans[top]='0';
	if(dfs(top+1))return true;
	ans[top]='1';
	if(dfs(top+1))return true;
	return false;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d %d",&c,&T);
	while(T--){
		scanf("%d %d",&n,&k);
		for(int i=1;i<=n;i++)scanf(" %c",&s[i]);
		for(int i=2,j=0;i<=n;i++){
			while(j>0 && s[i]!=s[j+1])j=kmp[j];
			if(s[i]==s[j+1])j++;
			kmp[i]=j;
		}
		bool x=false;
		for(idt=n;idt<=20;idt++)if(dfs(1)){
			for(int i=1;i<=idt;i++)printf("%c",ans[i]);
			x=true;
			break;
		}
		if(!x)printf("Impossible");
		printf("\n");
	}
	return 0;
}
