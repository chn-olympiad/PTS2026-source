#include<bits/stdc++.h>
#define ll long long
#define N 400005
#define wk(x) write(x),putchar(' ')
#define wh(x) write(x),putchar('\n')
#define YES printf("Yes\n")
#define NO printf("No\n")
using namespace std;
int n,m,k,jk,ans,sum,num,cnt,tot,L,R,flag;
int head[N],dis[N],vis[N],wis[N],f[N];

void read(int &x){
	x=0;int ff=1;char ch=getchar();
	while(!(ch>='0'&&ch<='9')) ff=(ch=='-'?-1:ff),ch=getchar();
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+ch-'0',ch=getchar();
	x*=ff;return;
}

void write(int x){
	if(x<0){x=-x;putchar('-');}
	if(x>=10) write(x/10);
	putchar('0'+(x%10));return;
}

void dfs(int x){
	if(flag) return;
	if(x>n-m){
		for(int i=L;i<=R;i++) if(wis[i]!=vis[i-L+1]) return;
		YES;
		for(int i=1;i<x-1;i++) wk(head[i]);
		write(head[x-1]);
		puts("");
		flag=1;
		return;
	}
	int xx=wis[R],yy=wis[R-1];
	wis[--L]=wis[R]^wis[R-1];R-=2;
	head[x]=2;dfs(x+1);++L;R+=2;wis[R]=xx,wis[R-1]=yy;
	xx=wis[L],yy=wis[L+1];
	wis[++R]=wis[L]^wis[L+1];L+=2;
	head[x]=1;dfs(x+1);R--;L-=2;wis[L]=xx,wis[L+1]=yy;
}

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read(jk),read(jk);while(jk--){
		read(n),read(m);ans=sum=0;tot=N/2;
		for(int i=1;i<=n;i++) read(dis[i]),ans^=dis[i],wis[++tot]=dis[i];
		for(int i=1;i<=m;i++) read(vis[i]),sum^=vis[i];
		if(n==m){bool flg=0;
			for(int i=1;i<=n&&!flg;i++){
				if(dis[i]!=vis[i]) flg=1;
			}
			if(flg) NO;
			else {YES;puts("");}
		}else if(m==1){
			if(ans==vis[1]){
				YES;
				for(int i=1;i<n-m;i++) wk(1);
				write(1);puts("");
			}else NO;
		}else{
			if(n>=50&&ans!=sum){
				NO;
				continue;
			}
			flag=0;
			L=N/2+1;R=tot;
			dfs(1);
			if(!flag) NO;
		}
	}
	return 0;
}/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
