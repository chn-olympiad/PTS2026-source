#include<bits/stdc++.h>
using namespace std;
const int N=211;
int c,T,n,k,l=20,a[60][2011];
char s[N],t[N],ans[N];
inline void dfs(int x){
	if(x>l)return;
	if(x>n){
		bool ok=0;
		for(int i=1;i+n-1<x&&!ok;i++){
			for(int p1=i,p2=1;;p1++,p2++){
				if(p2>n){
					ok=1;
					break;
				}
				if(t[p1]!=s[p2])break;
			}
		}
		if(ok){
			long long sum=0;
			for(int i=1;i<x;i++)
				for(int j=i;j<x;j++){
					for(int p1=i,p2=1;;p1++,p2++){
						if(p1>j||p2>n){
							if(p1>j&&p2<=n)sum++;
							break;
						}
						if(t[p1]!=s[p2]){
							if(t[p1]<s[p2])sum++;
							break;
						}
					}
				}
			if(sum==k){
				l=x-1;
				for(int i=1;i<x;i++)ans[i]=t[i];
			}
		}
	}
	if(x==16)return;
	t[x]='0';
	dfs(x+1);
	t[x]='1';
	dfs(x+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	if(4<=c&&c<=6){
		for(int j=2;j<=50;j++)
			for(int k=1;k<=2000;k++){
				int cnt=0;
				int dk=k;
				while(k){
					cnt++;
					int L=1,R=j-1;
					while(L+1<R){
						int M=(L+R)>>1;
						if(M*(M+1)/2<=k)L=M;
						else R=M;
					}
					k-=L*(L+1)/2;
					cnt+=L;
				}
				k=dk;
				a[j][k]=cnt;
			}
	}
	while(T--){
		scanf("%d%d%s",&n,&k,s+1);
		if(1<=c&&c<=3){
			l=20;
			dfs(1);
			if(l==20)printf("Impossible\n");
			else{
				for(int i=1;i<=l;i++)printf("%c",ans[i]);
				printf("\n");
			}
		}
		else if(4<=c&&c<=6){
			if(n*(n+1)/2-1>k){
				printf("Impossible\n");
				continue;
			}
			if(n*(n+1)/2-1==k){
				printf("0\n");
				continue;
			}
			if(n==1){
				printf("Impossible\n");
				continue;
			}
			printf("%s",s+1);
			k-=n*(n+1)/2-1;
			int mn=INT_MAX;
//			printf("%d %d\n",a[k],a[k-n+1]);
			for(int i=k/(n-1);i>=0;i--)mn=min(mn,i+a[n][k-i*(n-1)]);
			int w=-1;
			for(int i=k/(n-1);i>=0;i--)
				if(mn==i+a[n][k-i*(n-1)]){
					w=i;
					break;
				}
			for(int i=1;i<=w;i++)printf("0");
			k-=w*(n-1);
			while(k){
				printf("1");
				int L=1,R=n-1;
				while(L+1<R){
					int M=(L+R)>>1;
					if(M*(M+1)/2<=k)L=M;
					else R=M;
				}
				k-=L*(L+1)/2;
				for(;L;L--)printf("0");
			}
			printf("\n");
		}
		else printf("Impossible\n");
	}
	return 0;
}
