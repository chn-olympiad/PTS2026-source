#include<bits/stdc++.h>
using namespace std;
#define fin(x) (freopen(#x".in","r",stdin),0)
#define fout(x) (freopen(#x".out","w",stdout),0)
#define file(x) (fin(x),fout(x))
#define ll long long
//#define int ll
inline ll read(){
	ll x=0;char c=getchar();
	while(c<48)c=getchar();
	while(c>47)x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return x;
}
inline void write(ll x){
	if(x>9)write(x/10);
	putchar(x%10|48);
}
inline char gtch(){
	char c=getchar();
	while(c<33)c=getchar();
	return c;
}
inline string sget(){
	string s="";char c=gtch();
	while(c>32)s+=c,c=getchar();
	return s;
}
int xxx=file(string);
//int xxx=fin(string1);
int cid=read(),T=read(),n,k;
string s;
struct S0{
	int lst,k,pos,len;
	bool T;
	bool operator<(S0 b)const{return k^b.k?k>b.k:len^b.len?len>b.len:pos^b.pos?pos<b.pos:lst^b.lst?lst<b.lst:!T&&b.T;}
	bool operator>(S0 b)const{return k^b.k?k<b.k:len^b.len?len<b.len:pos^b.pos?pos>b.pos:lst^b.lst?lst>b.lst:!T&&b.T;}
};
int dis[2005],pre[2005];
signed main(){
	if(cid<=3){
		while(T--){
			n=read(),k=read();
			s=sget();
			for(int Len=n;Len<=15;Len++){
				string can="",end="";int find=0,space=0;
				for(int i=0;i<Len;i++)can+="0",end+="0";
				do{
					int ok=0;
					for(int l=0;l+n<=Len;l++)if(can.substr(l,n)==s)ok=1;
					if(ok){
						int cnt=0;
						for(int l=0;l<Len;l++){
							for(int r=l;r<Len;r++){
								cnt+=can.substr(l,r-l+1)<s;
							}
						}
						if(cnt==k){find=1;puts(can.data());break;}
						if(cnt<k)space=1;
					}
					for(char&c:can)if((c^=1)&1)break;
				}while(can!=end);
				if(find)break;
				if(Len==15||!space){
					puts("Impossible");break;
				}
			}
		}
		return 0;
	}
	if(cid<=6){
		while(T--){
			n=read(),k=read();
			s=sget();
			if(n*(n+1)/2-1>k||n==1){
				puts("Impossible");
				continue;
			}
			int N=n-1,K=k-n*(n+1)/2+1;
			for(int i=1;i<=K;i++){
				dis[i]=114514;
				for(int j=1,s=1;j<N&&s<=i;s+=++j){
					if(dis[i-s]+j+1<=dis[i]){
						dis[i]=dis[i-s]+j+1;
						pre[i]=j;
					}
				}
			}
			int b=K%N;
			for(int q=K%N;q<=K;q+=N){
				if(dis[b]-b/N>dis[q]-q/N){
					b=q;
				}
			}
			for(int i=1;i<=(K-b)/N;i++)s+="0";
			while(b){
				s+="1";
				for(int i=1;i<=pre[b];i++)s+="0";
				b-=pre[b]*(pre[b]+1)>>1;
			}
//			puts("YES");
			puts(s.data());
		}
		return 0;
	}
}
