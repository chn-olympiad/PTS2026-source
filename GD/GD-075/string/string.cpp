#include<bits/stdc++.h>
using namespace std;
const int N=205;
const int K=3e3+5;
const int SQ=105;
int c,t,n,k,s,p,ans,ans2,f[K][2];
char a[N],b[N],res[N];//原来，答案 
bool flag,g[SQ][SQ][K][2];
array<int,4> gr[SQ][SQ][K][2];
pair<int,int> fr[K][2];
bool eq(int l,int r){
	for(int i=l;i<=r;i++) if(a[i-l+1]!=b[i]) return false;
	return true;
}
bool cmp(int l,int r){
	for(int i=1;i<=min(n,r-l+1);i++) if(a[i]!=b[l+i-1]) return b[l+i-1]<a[i];
	return r-l+1<n;
}
void dfs(int u,int len){
	if(u>len){
		flag=0;
		for(int i=1;i<=len-n+1;i++) if(eq(i,i+n-1)) flag=1;
		if(!flag) return;
		s=0;
		for(int i=1;i<=len;i++) for(int j=i;j<=len;j++) if(cmp(i,j)) s++;
		if(s==k){
			ans=len;
			for(int i=1;i<=len;i++) res[i]=b[i];
		}
		return;
	}
	b[u]='0';
	dfs(u+1,len);
	b[u]='1';
	dfs(u+1,len);
}
int slv(int x){
	if(x<n) return x*(x+1)/2;
	else return (x-n+1)*(n-1)+n*(n-1)/2;
}
void print(int x,int y){
	if(x-slv(fr[x][y].first)>0){
		print(x-slv(fr[x][y].first),fr[x][y].second);
		printf("1");
	}
	for(int i=1;i<=fr[x][y].first;i++) printf("0");
}
void print2(int i,int j,int l,int r){
	printf("%d",gr[i][j][l][r][3]);
	if(i>1) print2(i-1,gr[i][j][l][r][0],gr[i][j][l][r][1],gr[i][j][l][r][2]);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d%s",&n,&k,a+1);
		if(c<=3){
			ans=0;
			for(int i=1;i<=15;i++){
				dfs(1,i);
				if(ans) break;
			}
			if(ans) for(int i=1;i<=ans;i++) printf("%c",res[i]);
			else printf("Impossible");
			printf("\n");
		}
		else if(4<=c&&c<=6){
			for(int i=0;i<=k;i++) f[i][0]=f[i][1]=1e9;
			f[0][0]=0;
			for(int i=1;i<=k;i++){
				p=slv(i);
				if(p>k) break;
				for(int j=p;j<=k;j++){
					for(auto l:{0,1}){
						if(f[j-p][l]+i+1<f[j][l]){
							f[j][l]=f[j-p][l]+i+1;
							fr[j][l]=make_pair(i,l);
						}
					}
					if(i>=n){
						if(f[j-p][0]+i+1<f[j][1]){
							f[j][1]=f[j-p][0]+i+1;
							fr[j][1]=make_pair(i,0);
						}
					}
				}
			}
			if(f[k][1]>=1e9) printf("Impossible");
			else print(k,1);
			printf("\n");
		}
		else if(7<=c&&c<=9){
			g[0][0][0][0]=1;
			for(int i=1;i<=100;i++){//第几个 
				for(int j=0;j<=i;j++){//有几个 1 的前缀 
					//往前加个 0
					for(int l=i;l<=k;l++){//小串数量 
						for(auto r:{0,1}) if(g[i-1][j][l-i][r]){
							g[i][0][l][r]=1;
							gr[i][0][l][r]={j,l-i,r,0};
						}
					}
					if(j==0) continue;
					//往前加个 1 
					if(j>=n) p=n-1;
					else p=i;
					for(int l=p;l<=k;l++){//小串数量 
						for(auto r:{0,1}) if(g[i-1][j-1][l-p][r]){
							g[i][j][l][r]=1;
							gr[i][j][l][r]={j-1,l-p,r,1};
						}
						if(j>=n) if(g[i-1][j-1][l-p][0]){
							g[i][j][l][1]=1;
							gr[i][j][l][1]={j-1,l-p,0,1};
						}
					}
				}
				flag=0;
				for(int j=0;j<=i;j++) if(g[i][j][k][1]){
					ans=i;
					ans2=j;
					flag=1;
					break;
				}
				if(flag) break;
			}
			if(flag) print2(ans,ans2,k,1);
			else printf("Impossible");
			printf("\n");
			for(int i=0;i<=100;i++) for(int j=0;j<=100;j++) for(int l=0;l<=k;l++) for(auto r:{0,1}) g[i][j][l][r]=0;
		}
	}
	return 0;
}
