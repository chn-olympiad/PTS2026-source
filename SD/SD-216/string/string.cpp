#include<bits/stdc++.h>
using namespace std;
const int INF=1000000000;
int n,k,et=0;
char s[205],ss[205];
int st[205][2],pp[205],sh[205][2],sg[205][2],K;
int v[2][85][205][3005],f[2][85][205][3005];
bool p[2][85][205][3005];
int dfs(int h,int w,int g,int b){
	if(h>k||g>K)return INF;
	if(h==k&&b)return 0;
	if(v[b][g][w][h]==et)return f[b][g][w][h];
	v[b][g][w][h]=et;
	int ans=INF;
	for(int i=0;i<2;++i){
		int hh=h+g+sh[w][i],ww=st[w][i],gg=g+sg[w][i],bb=(b||ww==n);
		if(hh==h&&ww==w&&gg==g&&bb==b)continue;
		int db=dfs(hh,ww,gg,bb)+1;
		if(ans>db)ans=db,p[b][g][w][h]=i;
	}
	return f[b][g][w][h]=ans;
}
void dfss(int h,int w,int g,int b){
	if(h>k||g>K)assert(0);
	if(h==k&&b)return;
	int i=p[b][g][w][h];
	putchar('0'+i);
	int hh=h+g+sh[w][i],ww=st[w][i],gg=g+sg[w][i],bb=(b||ww==n);
	if(hh==h&&ww==w&&gg==g&&bb==b)assert(0);
	dfss(hh,ww,gg,bb);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int te,T;scanf("%d%d",&te,&T);
	while(T--){
		++et;scanf("%d%d",&n,&k);
		scanf("%s",s+1);s[n+1]=0;
		for(int i=0;i<=n;++i)for(int j=0;j<2;++j){
			int h=i+1;
			for(int l=1;l<=i;++l)ss[l]=s[l];
			ss[i+1]=j+'0';st[i][j]=0;
			int ff=0;
			for(int a=1;a<=h;++a){
				int fl=h-a+1;
				for(int l=1;l<=h-a+1;++l)if(s[l]!=ss[a+l-1]){
					fl=l-1;break;
				}
				pp[a]=fl;
				if(!ff&&fl==h-a+1)st[i][j]=h-a+1,ff=1;
			}
			sh[i][j]=sg[i][j]=0;
			for(int a=1;a<=h;++a)if(pp[a]>=h-a){
				if(pp[a]==h-a+1){
					if(h-a+1<n)++sh[i][j];
				}else{
					if(ss[h]<s[h-a+1])++sh[i][j],++sg[i][j];
				}
			}
		}
		K=0;while((K+1)*(K+2)/2<=k)++K;
		if(n==1&&s[1]=='0'){
			puts("Impossible");continue;
		}
		int ans=dfs(0,0,0,0);
		if(ans>1e8){
			puts("Impossible");continue;
		}
		dfss(0,0,0,0);putchar('\n');
	}
	return 0;
}
