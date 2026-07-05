#include<cstdio>
#include<algorithm>
using namespace std;
const int inf=1e9;
template<typename T>
void read(T &x){
	char ch=getchar();x=0;
	bool fg=0;
	while(ch!='-'&&(ch<'0'||ch>'9')) ch=getchar();
	if(ch=='-') fg=1,ch=getchar();
	while(ch>='0'&&ch<='9')
		x=(x<<3)+(x<<1)+(ch-'0'),ch=getchar();
	x=(fg?-x:x);
	return ;
}
int n,m,k,z,x,s,p,y;
char ch[205];
int a[20005];
int f[20005],g[20005];
bool fg;
bool check(int len){
	bool et=0,yes;
	int cnt=0;
	for(int l=1;l<=len;l++){
		yes=0;
		for(int r=l;r<=len;r++){
			if(r-l+1>n&&yes==0) break;
			if(yes==0&&a[r]>ch[r-l+1]-'0') break;
			if(yes==0&&a[r]<ch[r-l+1]-'0'){
				yes=1;
			}
			if(yes==1){
				cnt++;
				if(cnt>k) break;
			}
			else if(r-l+1<n){
				cnt++;
				if(cnt>k) break;
			}
			if(r-l+1==n&&yes==0) et=1;
		}
		if(cnt>k) break;
	}
	if(cnt!=k||et==0) return 0;
	return 1;
}
void dfs(int xx,int lmt){
	if(xx>lmt){
		if(check(lmt)==1) fg=1;
		return ;
	}
	a[xx]=0;
	dfs(xx+1,lmt);
	if(fg==1) return ;
	a[xx]=1;
	dfs(xx+1,lmt);
	return ;
}
int main(){
	//string
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int id,tz;
	read(id),read(tz);
	while(tz--){
		fg=0;
		read(n),read(k);
		scanf("%s",ch+1);
		if(id<=3){
			for(int i=n;i<=15;i++){
				dfs(1,i);
				if(fg==1){
					for(int j=1;j<=i;j++)
						printf("%d",a[j]);
					printf("\n");
					break;
				}
			}
			if(fg==0) printf("Impossible\n");
		}
		else if(id<=6){
			if(k<(n+2)*(n-1)/2) printf("Impossible\n");
			else{
				for(int i=0;i<=k;i++) f[i]=inf;
				g[k]=0,f[k]=0;
				for(int i=k;i>=1;i--){
					for(int j=1;j<=i;j++){
						if(j>=n) x=(j+1)*(n-1)-n*(n-1)/2;
						else x=(j+1)*j-j*(j+1)/2;
						if(x>i) break;
						if(f[i-x]>f[i]+1+j){
							f[i-x]=f[i]+1+j,g[i-x]=j;
						}
					}
				}
				if(f[0]==inf) printf("Impossible\n");
				else{
					x=0,m=0;
					while(x<k){
						for(int i=1;i<=g[x];i++)
							a[++m]=0;
						a[++m]=1;
						if(g[x]>=n) x+=(g[x]+1)*(n-1)-n*(n-1)/2;
						else x+=(g[x]+1)*g[x]-g[x]*(g[x]+1)/2;
					}
					for(int i=m-1;i>=1;i--)
						printf("%d",a[i]);
					printf("\n");
				}
			}
		}
	}
	return 0;
}