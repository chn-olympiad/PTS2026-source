#include <bits/stdc++.h>
#define fi first
#define se second
#define mk make_pair
#define pr pair<int,int>
#define ls(rt) s[rt].ls
#define rs(rt) s[rt].rs
#define lb(x) ((x)&-(x))
#define pct(x) __builtin_popcountll(x)
#define wei(x) (63-__builtin_clz(x))
#define For(i,l,r) for(int i=(l);i<=(r);i++)
#define Rep(i,r,l) for(int i=(r);i>=(l);i--)
using namespace std;
const int N=203,Q=3e7+3,P=3e7,M=5e6+3;
string str;
int n,m,T,cid,a[N],pre[Q],ty[Q],h,t,anpos,b[M],cl,L;
struct nd{
	int x,y,k,fg;
}q[Q];
bitset<2001>f[52][2001][2];
bool check(int len){
	int flag=0,cnt=0,i,j;
	For(pos,0,len-1){
		i=0,j=pos;
		while(i<n&&j<len&&a[i]==b[j]) ++i,++j;
		if(i==n) flag=1,cnt+=n-1;
		else if(j==len||(a[i]&&!b[j])) cnt+=len-pos;
		else cnt+=i;
//		cout<<pos<<" "<<i<<" "<<cnt<<"\n";
	}
//	cout<<flag<<" "<<cnt<<"\n";
	return flag&&cnt==m;
}
bool ins(int x,int y,int w,int fg,int pe,int op){
	if(w>m||f[x][y][fg][w]) return 0;
	f[x][y][fg][w]=1;
	if(x==n) fg=1;
	q[++t]=nd{x,y,w,fg};
	if(t>P){
//		cout<<"666\n";
		return 1;
	}
	pre[t]=pe,ty[t]=op;
	if(w==m&&fg) return anpos=t,1;
	return 0;
}void pt(int x){
	if(!x) return;
	pt(pre[x]);
	b[L++]=ty[x];
//	cout<<ty[x];
}void solvedp0(){
//	cout<<"77\n";
	int x,k,fg;
	while(h<=t){
		x=q[h].x,k=q[h].k,fg=q[h].fg;
		if(ins(min(x+1,n),0,k+min(n-1,x+1),fg,h,0)) break;
		if(ins(0,0,k,fg,h,1)) break;
		++h;
	}
}void solvedp1(){
//	cout<<66<<endl;
	int x,y,k,fg;
	while(h<=t){
		x=q[h].x,y=q[h].y,k=q[h].k,fg=q[h].fg;
		if(x<n){
//			cout<<
			if(ins(0,y+x+1,k+x+y+1,fg,h,0)) break;
			if(ins(x+1,y,k+min(x+1,n-1)+y,fg,h,1)) break;
		}if(x==n){
			if(ins(0,y+n,k+y+n,fg,h,0)) break;
			if(ins(n,y,k+y+n-1,fg,h,1)) break;
		}++h;
	}
}void solvedp01(int pos){
	int x,y,k,fg;
	while(h<=t){
		x=q[h].x,y=q[h].y,k=q[h].k;
		if(x<pos){
			if(ins(x+1,y,k+x+y+1,fg,h,0)) break;
			if(ins(0,y,k+y,fg,h,1)) break;
		}if(x==pos){
			if(ins(pos,y+1,k+pos+y+1,fg,h,0)) break;
			if(ins(x+1,y,k+y+1,fg,h,1)) break;
		}if(pos<x&&x<n){
			if(ins(1,y+1,k+y+1+1,fg,h,0)) break;
			if(ins(x+1,y,k+y+1,fg,h,1)) break;
		}if(x==n){
			if(ins(1,y,k+y+1,fg,h,0)) break;
			if(ins(0,y,k+y,fg,h,1)) break;
		}++h;
	}
}void solvedp(){
	anpos=cl=L=0;
	int pos=n;
	For(i,1,n)
		if(a[i-1]){
			pos=i-1;
			break;
		}
	h=0,t=0;
	q[0]=nd{0,0,0,0};
	f[0][0][0][0]=1;
	if(pos==n) solvedp0();
	if(pos==0) solvedp1();
	if(pos&&pos<n) solvedp01(pos);
	pt(anpos);
//	cout<<anpos<<" "<<L<<" ";
	if(!L||!check(L)) cout<<"Impossible\n";
	else{
		For(i,0,L-1) cout<<b[i];
		cout<<'\n';
	}
	For(i,0,n)
	For(j,0,2000)
		f[i][j][0].reset(),f[i][j][1].reset();
}
void solvebl(){
	For(i,n,15)
	For(sta,0,(1<<i)-1){
			For(j,0,i-1) b[j]=((sta>>j)&1);
			if(check(i)){
				For(j,0,i-1) cout<<b[j];
				cout<<'\n';
				return;
			}
		}
	cout<<"Impossible\n";
}
void MAIN_solve(){
	cin>>n>>m>>str;
	For(i,0,n-1) a[i]=str[i]-'0';
	if(1<=cid&&cid<=3) solvebl();
	if(4<=cid&&cid<=12) solvedp();
} 
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
T=1;
	cin>>cid>>T;
	while(T--) MAIN_solve();
	return 0;
}
/*
4 5
31 717
0000011111111111111111111111111
48 1991
000000000000000000000111111111111111111111111111
3 1993
011
36 1998
000000000011111111111111111111111111
49 1992
0000011111111111111111111111111111111111111111111


*/

