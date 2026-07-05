#include<bits/stdc++.h>
#define pb push_back
using namespace std;
const int N=210;
const int K=3010;
const int inf=1e9+1e7;
int KSCD_,n,k,a[N],b[N],f[K][K],pre[K][K],w[K];
string s; vector <int> tv;
bool chk(int len,int S)
{
	for(int i=0;i<len;i++) b[i]=(S&1),S>>=1;
	bool hv=false; int c=0;
	for(int l=0;l+n-1<len;l++)
	{
		bool tf=true;
		for(int i=0;i<n;i++) tf&=(b[l+i]==a[i]);
		if(tf) {hv=true; break;}
	}
	if(!hv) return false;
	for(int l=0;l<len;l++) for(int r=l;r<len;r++)
	{
		int tf=2,tl=r-l+1;
		for(int i=0;i<min(tl,n);i++) if(a[i]!=b[l+i])
			{tf=(a[i]>b[l+i]); break;} 
		c+=(tf==1||(tf==2&&n>tl));
	}
	return c==k;
}
void print(int len,int S)
{
	for(int i=0;i<len;i++) cout<<(S&1),S>>=1;
	cout<<'\n';
}
struct nod{int d,k,c; bool o;};
int g[152][2010][52][2]; nod pst[152][2010][52][2];
bool pch[152][2010][52][2];
queue <nod> q;
void solv(int n,int m)
{
	int lim=150;
	for(int d=0;d<=lim;d++) for(int k=0;k<=m;k++) for(int c=0;c<=n;c++)
		for(int o=0;o<2;o++) g[d][k][c][o]=inf;
	while(q.size()) q.pop();	
	g[0][0][0][0]=0,q.push({0,0,0,0}); nod ed; bool rf=false;
	while(q.size())
	{
		nod te=q.front(); q.pop();
		int d=te.d,k=te.k,c=te.c; bool o=te.o;
		if(k==m&&o) {rf=true; ed=te; break;}
		int nd=d+c+1,nk=k+nd,nc=0,tg=g[d][k][c][o]; bool no=o;
		if(g[nd][nk][nc][no]==inf&&nd<=lim&&nk<=m)
		{
			g[nd][nk][nc][no]=tg+1,pst[nd][nk][nc][no]=te;
			pch[nd][nk][nc][no]=0;
			q.push((nod){nd,nk,nc,no});
		}
		nc=min(c+1,n-1),nd=d,nk=k+d+nc,no=(o||(c==n-1));
		if(g[nd][nk][nc][no]==inf&&nd<=lim&&nk<=m)
		{
			g[nd][nk][nc][no]=tg+1,pst[nd][nk][nc][no]=te;
			pch[nd][nk][nc][no]=1;
			q.push((nod){nd,nk,nc,no});
		}
	}
	if(!rf) {cout<<"Impossible\n"; return;}
	tv.clear(); int d=ed.d,k=ed.k,c=ed.c; bool o=ed.o;
	while(d||k||c||o)
	{
		nod te=pst[d][k][c][o]; tv.pb(pch[d][k][c][o]);
		d=te.d,k=te.k,c=te.c,o=te.o;
	}
	reverse(tv.begin(),tv.end());
	for(int x:tv) cout<<x;
	cout<<'\n';
}
void sol()
{
	cin>>n>>k>>s;
	for(int i=0;i<n;i++) a[i]=s[i]-'0';
	if(KSCD_<=3)
	{
		for(int i=n;i<=15;i++) for(int S=0;S<(1<<i);S++)
			if(chk(i,S)) {print(i,S); return;}
		cout<<"Impossible\n"; return;
	}
	if(KSCD_<=6)
	{
		if(n==1) {cout<<"Impossible\n"; return;}
		int lim=0;
		while(1)
		{
			w[lim+1]=0;
			for(int j=1;j<n&&j<=lim+1;j++) w[lim+1]+=(lim+1-j+1);
			if(w[lim+1]<=k) lim++;
			else break;
		}
		if(lim<n) {cout<<"Impossible\n"; return;}
		for(int i=0;i<=lim+1;i++) for(int j=0;j<=k;j++) f[i][j]=inf;
		f[lim+1][0]=0;
		for(int i=lim;i;i--)
		{
			for(int j=0;j<=k;j++) f[i][j]=f[i+1][j],pre[i][j]=1;
			for(int j=w[i];j<=k;j++) if(f[i][j-w[i]]+i+1<f[i][j])
				f[i][j]=f[i][j-w[i]]+i+1,pre[i][j]=0;
			if(i==n) for(int j=0;j<n;j++) f[i][j]=inf,pre[i][j]=1;
		}
		if(f[1][k]==inf) {cout<<"Impossible\n"; return;}
		int i=1,j=k; tv.clear();
		while(j)
		{
			if(pre[i][j]) i++;
			else tv.pb(i),j-=w[i];
		}
		int ts=tv.size();
		for(int i=ts-1;i>=0;i--)
		{
			for(int j=0;j<tv[i];j++) cout<<0;
			if(i) cout<<1;
		}
		cout<<'\n'; return;
	}
	solv(n,k);
}
int main()
{
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout); 
	int TT; cin>>KSCD_>>TT;
	while(TT--) sol();
	return 0;
}
