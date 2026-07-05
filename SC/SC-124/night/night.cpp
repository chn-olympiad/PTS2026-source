#include<bits/stdc++.h>
#define fir first
#define sec second
#define int long long
#define pii pair<int,int>
#define fep(i,s,e) for(int i=s;i<e;i++)
#define pef(i,s,e) for(int i=s;i>e;i--)
#define rep(i,s,e) for(int i=s;i<=e;i++)
#define per(i,s,e) for(int i=s;i>=e;i--)
namespace FastIO{
	template<typename T>inline void read(T &x){
		x=0;int f=1;char c=getchar();
		for(;!isdigit(c);c=getchar())if(c=='-')f=-1;
		for(;isdigit(c);c=getchar())x=(x<<1)+(x<<3)+(c^48);x*=f;
	}
	template<typename T,typename ...Args>
	inline void read(T &x,Args&...args){
		read(x);read(args...);
	}
	template<typename T>void print(T x){
		if(x<0)putchar('-'),x=-x;
		if(x>9)print(x/10);
		putchar((x%10)^48);
	}
}
using namespace std;
using namespace FastIO;
const int N=255;
int c,T,n,m,a[N],b[N];
deque<int>q,Q;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read(c,T);
	while(T--){
		read(n,m);
		q.clear();
		rep(i,1,n)read(a[i]),q.push_back(a[i]);
		rep(i,1,m)read(b[i]);
		if(n==m){
			int res=0;
			rep(i,1,n){
				if(a[i]!=b[i]){
					puts("No");
					res=1;break;
				}
			}
			if(res==0){
				puts("Yes\n");
			}
			continue;
		}
		if(m==1){
			fep(i,1,n){
				int a=q.front();q.pop_front();
				int b=q.front();q.pop_front();
				q.push_back(a^b);
			}
			if(q.front()==b[1]){
				puts("Yes");
				fep(i,1,n){
					print(1);
					putchar(' ');
				}
				putchar('\n');
			}
			else{
				puts("No");
			}
			continue;
		}
		int len=n-m,res=0;
		vector<int>ans;
		ans.clear();
		fep(i,0,(1<<len)){
			int st=i;
			ans.clear();
			fep(j,0,len){
				Q=q;
				if((1<<j)&st){
					ans.emplace_back(1);
					int a=Q.front();Q.pop_front();
					int b=Q.front();Q.pop_front();
					Q.push_back(a^b);
				}
				else{
					ans.emplace_back(2);
					int a=Q.back();Q.pop_back();
					int b=Q.back();Q.pop_back();
					Q.push_front(a^b);
				}
			}
			int flg=1;
			rep(j,1,m){
				int val=Q[i];
//				cout<<val<<" ";
				if(val!=b[i]){
					flg=0;
					break;
				}
			}
//			puts("");
			if(flg){
				puts("Yes");
				fep(j,0,ans.size()){
					print(ans[i]);
					putchar(' ');
				}
				putchar('\n');
				res=1;
				break;
			}
		}
		if(res==0){
			puts("No");
		}
	}
}