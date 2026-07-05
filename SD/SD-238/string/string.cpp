#include<bits/stdc++.h>
using namespace std;
inline int _(){
	int f=1,x=0;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-')f=-f;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+ch-'0';
		ch=getchar();
	}
	return f*x;
}
inline void __(int x,int opt){
	char ch[185];
	int top=0;
	if(x<0)putchar('-'),x=-x;
	do{
		ch[++top]=x%10+'0';
		x/=10;
	}while(x);
	for(int i=top;i>=1;i--)putchar(ch[i]);
	if(opt==1)putchar(' ');
	if(opt==2)putchar('\n');
}
int c,T;
int n,k;
char s[205],t[205],tt[205];
bool check(int l,int r){
	for(int i=l;i<=r;i++)tt[i-l+1]=t[i];
	for(int i=1;i<=r-l+1;i++){
		if(i>n)return 0;
		if(tt[i]>s[i])return 0;
		if(tt[i]<s[i])return 1;
	}
	if(r-l+1>=n)return 0;
	return 1;
}
void _15pts(){
	for(int len=n;len<=15;len++){
		for(int i=0;i<(1<<len);i++){
			int cnt=0;
			bool flg=0;
			for(int j=0;j<len;j++){
				if(i&(1<<j))t[j+1]='1';
				else t[j+1]='0';
			}
//			cout<<len<<' '<<i<<' ';for(int j=1;j<=len;j++)cout<<t[j];cout<<endl;
			for(int l=1;l+n-1<=len;l++){
				bool okk=1;
				for(int j=l;j<=l+n-1;j++)okk&=(t[j]==s[j-l+1]);
				if(okk){
					flg=1;
					break;
				}
			}
			if(!flg)continue;
			for(int l=1;l<=len;l++){
				for(int r=l;r<=len;r++){
					if(check(l,r))cnt++;
				}
			}
			if(cnt==k){
				for(int j=1;j<=len;j++)putchar(t[j]);putchar('\n');
				return;
			}
		}
	}
	printf("Impossible\n");
	return;
}
bool f[505][55][2005];
short shu[505][55][2005],prey[505][55][2005],prez[505][55][2005];
void dfs(int x,int y,int z){
	if(x==n){
		for(int i=1;i<=n;i++)__(0,0);
		return;
	}
	dfs(x-1,prey[x][y][z],prez[x][y][z]);
	__(shu[x][y][z],0);
	
}
void _15pts_2(){
	f[n][n-1][n*(n+1)/2-1]=1;
	for(int i=n;i<=500;i++){
		for(int j=0;j<=n-1;j++){
			for(int kk=0;kk<=k;kk++){
				if(!f[i][j][kk])continue;
				f[i+1][0][kk]=1;
				shu[i+1][0][kk]=1;
				prey[i+1][0][kk]=j;
				prez[i+1][0][kk]=kk;
				int d=min(n-1,j+1);
				if(kk+d>k)continue;
				f[i+1][min(n-1,j+1)][kk+d]=1;
				shu[i+1][min(n-1,j+1)][kk+d]=0;
				prey[i+1][min(n-1,j+1)][kk+d]=j;
				prez[i+1][min(n-1,j+1)][kk+d]=kk;
			//	cout<<i<<' '<<j<<' '<<kk<<endl;
			}
		}
		int flg=-1;
		for(int j=0;j<=n-1;j++)if(f[i][j][k])flg=j;
		if(flg!=-1){
			dfs(i,flg,k);printf("\n");
			return;
		}
	}
	printf("Impossible\n");
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=_();T=_();
	while(T--){
		n=_();k=_();
		scanf("%s",s+1);
		if(c<=3)_15pts();
		else if(4<=c&&c<=6){
			_15pts_2();
			for(int i=1;i<=501;i++){
				for(int j=0;j<=n-1;j++){
					for(int kk=0;kk<=k;kk++){
						f[i][j][kk]=0;
						shu[i][j][kk]=0;
						prey[i][j][kk]=0;
						prez[i][j][kk]=0;
					}
				}
			}
		}
	}
}

