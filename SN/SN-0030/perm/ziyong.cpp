//SN-0030 xiantieyizhongbinhebaojizhongxue lixinheng
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=3e4+10;
int n;
int len;
int l,r;
int now;
struct n1{
	int l,r;
	int val;
}dir[N];
int cnt;
int ans[N];
map<pair<int ,int > ,int >v;
int query(int l,int r){
	if(v[{l,r}]) return v[{l,r}];
	cout<<l<<' '<<r<<" ?\n";
	int ans;cin>>ans;
	return v[{l,r}]=ans;
}
int check(int l,int r,int x){
//	l=max(1,l);r=min(n,r);
	if(query(l,r)==x) return 1;
	return 0;
}
int query_zero(){
	int ret=0;
	for(int i=1<<len;i;i>>=1){
		if(ret+i<=n&&check(1,ret+i,0)) ret+=i;
	}
	ret++;
	return ret;
}
int query_left(int x){
	int ret=l;
	for(int i=1<<len;i;i>>=1){
		if(ret-i>=1&&check(ret-i,r,x)) ret-=i;
	}
	ret--;
	return ret;
}
int query_right(int x){
	int ret=r;
	for(int i=1<<len;i;i>>=1){
		if(ret+i<=n&&check(l,ret+i,x)) ret+=i;
	}
	ret++;
	return ret;
}
bool cmp(n1 a,n1 b){
	if((a.r-a.l)==(b.r-b.l)) return a.l<b.l;
	return (a.r-a.l)<(b.r-b.l);
}
void solve(){
	cin>>n;
	len=log2(n)+2;
	l=r=query_zero();
	ans[l]=0;
	cout<<l<<' '<<r<<'\n';
	now=1;
	while(now<n){
//		cout<<"query:"<<now<<"\n";
		int nid;
		if(query(1,r)>now){
			nid=query_left(now);
			l=nid;
		} 
		else{
			nid=query_right(now);
			r=nid;
		} 
		ans[nid]=now;
		int nnow=query(l,r);
		for(int i=now+1;i<nnow;i++){
			dir[++cnt]={l,r,i};
		}
		now=nnow;
	}
	sort(dir+1,dir+cnt+1,cmp);
	for(int i=1;i<=cnt;i++){
		int L=dir[i].l;
		int R=dir[i].r;
		int val=dir[i].val;
		for(int j=L;j<=R;j++){
			if(ans[j]) continue;
			ans[j]=val;
			break;
		}
	}
	for(int i=1;i<=n;i++) cout<<ans[i]<<' ';
	cout<<'\n';
}
signed main(){
//	ios::sync_with_stdio(false);cin.tie(0);
	solve();
    return 0;
}
/*
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50


*/

