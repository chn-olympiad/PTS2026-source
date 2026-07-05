//几载风雪卷刃 朔风同孤昼
//瞧得乱世一般嶙峋瘦
//塞外硝烟未断 黄云遍地愁
//侥幸红梅久不曾下枝头
//长烟入怀 潦草作运筹
//踏过飞沙拔剑斩仇寇
//残阳暮火 春风上重楼
//乱世烽火不尽长安囚
//我自关山点酒 千秋皆入喉
//更有沸雪酌与风云某
//我是千里故人 青山应白首
//年少犹借银枪逞风流
#include<bits/stdc++.h>
#define mod 998244353
using namespace std;
int powdv(int x,int y=mod-2){
	int ans=1;
	while(y){
		if(y&1)ans=1ll*ans*x%mod;
		y>>=1,x=1ll*x*x%mod;
	}
	return ans;
}
//mp.reserve(1024);
//mp.max_load_factor(0.25);
namespace file_read{
	char ib[1<<25],*ip1=ib,*ip2=ib;
	inline char gc(){
		return (((ip1==ip2)&&(ip2=(ip1=ib)+fread(ib,1,1<<24,stdin))),(ip1==ip2?EOF:*ip1++));
	}
	inline int read(){
		int x=0;char c=gc();
		while(c<'0'||c>'9')c=gc();
		while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^'0'),c=gc();
		return x;
	}
	char ob[1<<25],*op=ob;
	inline void pc(char c){
		*op++=c;
	}
	void write(int x){
		if(x<10){
			pc(x+'0');return;
		}
		write(x/10);pc(x%10+'0');
	}
	void final_write(){
		fwrite(ob,op-ob,1,stdout);
	}
}
using namespace file_read;
vector<int>g[5005];
int md[5005],sz[5005],ny[5005];
void dfs1(int x,int la){
	md[x]=1,sz[x]=1;
	for(auto cu:g[x]){
		if(cu==la)continue;
		dfs1(cu,x);md[x]=max(md[x],md[cu]+1);
		sz[x]+=sz[cu];
	}
}
int ans,ez[5005],dd[5005],f[5005][5005];
int f1[5005],f2[5005],f3[5005];
inline void jia(int& x,int y){
	if((x+=y)>=mod)x-=mod;
}
void dfs2(int x,int la){
	for(auto cu:g[x]){
		if(cu==la)continue;
		dfs2(cu,x);
	}
	int t=0;
	for(auto cu:g[x]){
		if(cu==la)continue;
		ez[++t]=cu;
	}
	dd[x]=md[x];memset(f[x],0,sizeof(f[x]));
	if(!t){
		f[x][1]=1;
	}else{
		int h=0;f1[0]=1;
		for(int i=1;i<=t;++i){
			int y=ez[i],d=dd[y];
			for(int j=0;j<=h;++j)for(int k=1;k<=d;++k){
				f2[j+k]=(f2[j+k]+1ll*f1[j]*f[y][k])%mod;
			}
			h+=dd[y];
			for(int j=0;j<=h;++j)f1[j]=f2[j],f2[j]=0;
		}
		for(int i=1;i<=t;++i){
			int y=ez[i],gx=sz[x]-1-sz[y];
			for(int j=0;j<=h;++j)f3[j]=f1[j];
			int d=dd[y],yy=powdv(f[y][d]);
			for(int j=h;j>=d;--j){
				int dj=1ll*f3[j]*yy%mod;
				for(int k=1;k<=d;++k){
					int ds=1ll*f[y][k]*dj%mod;
					jia(f3[j-d+k],mod-ds);
					int gl=1ll*k*ny[j-d+k]%mod*ds%mod;
					jia(f[x][k+1],gl);
					ans=(ans+1ll*gl*gx)%mod;
				}
			}
		}
	}
	while(!f[x][dd[x]])--dd[x];
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int te=read(),T=read();
	assert(te>=0);
	while(T--){
		int n=read();
		for(int i=1;i<=n;++i)g[i].clear();
		for(int i=1;i<=n;++i)ny[i]=powdv(i);
		for(int i=1;i<n;++i){
			int u=read(),v=read();
			g[u].emplace_back(v);
			g[v].emplace_back(u);
		}
		dfs1(1,0);
		ans=0;dfs2(1,0);
		write(ans),pc('\n');
	}
	final_write();
	return 0;
}
