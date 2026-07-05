#include<bits/stdc++.h>
#define ll long long
#define N 200005
#define wk(x) write(x),putchar(' ')
#define wh(x) write(x),putchar('\n')
using namespace std;
int n,m,k,jk,ans,sum,num,cnt,tot,F;char a[N];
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

int pd(int x){int G=0;
	for(int i=1;i<=x;i++){
		for(int j=i;j<=x;j++){
			int z=1;
			for(int p=1;p+i-1<=j&&z&&p<=n;p++){
				if(wis[i+p-1]>vis[p]) z=0;
				else if(wis[i+p-1]<vis[p]) break;
				if(p==n) z=0;
			}
			if(z==1) G++;
		}
	}return G;
}

bool check(int x){
	for(int i=0;i<=x;i++){tot=cnt=0;
		for(int j=1;j<=i;j++) wis[++tot]=dis[++cnt];
		for(int j=1;j<=n;j++) wis[++tot]=vis[j];
		for(int j=i+1;j<=x;j++) wis[++tot]=dis[++cnt];
//		for(int j=1;j<=tot;j++) wk(wis[j]);puts("");
		if(pd(n+x)==m) return 0;
	}return 1;
}

void dfs(int x,int y){
	if(F) return;
	if(x>y){
		if(!check(y)){
			F=1;
			for(int i=1;i<=tot;i++) write(wis[i]);
			puts("");
		}
		return;
	}
	dis[x]=0;dfs(x+1,y);
	dis[x]=1;dfs(x+1,y);
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	read(jk),read(jk);while(jk--){
		read(n),read(m);
		scanf("%s",a+1);F=0;
		for(int i=1;i<=n;i++) vis[i]=a[i]-'0';
		for(int i=0;i<=15;i++) dfs(1,i);
		if(!F) puts("Impossible");
	}
	return 0;
}/*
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

0 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000

*/
