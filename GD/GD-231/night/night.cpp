#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define fd(i,r,l) for(int i=r;i>=l;i--)
#define pii pair<int,int>
#define fi first
#define se second
#define pb push_back
using namespace std;
template<typename T>inline void cmax(T&x,T y){x=(x>y?x:y);}
template<typename T>inline void cmin(T&x,T y){x=(x<y?x:y);}
inline void read(int&x){
	x=0;
	int b=1;
	char c=getchar();
	while(c<48||c>57)b=(c=='-'?-b:b),c=getchar();
	while(c>=48&&c<=57)x=x*10+(c^48),c=getchar();
	x*=b;
}
void write(int x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)write(x/10);
	putchar((x%10)^48);
}
void solve(int _){

}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
//	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	int T=1;
	cin>>T;
	fo(_,1,T)solve(_);
	return 0;
}
