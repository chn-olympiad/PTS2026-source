//xie le zhe me duo mao si mei shen me yong
//ken qiu ccf gei wo yi dian fen shu rang wo bu hui bao 0
#include<bits/stdc++.h>
using namespace std;
int c,T;
string s;
int n,k;
int now1[20],noww1[20];
int check(int siz){
	int ans=0;
	for(int i=1;i<=siz;i++){
		for(int j=i;j<=siz;j++){
			string sx;
			//cout<<"i"<<i<<"j"<<j<<"\n";
			for(int k=i;k<=j;k++){
				sx=sx+(char)(now1[k]+'0');
				//cout<<sx<<"\n";
			}
			if(sx<s)ans++;
		}
	}
	//cout<<ans<<"ans\n";
	if(ans>k)return -1;
	if(ans==k)return 1;
	if(ans<k)return 0; }
bool check2(int siz){
	for(int i=1;i<=siz-n+1;i++){
		string sx;
		for(int j=i;j<=i+n-1;j++)sx=sx+(char)(now1[j]+'0');
		//cout<<"sx"<<sx<<"\n";
		if(sx==s)return true;
	}
	return false;
}
int dfs(int x){
	if(check(x)==1&&check2(x)){
		for(int i=1;i<=x;i++)noww1[i]=now1[i];
		return x;}
	if(x==15)return 0x3f3f3f3f;
	int mn=0x3f3f3f3f;
	now1[x+1]=1;
	mn=min(dfs(x+1),mn);
	now1[x+1]=0;
	mn=min(dfs(x+1),mn);
	return mn; }
void solve1();
void solve2();
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>s;
		if(c<4)solve1();
		else if(c<7)solve2();
		else cout<<"Impossible\n";
	}
	return 0;
}
void solve1(){
	memset(now1,0,sizeof(now1));
	memset(noww1,0,sizeof(noww1));
	if(check(s.size())==-1)cout<<"Impossible\n";
	int y=dfs(0);
	if(y<=15){
		for(int i=1;i<=y;i++)cout<<noww1[i];
		cout<<"\n";}
	else cout<<"Impossible\n"; }
void solve2(){
	//if(check(s.size())==-1)cout<<"Impossible\n";
	if(n*(n-1)*(n-1)/2>k){cout<<"Impossible\n";return;}
	int len=ceil((k+(n-1)*(n-2)/2)*1.0/(n-1));
	int cf=n*len+(n-1)*(n-2)/2-k;
	//cout<<len<<" "<<cf<<"\n";
	if(cf==0)for(int i=1;i<=len;i++)cout<<0;
	else{
		int tot=0;
		tot=n-1;
		for(int i=1;i<=n-1;i++)cout<<0; 
		while(cf>=(n-1)*(n-1)){cout<<1;tot++;cf-=(n-1)*(n-1);}
		for(int i=tot+1;i<=len;i++){
			if((len-i+1)*(len-i+1)==cf)cout<<1;
			else cout<<0;}
	}
	cout<<"\n";
}
