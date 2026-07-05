#include<bits/stdc++.h>
#define int long long
#define f(i,j,k) for(int i=j;i<=k;++i)
#define F(i,j,k) for(int i=j;i>=k;--i)
inline int read(){
	int f=1,x=0; char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-') f*=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9') x=x*10+ch-'0',ch=getchar();
	return f*x;
}
inline void write(int x){
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar(x%10+'0');
}
int c,T,n,k,need,flag;
std::string str,Ans,tmp;
std::vector<int> ans;
inline int calc(int x){
	int res=0;
	if(x<=n-1) res=(x+1)*x/2;
	else res=(2*x-n+2)*(n-1)/2;
	return res;
}
inline void dfs(int x){
	if(flag) return ;
	if(x==need){
		int tot=0;
		f(l,0,need) f(r,l,need) if(Ans.substr(l,r-l+1)==str) tot=1;
		if(!tot) return ;
		int res=0;
		f(l,0,need) f(r,l,need) if(Ans.substr(l,r-l+1)<str) res++;
		if(res==k) flag=1,tmp=Ans;
		return ;
	}
	Ans[x+1]='0'; dfs(x+1);
	Ans[x+1]='1'; dfs(x+1);
}
inline void solve(){
	n=read(); k=read(); ans.clear(); str.clear();
	std::cin>>str;
	int flag0=1,flag1=1;
	f(i,1,n) flag0&=(str[i-1]=='0'),flag1&=(str[i-1]=='1');
//	if(flag0){
//		if((n-1)*n/2>k) return puts("Impossible"),void();
//		while(k){
//			int l=1,r=k,res=0; 
//			while(l<=r){
//				int mid=(l+r)>>1;
//				if(calc(mid)<=k) l=mid+1,res=mid;
//				else r=mid-1;
//			}
//			ans.push_back(res); k-=calc(res);
//		}
//		f(i,0,(int)ans.size()-2){
//			f(j,1,ans[i]) write(0);
//			write(1);
//		}
//		f(i,1,ans[ans.size()-1]) write(0);
//		putchar('\n'); return ;
//	}
//	else{
		int len=str.size();
		f(i,len,15){
			flag=0; need=i-1; Ans.clear(); Ans.resize(i);
			dfs(-1); if(flag) return std::cout<<tmp<<'\n',void();
		}
		puts("Impossible");
//	}
}
inline void work(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read(); T=read(); while(T--) solve();
}
signed main(){work();return 0;}