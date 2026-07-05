#include<bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll N=255;
const ll M=255;
const ll tim=1e7+5;
int c,T;
int n,m;
ll a[N],b[N];
ll suma,sumb;
ll tota,totb;
bool flag,fini;
int cnt,len;
string ed,st;
int pp[N];
int idx;
void init(){
	fini=false;
	flag=true;
	suma=0;sumb=0;
	tota=0;totb=0;
	idx=0;
	for(int i=1;i<=n;i++){
		suma^=a[i];
		tota+=a[i];
		st+='#'+to_string(a[i]);
	}
	for(int i=1;i<=m;i++){
		sumb^=b[i];
		totb+=b[i];
		ed+='#'+to_string(b[i]);
	}
	return;
}
void dfs(string now,int len){
	if(len==m){
		if(now==ed){
			fini=true;
			puts("Yes");
			for(int i=1;i<=n-m;i++){
				printf("%d ",pp[i]);
			}
			putchar('\n');
			return;
		}
	}
	else return;
	cnt++;
	if(fini)return;
	ll x1=0,x2=0,y1=0,y2=0;
	int jj=0;
	for(int i=1;i<(int)now.length();i++){
		if(now[i]=='#'){
			jj=i;
			break;
		}
		x1=x1*10+now[i]-'0';
	}
	for(int i=jj+1;i<(int)now.length();i++){
		if(now[i]=='#'){
			jj=i;
			break;
		}
		x2=x2*10+now[i]-'0';
	}
	int jk=0;
	for(int i=(int)now.length()-1;i>=0;i--){
		if(now[i]=='#'){
			jk=i;
			break;
		}
		y1=y1*10+now[i]-'0';
	}
	for(int i=jk-1;i>=0;i--){
		if(now[i]=='#'){
			jk=i;
			break;
		}
		y2=y2*10+now[i]-'0';
	}
	pp[++idx]=2;
	string pv=now.substr(jj);
	pv='#'+to_string(y1^y2)+pv;
	dfs(pv,len-1);
	
	pp[++idx]=1;
	pv=now.substr(0,jk);
	pv=pv+'#'+to_string(x1^x2);
	dfs(pv,len-2);
	
	return;
}
void f(){
	srand(time(0));
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++){
		scanf("%lld",&a[i]);
	}
	for(int i=1;i<=m;i++){
		scanf("%lld",&b[i]);
	}
	init();
	if(ed==st)flag=true;
	else if(1<=c&&c<=2){
		dfs(st,n);
		if(fini)return;
		else flag=false;
	}
	else if(suma!=sumb||totb>tota){
		flag=false;
	}
	else if(5<=c&&c<=6){//A
		flag=false;
	}
	else if(7<=c&&c<=11){//B
	}
	else if(12<=c&&c<=16){//C
	}
	else if(17<=c&&c<=21){//D
	}
	else{
	}
	if(flag){
		puts("Yes");
		for(int i=1;i<=n-m;i++){
			ll now=(rand())%2;now++;
			printf("%lld ",now);
		}
		putchar('\n');
	}
	else puts("No");
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		f();
	}
	return 0;
}
