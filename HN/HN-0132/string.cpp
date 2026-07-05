#include<bits/stdc++.h>
#define qwe(i,l,r) for(int i=(l);i<=(r);++i)
#define ewq(i,l,r) for(int i=(l);i>=(r);--i)
#define fir first
#define sec second
#define mkp make_pair
#define int long long
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){
		f=ch=='-'?-f:f;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=(x<<3)+(x<<1)+(ch^48);
		ch=getchar();
	}
	return f*x;
}
int Max(int a,int b){
	return a>b?a:b;
}
int Min(int a,int b){
	return a<b?a:b;
}
const int N=5005;
int n,k,c;
char s[N];
namespace solve1{
	int a[N];
	pair<int,int> b[N],op;
	void main(){
		memset(a,0,sizeof a);
		op.fir=0;
		qwe(i,0,n-1){
			op.fir<<=1;
			op.fir+=s[i]-'0';
		}op.sec=n;
		qwe(len,n,15){
			qwe(j,0,(1<<len)-1){
				int top=0;
				qwe(i,1,len)a[i]=(j>>(i-1))&1;
				qwe(i,1,len){
					int x=0;
					qwe(j,i,len){
						x<<=1;
						x+=a[j];
						b[++top]=mkp(x<<(len-(j-i+1)),j-i+1);
					}
				}
				sort(b+1,b+top+1);
				if(top>k&&b[k+1]==op&&b[k]!=op){
					qwe(i,1,len)cout<<a[i];
					cout<<'\n';
					return;
				}
			}
			op.fir<<=1;
		}
		cout<<"Impossible\n";
	}
}
namespace solve2{
	int f[N],p[N],c[N];
	int calc(int x){
		if(x<n)return (1+x)*x/2;
		return (x+x-n+2)*(n-1)/2;
	}
	void main(){
		if(calc(n)>k){
			cout<<"Impossible\n";
			return;
		}
		qwe(i,0,k)f[i]=1e9,p[i]=0;
		qwe(i,n,k){
			int x=calc(i);
			if(x>k)break;
			f[x]=i;
			c[x]=i;
		}
		qwe(i,1,k){
			qwe(j,1,k){
				int x=i+calc(j);
				if(x>k)break;
				if(f[i]+j+1<f[x]){
					//~ if(x==i)puts("here");
					p[x]=i;
					c[x]=j;
					//~ if(x==k)printf("WA:%lld %lld\n",i+j+1,i);
					f[x]=i+j+1;
				}
			}
		}
		int x=k;
		while(x){
			while(c[x]--)printf("0");
			x=p[x];
			if(x==0)break;
			if(x==p[x]){
				//~ cout<<"wor"<<x<<'\n';
				//~ break;
			}
			printf("1");
		}
		puts("");
		//~ cout<<f[k]<<' '<<p[k]<<'\n';
	}
}
void solve(){
	n=read();k=read();
	cin>>s;
	if(c<=3){
		solve1::main();
		return;
	}
	if(c<=6){
		solve2::main();
		return;
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read();
	int T=read();
	while(T--)solve();
	//~ cerr<<1.0*clock()/CLOCKS_PER_SEC;
}
