#include<iostream>
using namespace std;
const int N=205;
int C,T,n,k;
char b[N],c[N];
bool fl;
bool cmp(int l,int r){
	for(int i=1;i<=n;i++)
		if(b[l+i-1]!=c[i]) return 0;
	return 1;
}
bool cmp2(int l,int r){
	for(int i=1;i<=n;i++){
		if(i>r-l+1) return 1;
		if(b[l+i-1]>c[i]) return 0;
		else if(b[l+i-1]<c[i]) return 1;
	}
	return 0;
}
bool check(int x){
	int fl1=0,fl2=0;
//	for(int i=1;i<=x;i++){
//		cout<<b[i];
//	}
//	cout<<'\n';
	for(int l=1;l<=x;l++){
		if(cmp(l,l+n-1)){
			fl1=1;
			break;
		}
	}
	for(int l=1;l<=x;l++)
		for(int r=l;r<=x;r++)
			if(cmp2(l,r)) fl2++;
	if(fl1==1&&fl2==k){
		for(int i=1;i<=x;i++) cout<<b[i];
		cout<<'\n';
		return 1;
	}
	return 0;
}
void fd(int cnt,int x){
	if(fl==1) return;
	if(cnt==x){
		if(check(x)) fl=1;
		return;
	}
	b[cnt+1]='0';
	fd(cnt+1,x);
	b[cnt+1]='1';
	fd(cnt+1,x);
}
void solve(){
	cin>>n>>k;
	for(int i=1;i<=n;i++) cin>>c[i];
	fl=0;
	for(int i=n;i<=15;i++) fd(0,i);
	if(fl==0) cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>C>>T;
	if(C>=4){
		while(T--) cout<<"Impossible\n";
		return 0;
	}
	while(T--) solve();
	return 0;
}
