#include "bits/stdc++.h"
using namespace std;
#define pii pair<int,int>
#define mkp make_pair
#define fir first
#define sec second
const int N=805,M=2005,inf=1e9+7;
char ss[N];
int s[N],t[N],CT,n,K;
int ans[N],m;
void check(int len){
	if(m<=len)return;
	t[len+1]=-1;
	bool fl=0;
	int res=0;
	for(int i=1;i<=len;i++){
		int lcp=0;
		while(lcp<n&&lcp<len-i+1&&t[i+lcp]==s[1+lcp])lcp++;
		if(lcp==n)fl=1,res+=n-1;
		else{
			bool fl1=0;
			for(int r=i;r<=len;r++){
				if(!fl1&&s[r-i+1]<t[r])break;
				if(t[r]<s[r-i+1])fl1=1;
				res++;
			}
		}
	}
	if(fl&&res==K&&len<=m){
		m=len;
		for(int i=1;i<=len;i++)ans[i]=t[i];
	}
}
void dfs(int i){
	if(i>n)check(i-1);
	if(i>16)return;
	t[i]=0,dfs(i+1);
	t[i]=1,dfs(i+1);
}
void work1(){
	m=inf;
	dfs(1);
	if(m==inf)return printf("Impossible\n"),void();
	for(int i=1;i<=m;i++)printf("%d",ans[i]);
	printf("\n");
}
namespace sub2{
	int val[M];
	bool f[M][M][2];//总长 x，K=y，z=0/1 是否填过 s 的上一步
	pii pre[M][M][2];//长度，上一个的 z
	void work2(){
		if(n==1){
			if(K!=0)printf("Impossible\n");
			else printf("0\n");
			return;
		}
		for(int l=1;l<=2000;l++){
			val[l]=0;
			for(int len=1;len<n&&len<=l;len++)
			val[l]+=(l-len+1);
		}
		if(val[n]>K){
			printf("Impossible\n");
			return;
		}
		if(n==2){
			for(int i=1;i<=K;i++)printf("0");
			printf("\n");
			return;
		}
		m=inf;
		memset(f,0,sizeof f);
		f[0][0][0]=1;
		for(int x=0;x<=2000;x++)if(m==inf){
			for(int y=0;y<=K;y++)if(m==inf){
				for(int z=0;z<2;z++)if(f[x][y][z]){
					if(z==1&&y==K){m=x;break;}
					if(x==0&&n<=10){
						for(int l=1;l+x<=2000&&y+val[l]<=K;l++)if(val[l]>=K-200){
							int tx=x+l+1;if(!x)tx--;
							int ty=y+val[l];
							int tz=z;if(l>=n)tz=1;
							if(ty>K)break;
							f[tx][ty][tz]=1;
							pre[tx][ty][tz]=mkp(l,z);
						}
					}else{
						for(int l=1;l+x<=2000&&y+val[l]<=K;l++){
							int tx=x+l+1;if(!x)tx--;
							int ty=y+val[l];
							int tz=z;if(l>=n)tz=1;
							if(ty>K)break;
							f[tx][ty][tz]=1;
							pre[tx][ty][tz]=mkp(l,z);
						}
					}
				}
			}
		}
		if(m==inf){
			printf("Impossible\n");
			return;
		}
		int x=m,y=K,z=1;
		while(m){
			auto [l,tz]=pre[x][y][z];
			for(int i=1;i<=l;i++)printf("0");
			x-=l+1;
			if(x<0)break;
			else printf("1");
			y-=val[l],z=tz;
		}
		printf("\n");
	}
}
void check3(int len){
	if(m<=len)return;
	t[len+1]=-1;
	bool fl=0;
	int res=0;
	for(int i=1;i<=len;i++){
		int lcp=0;
		while(lcp<n&&lcp<len-i+1&&t[i+lcp]==s[1+lcp])lcp++;
		if(lcp==n)fl=1,res+=n-1;
		else{
			bool fl1=0;
			for(int r=i;r<=len;r++){
				if(!fl1&&s[r-i+1]<t[r])break;
				if(t[r]<s[r-i+1])fl1=1;
				res++;
			}
		}
	}
	if(fl&&res==K&&len<=m){
		m=len;
		for(int i=1;i<=len;i++)ans[i]=t[i];
	}
}
void dfs3(int i){
	if(i>n)check3(i-1);
	if(i>20)return;
	t[i]=0,dfs3(i+1);
	t[i]=1,dfs3(i+1);
}
void work3(){
	m=inf;
	dfs3(1);
	if(m==inf)return printf("Impossible\n"),void();
	for(int i=1;i<=m;i++)printf("%d",ans[i]);
	printf("\n");
}
void work(){
	scanf("%d%d",&n,&K);
	scanf("%s",ss+1);
	for(int i=1;i<=n;i++)s[i]=ss[i]-'0';
	s[n+1]=-2;
	if(CT<=3)return work1();
	if(CT<=6)return sub2::work2();
	if(CT<=9)return work3();
	return printf("Impossible\n"),void();
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T=0;
	scanf("%d%d",&CT,&T);
	while(T--)work();
	return 0;
}