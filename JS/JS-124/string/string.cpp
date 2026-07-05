#include <bits/stdc++.h>
#define ll long long
#define F(i,l,r) for(ll i=l;i<=r;i++)
#define M(a,x) memset(a,x,sizeof a)
using namespace std;int N=155,K=2005,B=173;//82,232
string s;
ll n,k,fa[205],cnt[205],ch[205][2];
int f[107528153],g[107528153];//[K][B][N][2]
int get(int c,int j,int p,int o){
	if(c>k||j>=B||p>n)return 0;
	return ((c*B+j)*N+p)*2+o;
}
void kmp(){
	ll p=0;cnt[1]=1;
	F(i,2,n){
		while(p&&s[i]!=s[p+1])p=fa[p];
		if(s[i]==s[p+1])p++,fa[i]=p;
		cnt[i]=cnt[fa[i]]+1;//
	}
//	F(i,1,n)cerr<<fa[i];cerr<<"\n";
//	F(i,1,n)cerr<<cnt[i];cerr<<"\n";
//	cnt[0]=1;
	F(p,0,n){
		ch[p][0]=(s[p+1]=='0'?p+1:ch[fa[p]][0]);
		ch[p][1]=(s[p+1]=='1'?p+1:ch[fa[p]][1]);
	}
//	F(i,0,n)printf("%d %d\n",ch[i][0],ch[i][1]);
}
void sov(){
	M(f,0x3f);M(g,0);M(fa,0);M(cnt,0);M(ch,0);
	cin>>n>>k>>s;s=" "+s+" ";
	if(k>2000)N=205,K=3005,B=82;else N=155,K=2005,B=173;
	kmp();
	vector<int> q;q.push_back(0);f[0]=0;////
	F(num,0,q.size()-1){
		ll pos=q[num],w=f[pos],nxt,v;
		ll o=(pos&1),p=pos/2%N,j=pos/2/N%B,i=pos/2/N/B;
		if(i>k||j>=B||p>n)continue;
		//xian zai you i ge; xia yi wei shi 0/1 dou zen jia j; now pi pei k wei
		//qian zhui ye suan <
		//0
		v=ch[p][0];
		int d=cnt[ch[p][1]];
//		if(i==442&&j==10&&p==n&&o)printf("A %d %d %d %d %d\n",
//			i+j+cnt[v]+d,j+d,v,cnt[v],d);
		nxt=get(i+j+cnt[v]-(v==n)+d,j+d,v,o|(v==n));//-(v==n): t<s
		if(f[nxt]>w+1)f[nxt]=w+1,g[nxt]=pos*2,q.push_back(nxt);
		//1
		v=ch[p][1];
		nxt=get(i+j+cnt[v]-(v==n),j,v,o|(v==n));
		if(f[nxt]>w+1)f[nxt]=w+1,g[nxt]=pos*2+1,q.push_back(nxt);
	}
	ll now=0,mi=1e18;
	F(j,0,80)F(p,0,n){
		int pos=get(k,j,p,1);
		if(f[pos]<mi)now=pos,mi=f[pos];
	}/*
cout<<"\t\t"<<mi<<"\n";
F(i,0,k)F(j,0,B-1){
	bool ok=0;
	F(p,0,n)if(f[get(i,j,p,0)]<100||f[get(i,j,p,1)]<100)ok=1;
	if(!ok)continue;
	printf("%d %d\t",i,j);
//	F(p,0,n){ll x=f[get(i,j,p,0)];if(x<100)printf("%d ",x);else printf("- ");}printf("\t");
	F(p,0,n){ll x=f[get(i,j,p,1)];if(x<100)printf("%d ",x);else printf("- ");}printf(" e\n");
}*/
	if(mi>1e9)printf("Impossible\n");
	else{
		vector<int> ans;
		F(i,1,mi)ans.push_back(g[now]&1),now=g[now]>>1;//>>1
		while(ans.size())printf("%c",ans.back()?'1':'0'),ans.pop_back();
		printf("\n");
	}
}
int main(){
	freopen("string.in","r",stdin);freopen("string.out","w",stdout);
	ll c,t;cin>>c>>t;F(i,1,t)sov();return 0;
}
