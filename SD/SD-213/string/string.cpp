#include<bits/stdc++.h>
#define fi first
#define se second
using namespace std;
using ll=long long;
using pii=pair<int,int>;
using ull=unsigned long long;
inline void read(int &a){
	a=0;register char c=getchar();bool ff=0;
	while(c<'0'||'9'<c){if(c=='-') ff=1;c=getchar();}
	while('0'<=c&&c<='9'){a=(a<<3)+(a<<1)+(c^48);c=getchar();}
	if(ff) a=-a;
}
const int N=205,K=3005,inf=0x3f3f3f3f;
int a[N],n,k,p1[N],tlen1,ans1[N];
void chk(int len){
	bool ff=0;int cnt=0;
	for(int i=1;i<=len;i++){
		for(int j=i,t=1;j<=len;j++,t++){
			if(p1[j]>a[t]) break;
			if(p1[j]<a[t]){cnt+=len-j+1;break;}
			if(t==n){ff=1;break;}
			else cnt++;
		}
	}
	if(ff&&cnt==k){
		tlen1=len;
		for(int i=1;i<=len;i++) ans1[i]=p1[i];
	}
}
void dfs1(int len){
	if(len<tlen1){p1[len]='0';chk(len);dfs1(len+1);}
	if(len<tlen1){p1[len]='1';chk(len);dfs1(len+1);}
}
void work(){
	tlen1=16;dfs1(1);
	if(tlen1==16) printf("Impossible");
	else for(int i=1;i<=tlen1;i++) printf("%c",ans1[i]);
	printf("\n");
}
void solve1(){
	read(n);read(k);for(int i=1;i<=n;i++) do{a[i]=getchar();}while(a[i]!='0'&&a[i]!='1');
	work();
}
int f2[K][2],w2[K];
pii p2[K][2];
void solve2(){
	read(n);read(k);for(int i=1;i<=n;i++) do{a[i]=getchar();}while(a[i]!='0'&&a[i]!='1');
	for(int i=0;i<=k;i++) f2[i][0]=f2[i][1]=inf;
	for(int i=0;i<=k;i++){
		if(i<n) w2[i]=i*(i+1)/2;
		else w2[i]=(2*i-n+2)*(n-1)/2;
		if(w2[i]>k) break;f2[w2[i]][i>=n]=i;p2[w2[i]][i>=n]={-i,-1};
	}
	for(int i=0;i<=k;i++) for(int j=1;i+w2[j]<=k;j++) for(int o=0;o<=1;o++){
		int oo=(o||j>=n),p=i+w2[j];
		if(f2[p][oo]>f2[i][o]+j+1){
			f2[p][oo]=f2[i][o]+j+1;
			p2[p][oo]={j,o};
		}
	}
	if(f2[k][1]==inf) printf("Impossible\n");
	else{
		int kk=k,oo=1,po;
		while(1){
			if(p2[kk][oo].se==-1){
				int x=-p2[kk][oo].fi;
				while(x--) putchar('0');
				break;
			}
			int x=p2[kk][oo].fi;
			while(x--) putchar('0');putchar('1');
			po=p2[kk][oo].se;kk-=w2[p2[kk][oo].fi];oo=po;
		}
		putchar('\n');
	}
}
int f3[K][K][2],w3[K];
void solve3(){
	read(n);read(k);for(int i=1;i<=n;i++) do{a[i]=getchar();}while(a[i]!='0'&&a[i]!='1');
	for(int i=0;i<=k;i++) for(int j=0;j<=k;j++) f3[i][j][0]=f3[i][j][1]=0;
	for(int i=n;i<=k;i++){
		w3[i]=(2*i-n+2)*(n-1)/2;
		if(i==8&&n==7) cerr<<w3[i]<<'\n';
		if(w3[i]>k) break;
	}
	f3[0][0][0]=-inf;int ff=inf;
	for(int i=0;i<=k&&ff==inf;i++) for(int j=0;j<=k&&ff==inf;j++) for(int o=0;o<=1&&ff==inf;o++) if(f3[i][j][o]){
		if(o==1&&j==k){ff=i;break;}
		if(i<k&&j+i<k){
			if(!f3[i+1][j+i+1][o]){
				f3[i+1][j+i+1][o]=inf;
			}
		} 
		for(int t=n;j+w3[t]+(n-1)*i<=k&&i+t<=k;t++) f3[i+t][j+w3[t]+(n-1)*i][1]=(o?t:-t);
	}
	if(ff==inf) printf("Impossible\n");
	else{
		int kk=k,oo=1;
		while(f3[ff][kk][oo]!=-inf){
			if(f3[ff][kk][oo]==inf){
				putchar('0');
				kk-=ff;ff--;
			}
			else{
				int p=f3[ff][kk][oo];
				if(p<0){p=-p;oo=0;}
				ff-=p;kk-=w3[p]+(n-1)*ff;
				while(p--) putchar('1');
			}
		}
		putchar('\n');
	}
}
void solve4(){
	
}
int main(){
//	int _=clock();
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T=1,c;
	read(c);read(T);
	while(T--){
		if(1<=c&&c<=3) solve1();
		if(4<=c&&c<=6) solve2();
		if(7<=c&&c<=9) solve3();
//		if(10<=c&&c<=12) solve4();
	}
//	cerr<<clock()-_<<'\n';
	return 0;
}
