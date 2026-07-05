#include<bits/stdc++.h>
#define int long long
#define wl while
#define fi first
#define se second
#define pr put
#define rep(i,l,r,x) for(int i=l;i<=r;i+=x)
using namespace std;
inline int read(){
	int sum=0,k=1;char c=getchar();
	wl(c>'9'||c<'0'){if(c=='-')k=-1;c=getchar();}
	wl(c>='0'&&c<='9'){sum=sum*10+c-48;c=getchar();}
	return sum*k;
}inline void wr(int x){printf("%lld",x);}




namespace bbt{
	int n,k;string s;
	inline bool check(string t){

		bool ok=0;
		for(int i=0;i<(int)t.size();i++){
			int len=0;
//			cout<<s.size()<<" "<<i<<" "<<t.size()<<'\n';
			wl(len<s.size()&&i+len<t.size()&&(s[len]==t[i+len])) len++;
//			cout<<"len:"<<len<<'\n';
//			cout<<len<<'\n';
			if(len==s.size()){
				ok=1;break;
			}
		}
		
		int cnt=0;
		if(!ok) return 0;
//		cout<<"t:"<<'\n';
//		cout<<t<<'\n';
		rep(i,0,(int)t.size()-1,1){
			string qwq="";
			rep(j,i,(int)t.size()-1,1){
				qwq+=t[j];
				if(qwq<s) cnt++;
			}
		}
		if(cnt==k) return 1;
		else return 0;
	}
	inline void work(){
		n=read(),k=read();cin>>s;
		rep(i,0,(1<<15)-1,1){
			bitset<18>a=i;
			string qwq="";
			for(int j=14;j>=0;j--){
				if(a[j]) qwq+="1";
				else if(qwq.size()) qwq+="0";
			}
			if(!qwq.size()) qwq+="0";
			if(check(qwq)) return cout<<qwq<<'\n',void();
		}
		cout<<"Impossible"<<'\n';
		
	}
	inline void test(int x){int p=x;wl(p--)work();}
}
namespace tbb{
	int n,k;string s;
	
	inline void work(){
		n=read(),k=read();cin>>s;
		k-=(n*(n+1)/2-1);
		if(k<0||n==1) return cout<<"Impossible"<<'\n',void();
		if(k==0) return cout<<s<<'\n',void();
		string us=s;int uk=k;
		wl(k>=n-1){
			k-=n-1;
			s+='0';
		}		
//		cout<<"k:"<<k<<'\n';
		if(k!=0) s+='1';
		for(int i=n-1;i>=1;i--){
			if(k>=((i+1)*i)/2){
				k-=((i*(i+1))/2);
				rep(j,1,i,1) s+='0';
				if(k!=0) s+='1';
			}
		}
		if(k==0) return cout<<s<<'\n',void();
		wl(uk>=n*2-2){
			uk-=n-1;
			us+='0';
		}
		if(uk!=0) us+='1';
//		cout<<uk<<'\n';
		for(int i=n-1;i>=1;i--){
			if(uk>=((i+1)*i)/2){
				uk-=((i*(i+1))/2);
				rep(j,1,i,1) us+='0';
				if(uk!=0) us+='1';
			}
		}
		if(uk==0) return cout<<us<<'\n',void();
		cout<<"Impossible"<<'\n';
	}
	inline void test(int x){int p=x;wl(p--)work();}
}
int c,T;
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read(),T=read();
	if(c<=3){
		using namespace bbt;
		bbt::test(T);
		return 0;
	}
	if(c<=6){
		using namespace tbb;
		tbb::test(T);
	}
	return 0;
}
/*
孩子们，我没救了，哈哈哈
来搞一下t2的暴力
不喜欢串串







关注塔菲喵
关注塔菲谢谢喵
关注塔菲喵
关注塔菲谢谢喵


*/
/*
0 5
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

*/
/*
4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000

*/