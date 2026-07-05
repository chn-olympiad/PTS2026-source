#include <cstdio>
#include <algorithm>
#include <vector>
#include <cstring>
#include <cassert>
using namespace std;

void read(int &x){
	x=0;
	int f=1;
	char c=getchar();
	while(!('0'<=c && c<='9')){
		if(c=='-'){
			f=-1;
		}
		c=getchar();
	}
	while('0'<=c && c<='9'){
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	x*=f;
}
struct Rikka{
	short p,z,v,ok;
	Rikka(){}
	Rikka(short pp,short zz,short vv,short o){
		p=pp;
		z=zz;
		v=vv;
		ok=o;
	}
} q[100000010];
signed prv[100000010];
bool vis[2][210][80][3010];
int c,t,hd,tl,nxt[210],tr[210][2],dpt[210];
int n,k;
char s[210],res[6010];
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	read(c);
	read(t);
	while(t--){
		memset(vis,0,sizeof(vis));
		memset(nxt,0,sizeof(nxt));
		memset(tr,0,sizeof(tr));
		memset(dpt,0,sizeof(dpt));
		read(n);
		read(k);
		scanf(" %s",s+1);
		tr[0][s[1]-'0']=1;
		for(int i=1;i<=n;i++){
			dpt[i]=dpt[nxt[i]]+1;
			if(i!=n){
				tr[i][s[i+1]-'0']=i+1;
			}
			for(int j=0;j<=1;j++){
				if(tr[i][j]){
					nxt[tr[i][j]]=tr[nxt[i]][j];
				}else{
					tr[i][j]=tr[nxt[i]][j];
				}
			}
		}
		q[hd=tl=1]=Rikka(0,0,0,0);
		vis[0][0][0][0]=1;
		while(hd<=tl){
			short p=q[hd].p,z=q[hd].z,v=q[hd].v,o=q[hd].ok;
			//printf("%d %d %d %d\n",p,z,v,o);
			if(v==k && o){
				int tp=0;
				while(hd!=1){
					res[++tp]=prv[hd]&1;
					hd=prv[hd]>>1;
				}
				for(int i=tp;i;i--){
					putchar(res[i]+'0');
				}
				putchar('\n');
				goto die;
			}
			{
				short nwp=tr[p][0],nwz=z+dpt[p]-dpt[nwp]+1,nwo=o;
				if(nwp==n){
					nwp=nxt[nwp];
					nwo=1;
				}
				short nwv=v+nwz+dpt[nwp];
				if(nwv<=k && !vis[nwo][nwp][nwz][nwv]){
					vis[nwo][nwp][nwz][nwv]=1;
					q[++tl]=Rikka(nwp,nwz,nwv,nwo);
					prv[tl]=hd*2;
				}
			}
			{
				short nwp=tr[p][1],nwz=z,nwo=o;
				if(nwp==n){
					nwp=nxt[nwp];
					nwo=1;
				}
				short nwv=v+nwz+dpt[nwp];
				if(nwv<=k && !vis[nwo][nwp][nwz][nwv]){
					vis[nwo][nwp][nwz][nwv]=1;
					q[++tl]=Rikka(nwp,nwz,nwv,nwo);
					prv[tl]=hd*2+1;
				}
			}
			hd++;
		}
		printf("Impossible\n");
		die:;
	}
	return 0;
} 
