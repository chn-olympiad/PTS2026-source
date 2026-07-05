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
int n,k,p[5005];
string s;
bool flg=0;
void dfs(int x,int len){
	if(x>len){
		int cnt=0;
		bool hv=0;
		fo(i,1,len){
			bool f=0;
			fo(j,i,len){
				if(p[j]+48>s[min(j-i+1,n)])break;
				if(p[j]+48<s[min(j-i+1,n)])f=1;
//				cout<<"["<<p[j]<<s[min(j-i+1,n)]<<(p[j]<s[min(j-i+1,n)])<<f<<cnt<<' '<<i<<j<<"]";
				if(f)cnt++;
				if(!f&&j-i+1==n){
					hv=1;
					break;
				}
				if(!f)cnt++;
			}
		}
//		if(len<=3){
//			fo(j,1,len)cout<<p[j];
//			cout<<'\n'<<cnt<<' '<<hv<<'\n';
//		}
		if(cnt==k&&hv)flg=1;
		return;
	}
	if(!flg)p[x]=0,dfs(x+1,len);
	if(!flg)p[x]=1,dfs(x+1,len);
}
void solve(int _){
	cin>>n>>k>>s,s=' '+s,flg=0;
	fo(i,1,15){
		dfs(1,i);
		if(flg){
			fo(j,1,i)cout<<p[j];
			cout<<'\n';
			return;
		}
	}
	cout<<"Impossible\n";
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	int T=1;
	cin>>T>>T;
	fo(_,1,T)solve(_);
	return 0;
}
