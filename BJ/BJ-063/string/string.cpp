#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;
const int N=210,M=5010,INF=4000;
char s1[N],s2[N];
int c[N][N],f[M][M],from[M][M];
inline bool cmp(int n,int l,int r){
	for(int i=1,j=l;i<=n&&j<=r;++i,++j)
		if(s1[i]!=s2[j])
			return s1[i]>s2[j];
	return n>r-l+1;
}
inline bool check(int n1,int n2){
	for(int i=1;i<=n2-n1+1;++i){
		bool flag=1;
		for(int j=1;j<=n1;++j)
			flag&=s1[j]==s2[i+j-1];
		if(flag)
			return 1;
	}
	return 0;
}
inline void solve1(){
	memset(s2,0,sizeof s2);
	int n,k;
	scanf("%d%d",&n,&k);
	scanf("%s",s1+1);
	for(int len=n;len<=15;++len)
		for(int state=0;state<1<<len;++state){
			for(int i=0;i<len;++i)
				s2[i+1]='0'+(state>>i&1);
			if(!check(n,len))
				continue;
			int cnt=0;
			for(int l=1;l<=len;++l)
				for(int r=l;r<=len;++r)
					cnt+=cmp(n,l,r);
			if(cnt==k){
				puts(s2+1);
				return;
			}
		}
	puts("Impossible");
}
inline void init(){
	memset(c,0,sizeof c);
	memset(f,0,sizeof f);
	memset(from,0,sizeof from);
	c[0][0]=1;
	for(int i=1;i<N;++i){
		c[i][0]=1;
		for(int j=1;j<N;++j)
			c[i][j]=min(INF,c[i-1][j]+c[i-1][j-1]);
	}
	for(int i=1;i<N;++i){
		for(int j=1;j<N;++j)
			c[i][j]=min(INF,c[i][j]+c[i][j-1]);
	}
	for(int i=0;i<N;++i)
		for(int j=0;j<N;++j)
			--c[i][j];
}
inline void solve2(){
	init();
	int n,k;
	scanf("%d%d",&n,&k);
	scanf("%s",s1+1);
	for(int i=n+1;i<M;++i){
		f[i][c[i-1][n-1]]=1;
		for(int ik=c[n][n];ik<=k;++ik){
			if(ik==c[i-1][n-1])
				continue;
			for(int j=n+1;j<i-1;++j){
				if(ik-c[i-j-1][n-1]<0||!f[j][ik-c[i-j-1][n-1]])
					continue;
				f[i][ik]=1;
				from[i][ik]=j;
				break;
			}
		}
		if(f[i][k]){
			int ni=i,nk=k;
			//printf("*%d %d\n",ni,nk);
			while(ni){
				s2[ni]='1';
				for(int j=ni-1;j>from[ni][nk];--j)
					s2[j]='0';
				int ne=from[ni][nk];
				nk-=c[ni-from[ni][nk]-1][n-1];
				ni=ne;
				//printf("%d %d\n",ni,nk);
			}
			s2[i]=0;
			puts(s2+1);
			return;
		}
	}
	puts("Impossible");
}
int main(){
	//init();
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	//printf("%d\n",c[2][0]);
	int C,T;
	scanf("%d%d",&C,&T);
	while(T--){
		if(C<=3)
			solve1();
		else if(C<=6)
			solve2();
	}
	return 0;
}