#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

char *p1,*p2,buf[1<<20],obuf[1<<20],*p3=obuf;
#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?EOF:*p1++)
#define pc(x) (p3==obuf+(1<<20)&&fwrite(p3=obuf,1,1<<20,stdout),*p3++=(x))

int read(){
	int x=0;
	char c=gc();
	bool f=1;
	while(c<48){
		if(c=='-')f=0;
		c=gc();
	}
	while(47<c)x=(x<<3)+(x<<1)+(c&15),c=gc();
	return f?x:-x;
}
unsigned int uread(){
	unsigned int x=0;
	char c=gc();
	while(c<48)c=gc();
	while(47<c)x=(x<<3)+(x<<1)+(c&15),c=gc();
	return x;
}
void write(ll x){
	if(x<0){
		pc('-');
		x=-x;
	}
	static char stk[30];
	int top=0;
	do stk[top++]=x%10|48;while(x/=10);
	while(top)pc(stk[--top]);
}
void readstr(char *s){
	char c=gc();
	while(c!='0'&&c!='1')c=gc();
	int n=0;
	while(c=='0'||c=='1')s[n++]=c,c=gc();
	s[n]=0;
}

const int N=105;
int c,T,n,k,m;
char s[N];
char ans[1000005];
int pi_[N],go[N][2],add0[N],lesss[N];
struct node{
	int fa;
	unsigned short p,L,tot;
	unsigned char ok,ch;
};
struct mask{
	ull a[7];
	mask(){memset(a,0,sizeof a);}
};
inline unsigned int pack2(int tot,int L){
	return (tot<<12)|L;
}
unordered_map<unsigned int,mask> mp;
vector<node> nd;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read();
	T=read();
	while(T--){
		n=read();
		k=read();
		readstr(s);
		m=n+1;
		memset(pi_,0,sizeof pi_);
		for(int i=1;i<n;++i){
			int j=pi_[i-1];
			while(j&&s[i]!=s[j])j=pi_[j-1];
			if(s[i]==s[j])++j;
			pi_[i]=j;
		}
		for(int p=0;p<=n;++p){
			for(int b=0;b<2;++b){
				int j=(p==n?pi_[n-1]:p);
				char ch=b|48;
				while(j&&s[j]!=ch)j=pi_[j-1];
				if(s[j]==ch)++j;
				go[p][b]=j;
			}
		}
		for(int p=0;p<=n;++p){
			add0[p]=lesss[p]=0;
			for(int x=p;x;x=pi_[x-1])if(x<n)++lesss[p];
			int x=p;
			while(1){
				if(x<n&&s[x]=='1')++add0[p];
				if(!x)break;
				x=pi_[x-1];
			}
		}
		nd.resize(0);
		nd.reserve(1<<20);
		mp.clear();
		mp.reserve(1<<18);
		mp.max_load_factor(0.7f);
		nd.push_back((node){-1,0,0,0,0,0});
		mp[pack2(0,0)].a[0]|=1ULL;
		int tar=-1;
		for(int head=0;head<(int)nd.size();++head){
			node u=nd[head];
			if(u.tot==k&&u.ok){
				tar=head;
				break;
			}
			for(int b=0;b<2;++b){
				int L2=u.L+(b?0:add0[u.p]),p2=go[u.p][b],t2=u.tot+L2+lesss[p2];
				if(t2>k)continue;
				int ok2=u.ok||(p2==n);
				int id=p2+ok2*m;
				int blk=id>>6,bit=id&63;
				mask &o=mp[pack2(t2,L2)];
				if((o.a[blk]>>bit)&1ULL)continue;
				o.a[blk]|=1ULL<<bit;
				nd.push_back((node){head,(unsigned short)p2,(unsigned short)L2,(unsigned short)t2,(unsigned char)ok2,(unsigned char)b});
			}
		}
		if(tar==-1){
			puts("Impossible");
			continue;
		}
		int tot=0;
		while(tar){
			ans[tot++]=nd[tar].ch|48;
			tar=nd[tar].fa;
		}
		while(tot)pc(ans[--tot]);
		pc('\n');
	}
	fwrite(obuf,1,p3-obuf,stdout);
	return 0;
}
