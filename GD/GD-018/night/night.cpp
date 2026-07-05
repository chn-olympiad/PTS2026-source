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
int xxx=file(night);
//int xxx=fin(night1);
int cid=read(),T=read(),n,m;
int a[255],b[255];
signed main(){
	if(cid<=2){
		while(T--){
			n=read(),m=read();
			deque<int>A,B,C;
			for(int i=1;i<=n;i++)A.push_back(read());
			for(int i=1;i<=m;i++)B.push_back(read());
			int ans=-1;
			for(int S=0;S<1<<n-m;S++){
				C=A;
				for(int i=0;i<n-m;i++){
					if(S>>i&1){
						int x=C.front();C.pop_front();int y=C.front();C.pop_front();
						C.push_back(x^y);
					}
					else{
						int x=C.back();C.pop_back();int y=C.back();C.pop_back();
						C.push_front(x^y);
					}
				}
				if(C==B){
					ans=S;break;
				}
			}
			if(~ans){
				puts("Yes");
				for(int i=0;i<n-m;i++)putchar(50-(ans>>i&1)),putchar(32);putchar(10);
			}
			else puts("No");
		}
		return 0;
	}
	if(cid<=5){
		while(T--){
			n=read(),m=read();
			if(m==1){
				int XOR=0;
				for(int i=1;i<=n;i++)XOR^=read();
				if(XOR==read()){
					puts("Yes");
					for(int i=0;i<n-m;i++)putchar(1),putchar(32);putchar(10);
				}
				else puts("No");
			}
			else{
				for(int i=1;i<=n;i++)a[i]=read(),b[i]=a[i]^b[i-1];
				int X=read(),Y=read();
				if(b[n]!=(X^Y))puts("No");
				else{
					int L=-1,R=-1;
					for(int l=1;l<=n;l++){
						for(int r=l;r<=n;r++){
							if((b[l-1]^b[r])==X&&(r-l+1)%3!=0&&((n-r)+2*(l-1)%3)==(r-l+1)%3)L=l,R=r;
							if((b[l-1]^b[r])==Y&&(r-l+1)%3!=0&&((n-r)+2*(l-1)%3)!=(r-l+1)%3)L=l,R=r;
						}
					}
					if(!~L)puts("No");
					else{
						puts("Yes");
						string ans="";
						if(b[L-1]^b[R]==X){
							if((R-L+1)%3==1){
								for(int i=1;i<=L-1>>1;i++)ans+="1 ";
								int res=n-R+(L-1>>1);
								if(L-1&1)ans+="2 1 ",res--;
								while(res>2)ans+="2 2 1 ",res-=3;//res=1
								res=R-L+1;
								while(res>2)ans+="1 1 2 ",res-=3;
							}
							else{
								for(int i=1;i<=n-R>>1;i++)ans+="2 ";
								int res=L-1+(n-R>>1);
								if(n-R&1)ans+="1 2 ",res--;
								while(res>2)ans+="1 1 2 ",res-=3;
								res=R-L+1;
								while(res>2)ans+="2 2 1 ",res-=3;
							}
						}
						else{
							if((R-L+1)%3==2){
								for(int i=1;i<=L-1>>1;i++)ans+="1 ";
								int res=n-R+(L-1>>1);
								if(L-1&1)ans+="2 1 ",res--;
								while(res>2)ans+="2 2 1 ",res-=3;//res=2
								res=R-L+1;
								while(res>2)ans+="1 1 2 ",res-=3;
								ans+="2 2 ";
							}
							else{
								for(int i=1;i<=n-R>>1;i++)ans+="2 ";
								int res=L-1+(n-R>>1);
								if(n-R&1)ans+="1 2 ",res--;
								while(res>2)ans+="1 1 2 ",res-=3;
								res=R-L+1;
								while(res>2)ans+="2 2 1 ",res-=3;
								ans+="2 ";
							}
						}
						puts(ans.data());
					}
				}
			}
		}
		return 0;
	}
}
