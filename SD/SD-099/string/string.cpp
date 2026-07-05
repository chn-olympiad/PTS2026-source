#include<bits/stdc++.h>
using namespace std;
#define int long long
const int cL=(1<<15)+10;
int cLen=1<<15;
char obuf[cL],buf[cL],*O=obuf,*p1=buf,*p2=buf;
#define gc getchar()
#define pc(x) putchar(x)
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,cL,stdin),p1==p2)?EOF:*p1++)
#define flush() (fwrite(obuf,1,O-obuf,stdout),O=obuf)
#define putchar(x) (O-obuf==cLen&&(flush(),0)?:*O++=x)
#define rd read()
int read(int u=0,char c=getchar(),bool f=false){
	for(;!isdigit(c);c=getchar()) f|=c=='-';
	for(;isdigit(c);c=getchar()) u=(u<<1)+(u<<3)+(c^'0');
	return f?-u:u;
}void wt(int x){
	if(x<0) pc('-'),x=-x;
	if(x>9) wt(x/10);
	pc((x%10)^'0');
}void wt(int x,char c){wt(x),putchar(c);}
void read(string &s,char c=getchar()){
	for(;!isdigit(c);c=getchar());s.clear();
	for(;isdigit(c);c=getchar()) s+=c;
}int n,k;string ss;
void wt(string s){for(char c:s) pc(c);}
void solve1(){
	n=rd,k=rd;read(ss);
	for(int s=n;s<=15;s++){
		for(int i=0;i<(1<<s);i++){
			bool flag=0;int cnt=0;
			for(int l=1;l<=s;l++){
				int chk=2;
				for(int r=l;r<=s;r++){
					if(chk==2){
						int num=(i>>(r-1)&1);
						if(num<ss[r-l]-'0') chk=1;
						if(num>ss[r-l]-'0') chk=0;
					}
					if(chk!=2) cnt+=chk;
					else if(r-l+1==n) flag=1;
					else if(r-l+1<n) cnt++; 
				}
			}if(cnt==k&&flag){
				for(int j=1;j<=s;j++) pc((i>>(j-1)&1)^'0');
				pc('\n');return ;
			}
		}	
	}wt("Impossible\n");
}
void solve2(){
	n=rd,k=rd;read(ss);
	for(int i=n;i<=5000;i++) if((2*i-n+2)*(n-1)/2==k){
		while(i--) pc('0');
		return pc('\n'),void();
	}wt("Impossible\n");	
}
main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c=rd,T=rd;
	if(1<=c&&c<=3) while(T--) solve1();
	else if(4<=c&&c<=6) while(T--) solve2();
	else;
	return flush(),0;
}/*
1 5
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

10
Impossible
0101
011100
001100


*/
