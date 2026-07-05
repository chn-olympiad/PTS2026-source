#include<bits/stdc++.h>
using namespace std;
const int N=3005;
int c,T,n,k,f[N][2];
pair<int,int> pre[N][2];
string s;
bool check(string S){
	int len=S.size();
	for(int i=0;i<min(n,len);i++){
		if(S[i]<s[i]) return 1;
		if(S[i]>s[i]) return 0;
	}return len<n;
}
bool chx(string S){
	if(S.find(s)==-1) return 0; 
	int num=0,len=S.size();
	for(int l=0;l<len;l++)for(int r=l;r<len;r++){
		string q;for(int i=l;i<=r;i++) q+=S[i];
		int x=check(q);num+=x;
		if(!x||num>k) break;
	}return num==k;
}
string dfs(string S,int p,int n){
	if(p==n){return chx(S)?S:"";}
	string g=dfs(S+'0',p+1,n),h=dfs(S+'1',p+1,n);
	if(g!="") return g;return h;
}
string DFS(){
	for(int i=1;i<=15;i++){
		string res=dfs("",0,i);
		if(res!="") return res; 
	}return "Impossible";
}
int new_add(int d){return min(d+1,n-1);}
string solveA(){
	memset(f,0x3f,sizeof(f));memset(pre,0,sizeof(pre)); 
	int num=n*(n+1)/2-1;
	if(num>k) return "Impossible";
	if(num==k) return s;
	f[num][0]=n;
	for(int j=num+1;j<=k;j++){
		if(f[max(j-n+1,0)][0]+1<f[j][0]) f[j][0]=f[max(j-n+1,0)][0]+1,pre[j][0]=make_pair(max(j-n+1,0),0);
		for(int g=1;g<n;g++){
			int o=g*(g+1)/2;
			if(f[max(j-o,0)][0]+g+1<f[j][1]) f[j][1]=f[max(j-o,0)][0]+g+1,pre[j][1]=make_pair(max(j-o,0),0);
			if(f[max(0,j-o)][1]+g+1<f[j][1]) f[j][1]=f[max(j-o,0)][1]+g+1,pre[j][1]=make_pair(max(0,j-o),1);
		}
	}
	string ty="",ans=s;int x=k,o=f[k][0]>f[k][1];
	while(x!=num||o){
		int lst=pre[x][o].first,p=pre[x][o].second;
		if(!o) ty+='0';
		else{for(int i=1;i*(i+1)/2<=x-lst;i++) ty+='0';ty+='1';}
		x=lst,o=p;
	}int len=ty.size();
	for(int i=len-1;~i;i--) ans+=ty[i];
	return ans; 
}
void solve(){
	cin>>n>>k>>s;
	if(c<=3){cout<<DFS()<<'\n';return;}
	if(c>=4&&c<=6){cout<<solveA()<<'\n';return;}
	cout<<s<<'\n';
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--) solve();
	return 0;
}
