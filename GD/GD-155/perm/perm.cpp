#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define pii pair<int,int>
#define fir first
#define sec second
using namespace std;
namespace FastIO{
	template<class T>
	T read(T&x){
		x=0;bool f=false;char ch=getchar();
		while(!isdigit(ch)) f|=!(ch^'-'),ch=getchar();
		while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch&0xF),ch=getchar();
		if(f) x=-x;return ch;
	}template<class T>
	void write(T x,char ch=' '){
		if(x<0) putchar('-'),x=-x;
		char c[42];int cnt=0;
		while(x>9) c[++cnt]=x%10+'0',x/=10;c[++cnt]=x+'0';
		while(cnt) putchar(c[--cnt]);putchar(ch);
	}
}
using namespace FastIO;
const int N=3e4+10;
int nxt[N],lim;
inline void cover(int x){if(x<lim-1) nxt[x]=nxt[x+1];}
int R(int x){return x==nxt[x]?x:nxt[x]=R(nxt[x]);}
void init(int c,int t){return;}
pii serach1(int L,int l,int r,int nd){
	int res=-1,val=-1;
	while(l<=r){
		int mid=(l+r)>>1,tmp=query(L,mid);
		if(tmp>nd) res=mid,val=tmp,r=mid-1;
		else l=mid+1;
	}
	return {res,val};
}
pii serach2(int R,int l,int r,int nd){
	int res=-1,val=-1;
	while(l<=r){
		int mid=(l+r)>>1,tmp=query(mid,R);
		if(tmp>nd) res=mid,val=tmp,l=mid+1;
		else r=mid-1;
	}
	return {res,val};
}
void clear(int n){for(int i=0;i<n;i++) nxt[i]=i;}
vector<int>perm(int n){
	clear(n),lim=n;
	vector<int>ans(n);
	pii st=serach1(0,0,n-1,0);
	int pos0=st.fir,pre=st.sec,cur=1;
	ans[pos0]=0,cover(pos0);
	int l=pos0,r=pos0;
	while(l>0||r<n-1){
		pii tmp;
		if(pre==cur) tmp=serach1(l,r+1,n-1,cur);
		else tmp=serach2(r,0,l-1,cur);
		ans[tmp.fir]=cur,cover(tmp.fir);
		int now=cur+1;cur=tmp.sec;
		l=min(l,tmp.fir),r=max(r,tmp.fir);
		pre=query(0,r);
		for(int i=R(l);now<cur&&i<=r;i=R(i),now++) ans[i]=now,cover(i);
	}
	return ans;
}
