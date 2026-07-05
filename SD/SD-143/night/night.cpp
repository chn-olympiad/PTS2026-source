#include<bits/stdc++.h>
#define fst first
#define snd second
using namespace std;
typedef long long ll;
ll R(){
    ll w=0,f=1;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-') f=-f;c=getchar();}
    while(c>='0'&&c<='9'){w=w*10-'0'+c;c=getchar();}
    return w*f;
}
void W(ll x){
    if(x<0) putchar('-'),x=-x;
    if(x>9) W(x/10);
    putchar('0'+x%10);
}
int const N=260;
ll a[N],b[N],c[N],pre[N];
int f[N][N],lst[N][N],ans[N],n,m;
namespace sub1{
	void solve(){
		for(int s=0;s<=(1<<(n-m));s++){
			int l=101,r=n+100,stb=100;
			for(int i=1;i<=n;i++) c[i+stb]=a[i];
			for(int i=0;i<n-m;i++){
				if(s>>i&1){
					c[l-1]=c[r]^c[r-1];
					l--,r-=2;
				}
				else{
					c[r+1]=c[l]^c[l+1];
					r++,l+=2;
				}
			}
			int flg=1;
			for(int i=1;i<=m;i++){
				if(c[l+i-1]!=b[i]) flg=0;
			}
			if(flg){
				printf("Yes\n");
				for(int i=0;i<n-m;i++){
					printf("%d ",(s>>i&1)+1);
				}
				printf("\n");
				return;
			}
		}
		printf("No\n");
	}
}
namespace sub3{
	void solve(){
		f[0][0]=1,lst[0][0]=-1;
		for(int i=1;i<=n;i++) for(int j=1;j<=m;j++) f[i][j]=lst[i][j]=0;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=m;j++){
				if(a[i]==b[j]){
					if(f[i-1][j-1]&&lst[i-1][j-1]==i-2){
						f[i][j]=1,lst[i][j]=i-1;
					}
				}
				for(int k=i%3-1;k<i-1;k+=3){
					if((pre[k]^pre[i])==b[j]&&f[k][j-1]){
						f[i][j]=1,lst[i][j]=k;
					}
				}
			}
		}
		if(f[n][m]){
			printf("Yes\n");
			int len=0;
			int i=n,j=m,wt=0;
			while(i||j){
				// printf("i=%d j=%d\n",i,j);
				int k=i-lst[i][j];
				int o=k/3;
				while(o--){
					ans[++len]=2;
					ans[++len]=2;
					ans[++len]=1;
				}
				if(k!=1){
					wt++,len--;
				}
				i=lst[i][j],j--;
			}
			while(wt) ans[++len]=1,wt--;
			for(int i=1;i<=len;i++) printf("%d ",ans[i]);
			printf("\n");
		}
		else{
			printf("No\n");
		}
	}
}
int main(){
	 freopen("night.in","r",stdin);
	 freopen("night.out","w",stdout);
	int _id=R(),T=R();
	while(T--){
		n=R(),m=R();
		for(int i=1;i<=n;i++) a[i]=R(),pre[i]=pre[i-1]^a[i];
		for(int i=1;i<=m;i++) b[i]=R();
		if(m==1){
			if(pre[n]==b[1]){
				printf("Yes\n");
				for(int i=1;i<n;i++) printf("1 ");
				printf("\n");
			}
			else printf("No\n");
			continue;
		}
		if(n==m){
			int flg=1;
			for(int i=1;i<=n;i++) flg&=(a[i]==b[i]);
			if(flg) printf("Yes\n\n");
			else printf("No\n");
			continue;
		}
		if(n<=16&&m<=16){
//			cerr<<"sub1\n";
			sub1::solve();
			continue;
		}
		else if(_id>=7&&_id<=11){
//			cerr<<"sub3"<<endl;
			sub3::solve();
			continue;
		}
	}
    return 0;
}
/*
7 1
50 18
1 1 1 514626278 50373586 936979274 474203140 767672930 93812958 365873762 210442130 503072256 696984254 501807328 620485900 872654104 978138854 46234584 975465334 141154728 412545848 340891570 248563898 659168378 962522232 273803044 794839620 562812766 74009090 919176378 797730978 434038644 901846608 212203994 629345654 206062880 917276146 193489022 986410572 650882050 26373126 368475476 844638652 743931770 548184858 893520386 634862086 93238494 411137434 357692510
1 1 1 509633734 424009200 880239806 928888338 46234584 776924908 1060220256 635608412 10161004 484958972 206062880 1025830284 140825372 775341528 140391706



7 1
8 5
1 1 1 3 4 4 4 5
1 1 1 3 1
*/
