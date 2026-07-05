#include<bits/stdc++.h>
using namespace std;
char a[1000001];
bool flag=0;
bool cmp(char *x,char *y,int lenx,int leny){
//	int lenx=strlen(x+1),leny=strlen(y+1);
//	printf("??%d %d ",lenx,leny);
	for(int i=1;i<=lenx;i++){
//		printf("%d %d ",x[i],y[i]);
		if(x[i]=='1'&&y[i]=='0')return 1;
		if(x[i]=='0'&&y[i]=='1')return 0;
		if(i==leny){
			if(lenx==leny){
				flag=1;
			}
			return 1;
		}
	}
	return 0;
}
char s[100001];
char tmp[100001];
int n,k;
void solve(){
	scanf("\n%s",a+1);
	for(int len=n;len<=15;len++){
		for(int i=0;i<(1<<len);i++){
			for(int j=1;j<=len;j++){
				if((i>>(j-1))&1){
					s[j]='1';
				}else s[j]='0';
			}
			flag=0;
			int cnt=0,tot=0;
			for(int j=1;j<=len;j++){
				tot=0; 
				for(int r=j;r<=len;r++){
					tmp[++tot]=s[r];
//					printf("%s %s %d %d::",tmp+1,a+1,tot,cnt);
					cnt+=(!cmp(tmp,a,tot,n));
//					puts("");
				}
			}
			if(cnt==k&&flag){
				printf("%s\n",s+1);
				return ;
			}
		}
	}
	puts("Impossible");
}
int f[5001][5001],g[5001][5001];
int tot=0,val[1000001],cnt[100001];
void dfs(int x,int y){
	if(x==0){
		for(int i=1;i<=y/(n-1);i++)s[++tot]='0';
		return ;
	}
	if(g[x][y]!=y){
		for(int i=1;i<=cnt[x];i++){
			for(int j=1;j<=val[x];j++){
				s[++tot]='0';
			}
			s[++tot]='1';
		}
	}
	dfs(x-1,g[x][y]);
}
int lg2[1000001];
void work(){
	scanf("\n%s",a+1);
	int dang=n*(n+1)/2-1;
	k-=dang;
	if(k<0){
		puts("Impossible");
		return;
	}
	memset(g,0,sizeof(g));
	memset(f,0x3f,sizeof(f));
	for(int i=0;i<=k;i+=(n-1)){
		f[0][i]=n+(i/(n-1));
	} 
	for(int i=n-2;i>=1;i--){
		for(int o=lg2[k];o>=0;o--){
			int id=(lg2[k]+1)*(n-2-i+1)-o;
			val[id]=i;
			cnt[id]=1<<o;
			for(int j=0;j<=k;j++){
				if(j>=cnt[id]*(i*(i+1)/2)){
					if(f[id-1][j-cnt[id]*(i*(i+1)/2)]+cnt[id]*(i+1)>f[id-1][j])g[id][j]=j;
					else {
//						printf("??%d %d\n",id,j);
						g[id][j]=j-cnt[id]*(i*(i+1)/2);
					}
					f[id][j]=min(f[id-1][j],f[id-1][j-cnt[id]*(i*(i+1)/2)]+cnt[id]*(i+1));
				}else{
					f[id][j]=f[id-1][j];
					g[id][j]=j;
				}			
			}
		}
	}
	tot=0;
	dfs((n-2)*(lg2[k]+1),k);
	reverse(s+1,s+1+tot);
	printf("%s%s\n",a+1,s+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	lg2[1]=0;
	for(int i=2;i<=100000;i++){
		lg2[i]=lg2[i>>1]+1;
	}
	int c,T;
	scanf("%d %d",&c,&T);
	if(0<=c&&c<=3){
		while(T--){
			scanf("%d %d",&n,&k);
			solve();
			for(int i=1;i<=15;i++)s[i]=0;
			for(int i=1;i<=15;i++)a[i]=0;
		}
	}else if(4<=c&&c<=6){
		while(T--){
			scanf("%d %d",&n,&k);
			if(n<=1){
				puts("Impossible");
			}else work();
			for(int i=1;i<=15;i++)s[i]=0;
			for(int i=1;i<=2005;i++)a[i]=0;
		}
	} 
}