#include<bits/stdc++.h>
using namespace std;
int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
int c,n;
int m;
struct op{
	int v,net;
}e[200100];
int h[100100],tot;
void add(int x,int y){
	e[++tot].v=y,e[tot].net=h[x];
	h[x]=tot;
}
int s,t,ox,oy,r;
//A
int ro=0,cn[100100];
int ch[100100],wi;
int ans=0;
void d1(){
	ch[1]=s,ch[2]=t,ch[3]=ro;
	if(s==ro||t==ro) wi=2;
	else wi=3;
	
	int pl=wi;
	if(ox==0) pl=1;
	for(int i=1;i<=pl;i++){
		int u=ch[i];
		if(oy==0){
			if(ro!=u&&ro!=t&&u!=t){
				if(r>=3) ans++;
			}
			else if(u==t){
				if(r>=1) ans++;
			}
			else if(r>=2) ans++;
		}
		else{
			for(int j=1;j<=3;j++){
				int v=ch[j];
				if(ro!=u&&ro!=v&&u!=v){
					if(r>=3) ans++;
				}
				else if(u==v){
					if(r>=1) ans++;
				}
				else if(r>=2) ans++;
			}
		}
	}
	printf("%d\n",ans);
}
//B

int dfn[100100],ji,f[100100][30],dep[100100];
int lg[100100];
void buil(int o,int fa){
	dfn[o]=++ji;
	dep[o]=dep[fa]+1;
	f[ji][0]=fa;
	for(int i=h[o];i;i=e[i].net){
		int vv=e[i].v;
		if(vv==fa) continue;
		buil(vv,o);
	}
}
int mi(int x,int y){
	if(dep[x]<dep[y])
		return x;
	else return y;
}
int lc(int x,int y){
	if(dfn[x]>dfn[y]) swap(x,y);
	if(x==y) return x;
	int lx=dfn[x]+1,ly=dfn[y];
	int L=lg[ly-lx+1];
	return mi(f[lx][L],f[ly-(1<<L)+1][L]);
}
void d2(){
	if(ox==1&&oy==0) ans=1;
	if(ox==0&&oy==1) ans=1;
	if(ox==1&&oy==1){
		int lll=lc(s,t);
		ans=dep[s]+dep[t]-dep[lll]-1;
	}
	printf("%d\n",ans);
} 

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read();
	n=read();
	dep[1]=1;	
	for(int i=1;i<n;i++){
		lg[i+1]=lg[(i+1)>>1]+1;
		int u=read(),v=read();
		cn[u]++,cn[v]++;
		add(u,v),add(v,u);
		if(cn[u]!=1) ro=u;
		if(cn[v]!=1) ro=v;
	}
	m=read();
	buil(1,0);
	for(int i=1;i<=lg[n];i++){
		for(int j=1;j+(1<<i)-1<=n;j++){
			f[j][i]=mi(f[j][i-1],f[j+(1<<(i-1))][i-1]);
		}
	}
	while(m--){
		ans=0;
		s=read(),t=read(),ox=read(),oy=read(),r=read();
		if(c==1){
			d1();
		}
		else if(c==2){
			d2();
		}
	}
	return 0;
}