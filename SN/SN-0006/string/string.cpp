#include<bits/stdc++.h>
using namespace std;
const int N=2e3+5,M=5e7+5,K=1e5+5;
char ch[N],dd[M];
int n,k,ans,INF,all,a[N],sm[N],f[N][2],hd[K],d[M],g[M];
struct edge{
	int v,nxt;
}e[M];
int hsh(short a,short b,short c,short d){
//	int tt=a*2005*75*155+b*2005*155+c*2005+d;
//	cerr<<tt/2005/155/75;
	return a*2005*155*75+b*2005*75+c*2005+d; 
}
void dehsh(int x,short& a,short& b,short& c,short& d){
	d=x%2005;
	x/=2005;
	c=x%75;
	x/=75;
	b=x%155;
	x/=155;
	a=x;
}
bool v[M];
int cmp(int x,char s){
	int res=0;
	while(x && ch[x+1]!=s) x=a[x];
	res=x+1;
	if(x==0 && ch[1]!=s) res=0;
	return res;
}
void add(int x,int y){
	e[++all].nxt=hd[x];
	e[all].v=y;
	hd[x]=all;
}
void tfd_min(short x,short y,short md,short z,short w,short p,short D,int xx){
	short rd=md;
	if(x==n) rd=1;
	int yy=0;
	if(w+p+y+sm[x]-(x==n)>k || w+y>70) return;
	yy=hsh(rd,x,w+y,w+p+y+sm[x]-(x==n));
//	cerr<<yy<<'\n';
	
	if(d[yy]>d[xx]+1){
		d[yy]=d[xx]+1;
		g[yy]=xx;
		dd[yy]=D;
		add(d[yy],yy);
	}
	if(rd==1 && w+p+y+sm[x]-(x==n)==k){
		if(d[yy]<d[ans] || !ans) ans=yy;
	}
}
//int cnt=0;
void dijkstra(){
	int xx=hsh(0,0,0,0);
	d[xx]=0;
	add(d[xx],xx);
	for(int I=0;I<K;I++){
		for(int J=hd[I];J;J=e[J].nxt){
			int x=e[J].v;
			if(v[x]) continue;
			v[x]=1;
//			cnt++;
//			if(cnt%10000==0){
//				short a,b,c,d;
//				dehsh(x,a,b,c,d);
//				cout<<a<<' '<<b<<' '<<c<<' '<<d<<'\n';
//			}
			short aa,i,l,j;
			dehsh(x,aa,i,l,j);
			int _0=f[i][0],_1=f[i][1];
			int nxt=sm[i]-sm[_0]+1;
			if(i==n) nxt--;
			tfd_min(_0,nxt,aa,i,l,j,'0',x);
			tfd_min(_1,0,aa,i,l,j,'1',x);
		}
	}
}
void print(int x){
	if(!x) return;
	print(g[x]);
	cout<<dd[x];
}
int main(){
//	system("fc recollector3.out recollector3.ans");
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int Cc,T;scanf("%d%d",&Cc,&T);
//	cout<<Cc<<' '<<T<<'\n';
	while(T--){
		memset(d,0x3f,sizeof(d));
		memset(a,0,sizeof(a));
		memset(sm,0,sizeof(sm));
		memset(g,0,sizeof(g));
		memset(dd,0,sizeof(dd));
		memset(v,0,sizeof(v));
		memset(hd,0,sizeof(hd));
		all=0;ans=5e7;
		INF=d[0];
		scanf("%d%d%s",&n,&k,ch+1);
//		cout<<n<<' '<<k<<'\n';
//		cout<<(ch+1)<<'\n';
		int B=sqrt(k)*2+1;
		sm[1]=1;
		for(int i=2;i<=n;i++){
			int x=a[i-1];
			while(x && ch[x+1]!=ch[i]) x=a[x];
			a[i]=x+1;
			if(x==0 && ch[1]!=ch[i]) a[i]=0;
			sm[i]=sm[a[i]]+1;
		}
		for(int i=0;i<=n;i++) f[i][0]=cmp(i,'0'),f[i][1]=cmp(i,'1');
		dijkstra(); 
//		cout<<ans<<' ';
		if(d[ans]==INF) printf("Impossible\n");
		else print(ans),cout<<'\n';
	}
}
//10min
//40min
//100min 64pts
//101min 100pts
/*
0 2
8 100
01000100
*/
