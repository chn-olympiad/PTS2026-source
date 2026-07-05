#include<bits/stdc++.h>
namespace Sol{
	std::bitset<3030>F[2][3100][420];bool b;char s[222];int c,n,k,i,j,h,t,d,z,f[420],g[420],H[420],q[420],a[2][420];
	void M(){
		for(scanf("%*d%d",&c);c--;){
			for(d=h=i=t=z=0,scanf("%d%d%s",&n,&k,s);i^n;)if(s[i++]&1)g[a[0][d]=++z]=1,H[d=a[1][d]=++z]=1;
			else H[d=a[0][d]=++z]=1;
			for(j=2,H[z]=0;j;*a[--j]?f[q[t++]=*a[j]]=0:0);
			for(;h^t;)for(j=2,d=q[h++],g[d]+=g[f[d]],H[d]+=H[f[d]];j--;(a[j][d]?f[q[t++]=a[j][d]]:a[j][d])=a[j][f[d]]);
			for(i=z;~i;--i)F[0][1][i].reset(),F[1][1][i].reset(),F[i==z][1][i][g[i]+H[i]]=1;
			for(h=1;h<=k+79;){
				if(F[1][h][**a][k]||F[1][h][*a[1]][k]){
					for(b=1,d=0;h;k-=H[d]+h--*g[d])if(d^z){
						if(F[b][h][a[0][d]][k])d=a[0][d],putchar(48);
						else d=a[1][d],putchar(49);
					}else{
						if(F[0][h][a[0][d]][k])b=0,d=a[0][d],putchar(48);
						else if(F[0][h][a[1][d]][k])b=0,d=a[1][d],putchar(49);
						else if(F[1][h][a[0][d]][k])d=a[0][d],putchar(48);
						else if(F[1][h][a[1][d]][k])d=a[1][d],putchar(49);
					}putchar(10);goto _;
				}
				for(i=z,++h;i--;)F[0][h][i]=(F[0][h-1][a[0][i]]|F[0][h-1][a[1][i]])<<H[i]+h*g[i],F[1][h][i]=(F[1][h-1][a[0][i]]|F[1][h-1][a[1][i]])<<H[i]+h*g[i];
				F[0][h][z].reset(),F[1][h][z]=(F[0][h-1][a[0][z]]|F[0][h-1][a[1][z]]|F[1][h-1][a[0][z]]|F[1][h-1][a[1][z]])<<H[z]+h*g[z];
			}
			puts("Impossible");_:memset(g,0,z+1<<2),memset(H,0,z+1<<2),memset(*a,0,z+1<<2),memset(a[1],0,z+1<<2);
		}
	}
}
int main(){return freopen("string.in","r",stdin),freopen("string.out","w",stdout),Sol::M(),0;}
