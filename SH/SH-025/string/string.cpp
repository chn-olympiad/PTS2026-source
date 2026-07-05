#include<bits/stdc++.h>
#define ull unsigned long long
using namespace std;
const int N=209,K=3009,ALL=1000009;
int c,T;
struct node{
	int ps,now,num,op;
	ull val[6];
}ql[ALL],tmp[ALL],bs;
struct node2{
	int ps,now,num,op;
	ull val[20];
}ql2[ALL],tmp2[ALL],bs2;
int cnt,cnt2;
int n,lim,fail[N],lcp[N],nxt[N][2],vl[N][2],vl2[N][2],tpre[N];
bool vis[N][K][109][2];
string s;
void print(node p,int num){
	if(!num) return;
	bool x=p.val[(num-1)/64]&1;
	p.val[(num-1)/64]>>=1;
	print(p,num-1);
	cout<<x;
}
void print2(node2 p,int num){
	if(!num) return;
	bool x=p.val[(num-1)/64]&1;
	p.val[(num-1)/64]>>=1;
	print2(p,num-1);
	cout<<x;
}
bool check(){
	for(int i=1;i<=n;i++)
		if(s[i]!='0') return 0;
	return 1;
}
void solve(){
	cin>>n>>lim>>s;
	if(s=="0"){
		if(lim) cout<<"Impossible"<<'\n';
		else cout<<0<<'\n';
		return;
	}
	int nm=0;
	for(int i=0;i<n;i++)
		for(int j=1;j<=n-i;j++)
			if(s.substr(i,j)<s) nm++;
	if(nm>lim){
		cout<<"Impossible"<<'\n';
		return;
	}
	s.insert(0,"#");
	int j=0;
	for(int i=2;i<=n;i++){
		while(j&&s[j+1]!=s[i]) j=fail[j];
		if(s[j+1]==s[i]) j++;
		fail[i]=j;
	}
	for(int i=0;i<=n;i++) lcp[i]=vl[i][0]=nxt[i][0]=nxt[i][1]=vl[i][1]=vl2[i][0]=vl2[i][1]=tpre[i]=0;
	for(int i=1;i<=n;i++){
		while(i+lcp[i]<=n&&s[i+lcp[i]]==s[1+lcp[i]]) lcp[i]++;
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=i;j++)
			for(int k=1;k<=i-j+1;k++)
				if(s.substr(j,k)<s.substr(1)) tpre[i]++;
			//cout<<tpre[i]<<'\n';
	}
	for(int i=0;i<=n;i++){
		int k=i;
		while(k&&(k==n||s[k+1]!='0')) k=fail[k];
		for(int j=1;j<=i-k;j++){
			if(i==n&&j==1) vl[i][0]+=n-1;
			else if(j+lcp[j]>=i+1) vl2[i][0]++,vl[i][0]+=i-j+2;
			else {
				if(s[j+lcp[j]]=='0') vl2[i][0]++,vl[i][0]+=i-j+2;
				else vl[i][0]+=lcp[j];
			}
		}
		if(s[k+1]=='0') k++;
		else vl2[i][0]++,vl[i][0]++;
		nxt[i][0]=k;
		k=i;
		while(k&&(k==n||s[k+1]!='1')) k=fail[k];
		for(int j=1;j<=i-k;j++){
			if(i==n&&j==1) vl[i][1]+=n-1;
			else if(j+lcp[j]>=i+1) vl[i][1]+=i-j+1;
			else {
				if(s[j+lcp[j]]=='0') vl2[i][1]++,vl[i][1]+=i-j+2;
				else vl[i][1]+=lcp[j];
			}
		}
		if(s[k+1]=='1') k++;
		nxt[i][1]=k;//cout<<nxt[i][0]<<' '<<nxt[i][1]<<'\n';
	}
	for(int i=0;i<=n;i++)
		for(int j=0;j<=lim;j++)
			for(int p=0;p*(p+1)/2<=3000;p++)
				for(int q=0;q<=1;q++) vis[i][j][p][q]=0;
	if(check()){
		cnt=0;
	ql2[++cnt]=bs2;
	for(int i=1;;i++){
		// for(int j=1;j<=cnt;j++){
		// 	node p=ql[j];
		// 	vis[p.ps][p.now][p.num][p.op]=0;
		// }
		for(int j=1;j<=cnt;j++){
			node2 p=ql2[j];
			//if(i==2&&p.val[0]==0)
			//cout<<p.ps<<' '<<p.num<<' '<<p.now<<' '<<p.op<<'\n';
			if(p.now+tpre[p.ps]==lim&&p.op){
				print2(p,i-1);
				cout<<'\n';
				return;
			}
		}
		cnt2=0;
		for(int j=1;j<=cnt;j++){
			node2 p=ql2[j];
			node2 tw=p;
			tw.now+=tw.num;
			tw.ps=nxt[p.ps][0];
			tw.num+=vl2[p.ps][0];
			tw.now+=vl[p.ps][0];
			if(tw.ps==n) tw.op=1;//if(i==2)cout<<tw.ps<<' '<<tw.num<<' '<<tw.now<<' '<<tw.op<<'\n';
			int cs=(i-1)/64;
			tw.val[cs]<<=1;
			if(tw.now<=lim&&!vis[tw.ps][tw.now][tw.num][tw.op]){
				vis[tw.ps][tw.now][tw.num][tw.op]=1;
				tmp2[++cnt2]=tw;
			}
			tw=p;
			tw.now+=tw.num;
			tw.ps=nxt[p.ps][1];
			tw.num+=vl2[p.ps][1];
			tw.now+=vl[p.ps][1];
			if(tw.ps==n) tw.op=1;//if(i==2)cout<<tw.ps<<' '<<tw.num<<' '<<tw.now<<' '<<tw.op<<'\n';
			cs=(i-1)/64;
			tw.val[cs]<<=1;
			tw.val[cs]|=1;
			if(tw.now<=lim&&!vis[tw.ps][tw.now][tw.num][tw.op]){
				vis[tw.ps][tw.now][tw.num][tw.op]=1;
				tmp2[++cnt2]=tw;
			}
		}
		cnt=cnt2;
		for(int j=1;j<=cnt2;j++) ql2[j]=tmp2[j];
	}
return;
	}
	cnt=0;
	ql[++cnt]=bs;
	for(int i=1;;i++){
		// for(int j=1;j<=cnt;j++){
		// 	node p=ql[j];
		// 	vis[p.ps][p.now][p.num][p.op]=0;
		// }
		for(int j=1;j<=cnt;j++){
			node p=ql[j];
			//if(i==2&&p.val[0]==0)
			//cout<<p.ps<<' '<<p.num<<' '<<p.now<<' '<<p.op<<'\n';
			if(p.now+tpre[p.ps]==lim&&p.op){
				print(p,i-1);
				cout<<'\n';
				return;
			}
		}
		cnt2=0;
		for(int j=1;j<=cnt;j++){
			node p=ql[j];
			node tw=p;
			tw.now+=tw.num;
			tw.ps=nxt[p.ps][0];
			tw.num+=vl2[p.ps][0];
			tw.now+=vl[p.ps][0];
			if(tw.ps==n) tw.op=1;//if(i==2)cout<<tw.ps<<' '<<tw.num<<' '<<tw.now<<' '<<tw.op<<'\n';
			int cs=(i-1)/64;
			tw.val[cs]<<=1;
			if(tw.now<=lim&&!vis[tw.ps][tw.now][tw.num][tw.op]){
				vis[tw.ps][tw.now][tw.num][tw.op]=1;
				tmp[++cnt2]=tw;
			}
			tw=p;
			tw.now+=tw.num;
			tw.ps=nxt[p.ps][1];
			tw.num+=vl2[p.ps][1];
			tw.now+=vl[p.ps][1];
			if(tw.ps==n) tw.op=1;//if(i==2)cout<<tw.ps<<' '<<tw.num<<' '<<tw.now<<' '<<tw.op<<'\n';
			cs=(i-1)/64;
			tw.val[cs]<<=1;
			tw.val[cs]|=1;
			if(tw.now<=lim&&!vis[tw.ps][tw.now][tw.num][tw.op]){
				vis[tw.ps][tw.now][tw.num][tw.op]=1;
				tmp[++cnt2]=tw;
			}
		}
		cnt=cnt2;
		for(int j=1;j<=cnt2;j++) ql[j]=tmp[j];
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--) solve();
	return 0;
}