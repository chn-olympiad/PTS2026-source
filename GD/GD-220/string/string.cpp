#include<iostream>
using namespace std;
const int N=24;
int C,T,n,k,ans=-1;
bool s[N],t[N];
bool check(int len){
//	if(len<=5) {
//		for(int i=1;i<=len;i++) printf("%d ",t[i]); printf("\n");	
//	}
	int res=0;
	for(int i=1;i<=len;i++){
		for(int j=1,f=0;j+i-1<=len;j++){
			if(!f&&j>=n) break;
			if(t[i+j-1]<s[j]) f=1;
			if(t[i+j-1]<=s[j]) res++; 
			else break;
		}
	}
//	if(len<=5)printf("%d\n",res);
	if(res==k) return 1;
	else return 0;
}
void find(int u){
	if(u>15) return;
	if(check(u-1)){
		ans=u;
		return;
	}
	t[u]=0;
	find(u+1);
	t[u]=1;
	find(u+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--){
		ans=-1;
		scanf("%d%d",&n,&k);
		for(int i=1;i<=n;i++) scanf("%1d",&s[i]);
		find(1);
		if(ans==-1) printf("Impossible\n");
		else printf("%d\n",ans);
	}
} 
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
