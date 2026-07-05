#include<bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
#define MP make_pair
#define ep emplace
#define eb emplace_back
#define ALL(x) x.begin(),x.end()
#define SZ(x) (int)x.size()
#define rep(i,j,k) for(int i=j;i<=k;i++)
#define per(i,j,k) for(int i=j;i>=k;i--)
typedef long long ll;
using namespace std;
bool Mbe;

int read(){
	int s=0;
	char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9')s=s*10+c-'0',c=getchar();
	return s;
}

const int N=255;
int C,n,m,a[N],b[N],c[N];
void Sub1(){
	rep(S,0,(1<<(n-m))-1){
		int len=n;
		rep(i,1,n)c[i]=a[i];
		rep(i,0,n-m-1){
			if(S>>i&1){
				int v=c[len]^c[len-1];
				per(j,len-1,2)c[j]=c[j-1];
				c[1]=v;
			}else{
				int v=c[1]^c[2];
//				if(!S&&len==4)cout<<c[1]<<" "<<c[2]<<" "<<c[3]<<" "<<c[4]<<" "<<v<<endl;
				rep(j,1,len-2)c[j]=c[j+2];
				c[len-1]=v;
			}
			len--;
		}
		bool flag=1;
		rep(i,1,m)flag&=c[i]==b[i];
		if(flag){
			printf("Yes\n");
			rep(i,0,n-m-1)printf("%d ",(S>>i&1)+1);
			putchar('\n');
			return;
		}
	}
	printf("No\n");
}
void Sub3(){
	rep(i,2,n)a[1]^=a[i];
	if(a[1]==b[1]){
		printf("Yes\n");
		rep(i,1,n-1)printf("1 ");
		putchar('\n');
	}else printf("No\n");
}
void work(int L,int R){
	while(L+R>1){
		while(L>1)L-=2,R++,printf("1 ");
		while(R>1)R-=2,L++,printf("2 ");
	}
}
void Sub4(){
	rep(i,1,n)a[i]^=a[i-1];
	rep(p,1,n-1){
		rep(i,1,p)if((a[p]^a[i-1])==b[1]&&(p-i+1)%3==1&&(n-p+2*(i-1))%3==1){
			printf("Yes\n");
			work(i-1,n-p),work(p-i+1,0);
			putchar('\n');
			return;
		}
		rep(i,p+2,n)if((a[p]^a[n]^a[i-1])==b[1]&&(p+2*(n-i+1))%3==0&&(i-p-1)%3==1){
			printf("Yes\n");
			work(p,n-i+1),work(0,i-p-1);
			putchar('\n');
			return;
		}
	}
	printf("No\n");
}
int f[N][N],tr[N][N];
void Sub7(){
	if((n-m)%3)return printf("No\n"),void();
	int pos=0;
	rep(i,1,m)if(a[i]==b[i])pos=i;
	vector<int>res;
	if(pos==m){
		printf("YES\n");
		work(0,n-m+1);
	}else if((n-pos)%2)return printf("No\n"),void();
	else{
		vector<int>vec;
		rep(i,1,(n-pos)/2){
			vec.eb(a[n-i-i+1]^a[n-i-i+2]);
		}
		rep(i,pos+1,m){
			if(SZ(vec)<2)return printf("No\n"),void();
			a[i]=vec.back();vec.pop_back();
			a[i]^=vec.back();vec.pop_back();
			res.eb(1);
			while(a[i]!=b[i]||(i==m&&SZ(vec)>=2)){
				if(SZ(vec)<2)return printf("No\n"),void();
				a[i]^=vec.back();vec.pop_back();
				a[i]^=vec.back();vec.pop_back();
				res.eb(1),res.eb(2);
				vec.eb(a[i]);
			}
		}
	}
	printf("Yes\n");
	for(int x:res)printf("%d ",x);
	putchar('\n');
//	rep(i,1,n)
}

bool Med;
signed main(){
//	freopen("night4.in","r",stdin);
//	freopen("my.out","w",stdout);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	fprintf(stderr,"%.3lfmb\n",(&Mbe-&Med)/1024./1024.);
	C=read();
	for(int T=read();T--;){
		n=read(),m=read();
		rep(i,1,n)a[i]=read();
		rep(i,1,m)b[i]=read();
		int ab=0;
		rep(i,1,n)ab^=a[i];
		rep(i,1,m)ab^=b[i];
		if(ab){
			printf("No\n");
			continue;
		}
		if(C==1||C==2)Sub1();
		else if(m==1)Sub3();
		else if(m==2)Sub4();
		else if(C>=7&&C<=11)Sub7();
	}
	return 0;
}
/*
0 1
50 2
389498151 1001573511 402420860 232898703 574671107 458070308 193331859 160930804 490761346 249476507 365625839 312483969 719115069 797769384 724710756 949737717 281813882 741898872 443561873 694697837 519860273 36576334 740578252 456683863 980680141 809769863 432313633 237071645 880772654 524729015 720569055 898534630 503687478 38230499 43001017 56263116 1001218313 1064187628 230681693 264693300 45846668 444474258 863585659 1064048230 714641967 1021750120 759507924 366358776 773176328 203600423
934474570 917915789
*/

